#ifdef ORACLE_WITH_LLAMA

#include "LlamaBackend.hpp"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <thread>

#include "ggml-backend.h"
#include "llama.h"

// Written against the llama.cpp C API of mid/late 2025 (llama_model_load_from_file, llama_vocab,
// llama_init_from_model). CMake pins a matching release tag (LLAMA_CPP_TAG).

namespace
{
    const int   CONTEXT_TOKENS = 4096;   // prompt (world snapshot + history) plus the reply
    const int   MAX_REPLY_TOKENS = 220;  // the Oracle is meant to be brief
    const int   BATCH_TOKENS = 512;
    const float TEMPERATURE = 0.7f;

    void llamaLog(ggml_log_level level, const char* text, void*)
    {
        // llama.cpp is chatty; only show warnings and errors, and only when debugging.
        if (std::getenv("ORACLE_DEBUG") && level >= GGML_LOG_LEVEL_WARN)
        {
            std::fputs(text, stderr);
        }
    }

    bool fileExists(const std::string& path)
    {
        std::ifstream f(path, std::ios::binary);
        return f.good();
    }
}

std::unique_ptr<LlamaBackend> LlamaBackend::tryCreate(std::string& whyNot)
{
    std::vector<std::string> candidates;

    if (const char* env = std::getenv("ORACLE_MODEL_PATH"); env && *env)
    {
        candidates.push_back(env);
    }
#ifdef ORACLE_DEFAULT_MODEL_PATH
    candidates.push_back(ORACLE_DEFAULT_MODEL_PATH);
#endif
    candidates.push_back("models/oracle.gguf");

    for (const std::string& path : candidates)
    {
        if (fileExists(path))
        {
            return std::unique_ptr<LlamaBackend>(new LlamaBackend(path));
        }
    }

    whyNot = "no model file found (looked for ORACLE_MODEL_PATH, the CMake-downloaded model and models/oracle.gguf)";
    return nullptr;
}

LlamaBackend::~LlamaBackend()
{
    if (model_) { llama_model_free(model_); }
    if (backendInitialized_) { llama_backend_free(); }
}

bool LlamaBackend::ensureLoaded(std::string& error)
{
    if (model_) { return true; }
    if (loadFailed_) { error = loadError_; return false; }

    llama_log_set(llamaLog, nullptr);
    ggml_backend_load_all();
    llama_backend_init();
    backendInitialized_ = true;

    llama_model_params params = llama_model_default_params();
    model_ = llama_model_load_from_file(modelPath_.c_str(), params);

    if (!model_)
    {
        loadFailed_ = true;
        loadError_ = "could not load model file " + modelPath_;
        error = loadError_;
        return false;
    }

    return true;
}

ChatResult LlamaBackend::respond(const OracleRequest& request)
{
    ChatResult result;

    if (!ensureLoaded(result.error)) { return result; }

    const llama_vocab* vocab = llama_model_get_vocab(model_);
    const char* chatTemplate = llama_model_chat_template(model_, nullptr);

    // ---- Render the conversation with the model's own chat template, dropping the
    //      oldest question/answer pairs until it fits in the context window.
    std::vector<ChatMessage> messages = request.messages;
    std::vector<llama_token> tokens;

    for (;;)
    {
        std::vector<llama_chat_message> chat;
        chat.reserve(messages.size());
        for (const ChatMessage& m : messages) { chat.push_back({ m.role.c_str(), m.content.c_str() }); }

        std::vector<char> buffer(16384);
        int length = llama_chat_apply_template(chatTemplate, chat.data(), chat.size(), true,
            buffer.data(), static_cast<int>(buffer.size()));

        if (length > static_cast<int>(buffer.size()))
        {
            buffer.resize(static_cast<std::size_t>(length));
            length = llama_chat_apply_template(chatTemplate, chat.data(), chat.size(), true,
                buffer.data(), static_cast<int>(buffer.size()));
        }

        if (length < 0)
        {
            result.error = "the model has no usable chat template";
            return result;
        }

        const std::string prompt(buffer.data(), static_cast<std::size_t>(length));

        const int needed = -llama_tokenize(vocab, prompt.c_str(), static_cast<int>(prompt.size()),
            nullptr, 0, true, true);
        if (needed <= 0)
        {
            result.error = "tokenization failed";
            return result;
        }

        tokens.assign(static_cast<std::size_t>(needed), 0);
        if (llama_tokenize(vocab, prompt.c_str(), static_cast<int>(prompt.size()),
            tokens.data(), static_cast<int>(tokens.size()), true, true) < 0)
        {
            result.error = "tokenization failed";
            return result;
        }

        if (needed + MAX_REPLY_TOKENS <= CONTEXT_TOKENS) { break; }

        if (messages.size() <= 2)   // only system prompt + question left
        {
            result.error = "the world description does not fit in the model's context window";
            return result;
        }
        messages.erase(messages.begin() + 1, messages.begin() + 3);
    }

    // ---- Fresh context per question (cheap compared to loading the model; avoids KV-cache bookkeeping).
    llama_context_params contextParams = llama_context_default_params();
    contextParams.n_ctx = CONTEXT_TOKENS;
    contextParams.n_batch = BATCH_TOKENS;
    const int threads = static_cast<int>(std::clamp(std::thread::hardware_concurrency(), 1u, 8u));
    contextParams.n_threads = threads;
    contextParams.n_threads_batch = threads;

    llama_context* context = llama_init_from_model(model_, contextParams);
    if (!context)
    {
        result.error = "could not create a model context (out of memory?)";
        return result;
    }

    llama_sampler* sampler = llama_sampler_chain_init(llama_sampler_chain_default_params());
    llama_sampler_chain_add(sampler, llama_sampler_init_min_p(0.05f, 1));
    llama_sampler_chain_add(sampler, llama_sampler_init_temp(TEMPERATURE));
    llama_sampler_chain_add(sampler, llama_sampler_init_dist(LLAMA_DEFAULT_SEED));

    // ---- Feed the prompt in batches
    bool failed = false;
    for (std::size_t pos = 0; pos < tokens.size() && !failed; pos += BATCH_TOKENS)
    {
        const int count = static_cast<int>(std::min<std::size_t>(BATCH_TOKENS, tokens.size() - pos));
        llama_batch batch = llama_batch_get_one(tokens.data() + pos, count);
        failed = (llama_decode(context, batch) != 0);
    }

    // ---- Generate
    std::string reply;
    if (!failed)
    {
        for (int i = 0; i < MAX_REPLY_TOKENS; ++i)
        {
            llama_token next = llama_sampler_sample(sampler, context, -1);
            if (llama_vocab_is_eog(vocab, next)) { break; }

            char piece[256];
            const int n = llama_token_to_piece(vocab, next, piece, sizeof(piece), 0, true);
            if (n < 0) { break; }
            reply.append(piece, static_cast<std::size_t>(n));

            llama_batch batch = llama_batch_get_one(&next, 1);
            if (llama_decode(context, batch) != 0) { break; }
        }
    }

    llama_sampler_free(sampler);
    llama_free(context);

    if (failed)
    {
        result.error = "the model failed while reading the prompt";
        return result;
    }

    result.ok = true;
    result.content = reply;
    return result;
}

#endif   // ORACLE_WITH_LLAMA
