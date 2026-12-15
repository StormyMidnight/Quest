#pragma once

#include <stdexcept>
#include <string>
#include <vector>
#include <map>

#include "Command.hpp"
#include "Action.hpp"
#include "Direction.hpp"
#include "Decision.hpp"

#include "FileTools.hpp"
#include "InputType.hpp"
#include "StringTools.hpp"

/// <summary>
/// Represents input data with associated type, word, command, action verb, action context, actionable type, and description.
/// </summary>
struct InputData
{
	InputType type;
	std::string word;
	Command command;
	ActionVerb actVerb;
	ActionContext actContext;
	ActionableType actType;
	Decision decision;
	std::string description;
};

/// <summary>
/// A dictionary object that relates strings to operations in the game architecture.
/// Reads from a file "vocabulary.txt", which is strictly formatted for use in this program.
/// 
/// <InputType>|<InputWord>|<InputWordAlias>
/// -----------------------------------------------------
/// ACTION|go|walk,move,travel,venture,continue,run
/// 
/// </summary>
class VocabDictionary {
public:

	/// <summary>
	/// Fill dictionary of keywords and their associated InputData
	/// </summary>
	void fillVocabDictionary();

	const InputData* getInputData(const std::string& word) const;
	const std::map<std::string, InputData>& getDictionary() const { return vocabDictionary_; }

private:
	std::map<std::string, InputData> vocabDictionary_;

	/// <summary>
	///	Helper for filling the input table from the vocabulary.txt list
	/// </summary>
	void addVocabDictionaryEntry(const std::vector<std::string>& vocabularyDataFields);

	/// <summary>
	/// Creates a Command type InputData object from a vocabulary keyword
	/// </summary>
	InputData makeCommand(const std::string& word, Command command, const std::string& description);

	/// <summary>
	/// Creates an Action type InputData object from a vocabulary keyword
	/// </summary>
	InputData makeAction(const std::string& word, ActionVerb actVerb, ActionContext actContext, ActionableType actType, const std::string& description);

	/// <summary>
	/// Creates a Decision type InputData object from a vocabulary keyword
	/// </summary>
	InputData makeDecision(const std::string& word, Decision decision);

	/// <summary>
	/// Creates a Filler type InputData object from a vocabulary keyword
	/// </summary>
	InputData makeFiller(const std::string& word);
};