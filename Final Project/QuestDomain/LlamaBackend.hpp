#pragma once

#include "OracleBackend.hpp"

struct llama_model;   // from llama.h; kept out of this header so the rest of the game never needs it

/// <summary>
/// Backend 2: runs a small GGUF model inside the game process through llama.cpp.
/// Compiled only when CMake option ORACLE_EMBEDDED_LLM is ON (defines ORACLE_WITH_LLAMA).
/// The model is loaded lazily on the first question.
/// Model file lookup: ORACLE_MODEL_PATH env var, then the path bakedinby CMake, then models/oracle.gguf.
/// </summary>
class LlamaBackend : public OracleBackend
{
public:
	/// <summary>
	/// Returns nullptr (and sets whyNot) when no model file can be found.
	/// </summary>
	static std::unique_ptr<LlamaBackend> tryCreate(std::string& whyNot);

	~LlamaBackend() override;

	const char* name() const override { return "embedded"; }
	ChatResult respond(const OracleRequest& request) override;

private:
	explicit LlamaBackend(std::string modelPath) : modelPath_(std::move(modelPath)) {}

	bool ensureLoaded(std::string& error);

	std::string  modelPath_;
	llama_model* model_ = nullptr;
	bool	     backendInitialized_ = false;
	bool	     loadFailed_ = false;
	std::string  loadError_;
};
