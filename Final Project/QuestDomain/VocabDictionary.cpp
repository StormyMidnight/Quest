#include "VocabDictionary.hpp"

const std::string VOCABULARY_FILE = "vocabulary.txt";

#pragma region InputData Factory
InputData VocabDictionary::makeCommand(
	const std::string& word,
	Command command,
	const std::string& description)
{
	return InputData{
		InputType::Command,
		word,
		command,
		ActionVerb::None,
		ActionContext::NotRequired,
		ActionableType::None,
		Decision::None,
		description };
}

InputData VocabDictionary::makeAction(
	const std::string& word,
	ActionVerb actVerb,
	ActionContext actContext,
	ActionableType actType,
	const std::string& description)
{
	return InputData{
		InputType::Action,
		word,
		Command::None,
		actVerb,
		actContext,
		actType,
		Decision::None,
		description };
}

InputData VocabDictionary::makeFiller(const std::string& word)
{
	return InputData{
		InputType::Filler,
		word,
		Command::None,
		ActionVerb::None,
		ActionContext::NotRequired,
		ActionableType::None,
		Decision::None,
		"Filler words are recognized and ignored." };
}

InputData VocabDictionary::makeDecision(
	const std::string& word,
	Decision choice)
{
	return InputData{
		InputType::Decision,
		word,
		Command::None,
		ActionVerb::None,
		ActionContext::NotRequired,
		ActionableType::None,
		choice,
		"Choices are binary (yes or no) responses to decisions." };
}
#pragma endregion

void VocabDictionary::fillVocabDictionary()
{
	std::string vocabularyFileText;

	if (!getFileString(VOCABULARY_FILE, vocabularyFileText))
	{
		throw std::runtime_error("Unable to retrieve vocabulary list from text file.");
	}

	std::vector<std::string> vocabularyFileLines = split(vocabularyFileText, '\n');

	for (std::string vocabularyFileLine : vocabularyFileLines)
	{
		if (vocabularyFileLine.empty()) { continue; } // Ignore empty lines
		if (vocabularyFileLine[0] == '#') { continue; } // Ignore comments in text file

		std::vector<std::string> vocabularyDataFields =
			split(vocabularyFileLine, '|');

		// Creates input table entry from line of text
		addVocabDictionaryEntry(vocabularyDataFields);
	}
}

const InputData* VocabDictionary::getInputData(const std::string& word) const
{
	auto it = vocabDictionary_.find(word);

	if (it == vocabDictionary_.end())
	{
		return nullptr;
	}

	return &it->second;
}

void VocabDictionary::addVocabDictionaryEntry(const std::vector<std::string>& vocabularyDataFields)
{
	int vocabSize = vocabularyDataFields.size();

	if (vocabSize < 2 || vocabSize > 3)
	{
		throw std::invalid_argument("Invalid vocabulary entry.");
	}

	// 
	const std::string& vocabInputType = vocabularyDataFields[0];
	const std::string& vocabInputWord = vocabularyDataFields[1];

	std::vector<std::string> vocabInputAliases;

	if (vocabSize == 3 && !vocabularyDataFields[2].empty())
	{
		vocabInputAliases = split(vocabularyDataFields[2], ',');
	}

	vocabInputAliases.push_back(vocabInputWord);

	auto inputType = EnumParser<InputType>::parse(vocabInputType);

	if (!inputType.has_value())
	{
		throw std::invalid_argument("Unknown input type in vocabulary file.");
	}

	switch (*inputType)
	{
	case InputType::Action:
	{
		auto action = EnumParser<ActionVerb>::parse(vocabInputWord);

		if (!action)
		{
			throw std::invalid_argument("Unknown action word in vocabulary file.");
		}

		ActionVerb actVerb = *action;

		ActionContext actContext;
		ActionableType actType;
		std::string actDesc;

		switch (actVerb) {
		case ActionVerb::Go:
			actContext = ActionContext::Required;
			actType = ActionableType::Direction;
			actDesc = "Move through an exit.";
			break;

		case ActionVerb::Travel:
			actContext = ActionContext::Required;
			actType = ActionableType::Level;
			actDesc = "Travel to a different level.";
			break;

		case ActionVerb::Take:
			actContext = ActionContext::Required;
			actType = ActionableType::Item;
			actDesc = "Pick something up.";
			break;

		case ActionVerb::Drop:
			actContext = ActionContext::Required;
			actType = ActionableType::Item;
			actDesc = "Put something down.";
			break;

		case ActionVerb::Inspect:
			actContext = ActionContext::Required;
			actType = ActionableType::Item;
			actDesc = "Get description of an item.";
			break;

		case ActionVerb::Search:
			actContext = ActionContext::NotRequired;
			actType = ActionableType::Location;
			actDesc = "Search current scene for information or items.";
			break;

		case ActionVerb::Use:
			actContext = ActionContext::Required;
			actType = ActionableType::Item;
			actDesc = "Use item.";
			break;

		case ActionVerb::Open:
			actContext = ActionContext::Required;
			actType = ActionableType::Item;
			actDesc = "Open container.";
			break;

		case ActionVerb::Close:
			actContext = ActionContext::Required;
			actType = ActionableType::Item;
			actDesc = "Close container.";
			break;

		case ActionVerb::Talk:
			actContext = ActionContext::Required;
			actType = ActionableType::Character;
			actDesc = "Talk to a character.";
			break;

		case ActionVerb::Attack:
			actContext = ActionContext::Optional;
			actType = ActionableType::Character;
			actDesc = "Attack a character.";
			break;

		case ActionVerb::Flee:
			actContext = ActionContext::NotRequired;
			actType = ActionableType::None;
			actDesc = "Attempt to retreat through an exit to the previous scene.";
			break;
		}

		for (std::string word : vocabInputAliases)
		{
			vocabDictionary_[word] = makeAction(
				word,
				actVerb,
				actContext,
				actType,
				actDesc
			);
		}
		break;
	}

	case InputType::Command:
	{
		auto command = EnumParser<Command>::parse(vocabInputWord);

		if (!command)
		{
			throw std::invalid_argument("Unknown command word in vocabulary file.");
		}

		Command cmd = *command;

		std::string cmdDesc;

		switch (cmd) {
		case Command::Help:
			cmdDesc = "Show this list.";
			break;

		case Command::Inventory:
			cmdDesc = "List what you are carrying.";
			break;

		case Command::Restart:
			cmdDesc = "Start the game over.";
			break;

		case Command::Quit:
			cmdDesc = "End the game.";
			break;

		case Command::Map:
			cmdDesc = "List all of the levels you can travel to.";
			break;

		case Command::Location:
			cmdDesc = "Reprint scene description.";
			break;
		}

		for (std::string word : vocabInputAliases)
		{
			vocabDictionary_[word] = makeCommand(
				word,
				cmd,
				cmdDesc
			);
		}

		break;
	}

	case InputType::Decision:
	{
		auto decision = EnumParser<Decision>::parse(vocabInputWord);

		if (!decision)
		{
			throw std::invalid_argument("Unknown decision word in vocabulary file.");
		}

		Decision dec = *decision;

		for (std::string word : vocabInputAliases)
		{
			vocabDictionary_[word] = makeDecision(
				word,
				dec
			);
		}

		break;
	}

	case InputType::Filler:
	{
		for (std::string word : vocabInputAliases)
		{
			vocabDictionary_[word] = makeFiller(
				word
			);
		}

		break;
	}

	default:
		break;
	}
}