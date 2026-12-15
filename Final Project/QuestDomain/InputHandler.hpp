#pragma once

#include <vector>
#include <string>
#include <variant>
#include <utility>
#include <map>

#include "VocabDictionary.hpp"
#include "InputError.hpp"
#include "StringTools.hpp"
#include "Result.hpp"

struct InputToken {
	std::string word;
	const InputData* data = nullptr;
};

/// <summary>
/// Normalizes raw input by casting to lowercase and splitting into separate words.
/// </summary>
std::vector<std::string> normalizeInput(const std::string& raw_input);

std::vector<InputToken> tokenizeWords(
	const std::vector<std::string> words,
	const VocabDictionary& dictionary);

using ParsedInput = std::variant<ActionInput, CommandInput>;
Result<ParsedInput, InputError> parsedInput(
	const std::string& rawInput,
	const VocabDictionary& dictionary);