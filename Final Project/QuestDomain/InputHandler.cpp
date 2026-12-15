#include "InputHandler.hpp"

std::vector<std::string> normalizeInput(const std::string& rawInput)
{
	// Normalize to lowercase
	std::string lc_input = toLowerCase(rawInput);

	// Get words from line
	return getWords(lc_input);
}

std::vector<InputToken> tokenizeWords(
    const std::vector<std::string> words,
    const VocabDictionary& dictionary)
{
    std::vector<InputToken> tokens;
    tokens.reserve(words.size());

    for (const std::string& word : words)
    {
        tokens.push_back({
            word,
            dictionary.getInputData(word)
            });
    }

    return tokens;
}


Result<ParsedInput, InputError> parsedInput(
    const std::string& rawInput,
    const VocabDictionary& dictionary)
{
    std::vector<std::string> words = normalizeInput(rawInput);

    if (words.empty())
    {
        return Result<ParsedInput, InputError>::Err({
            InputErrorType::EmptyInput,
            "Empty Input.",
            "",
            ""
            });
    }

    std::vector<InputToken> tokens =
        tokenizeWords(words, dictionary);

    // Find the first meaningful token.
    std::size_t index = 0;

    while (index < tokens.size())
    {
        if (tokens[index].data &&
            tokens[index].data->type != InputType::Filler)
        {
            break;
        }
        ++index;
    }

    if (index == tokens.size() || tokens[index].data == nullptr)
    {
        return Result<ParsedInput, InputError>::Err({
            InputErrorType::UnknownAction,
            "Unknown action or command.",
            index < tokens.size() ? tokens[index].word : "",
            ""
            });
    }

    const InputData& instruction = *tokens[index].data;

    switch (instruction.type)
    {
    case InputType::Command:
    {
        return Result<ParsedInput, InputError>::Ok(
            ParsedInput{
                CommandInput{ instruction.command }
            }
        );
    }

    case InputType::Action:
    {
        std::string actionable;

        // Collect words following the action.
        for (std::size_t i = index + 1;
            i < tokens.size();
            ++i)
        {
            const InputToken& token = tokens[i];

            // Ignore filler words.
            if (token.data != nullptr &&
                token.data->type == InputType::Filler)
            {
                continue;
            }

            if (!actionable.empty())
            {
                actionable += " ";
            }

            actionable += token.word;
        }

        // Validate required context.
        if (instruction.actContext == ActionContext::Required &&
            actionable.empty())
        {
            return Result<ParsedInput, InputError>::Err({
                InputErrorType::MissingContext,
                "Action requires a target.",
                instruction.word,
                ""
                });
        }


        return Result<ParsedInput, InputError>::Ok(
            ParsedInput{
                ActionInput{
                    instruction.actVerb,
                    Actionable{
                        instruction.actType,
                        actionable
                    }
                }
            }
        );
    }

    default:
        break;
    }

    return Result<ParsedInput, InputError>::Err({
        InputErrorType::UnknownAction,
        "Expected an action or command.",
        instruction.word,
        ""
        });
}