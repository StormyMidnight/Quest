#include "StringTools.hpp"

std::vector<std::string> split(const std::string& str, char delim) 
{
	std::vector<std::string> tokens;
	std::string token;
	std::stringstream ss(str);

	while (std::getline(ss, token, delim))
	{
		tokens.push_back(token);
	}
	return tokens;
}

std::string join(const std::vector<std::string>& str, char delim)
{
    std::string s;
    for (int i = 0; i < str.size(); i++) {
        s += str.at(i);
        if (i + 1 != str.size())
        {
            s += delim;
        }
    }
    return s;
}

std::vector<std::string> splitLength(const std::string& input, int len) 
{
	if (len <= 0)
	{
		throw new std::invalid_argument("String length must be positive.");
	}

	std::vector<std::string> result;

	for (int i = 0; i < input.size(); i += len) 
	{
		result.push_back(input.substr(i, len));
	}

	return result;
}

std::vector<std::string> getWords(const std::string& str)
{
	std::vector<std::string> tokens;
	std::string token;
	std::stringstream ss(str);

	while (ss >> token)
	{
		tokens.push_back(token);
	}
	return tokens;
}

std::string toLowerCase(const std::string& str)
{
	std::string result = str;
	std::transform
	(
		result.begin(), 
		result.end(), 
		result.begin(),
		[](unsigned char c) 
		{ 
			return std::tolower(c); 
		}
	);

	return result;
}

std::vector<std::string> wrapWords(const std::string& input, std::size_t width)
{
    if (width == 0)
    {
        throw std::invalid_argument(
            "Line width must be positive.");
    }

    if (input.empty())
    {
        return { "" };
    }

    std::vector<std::string> result;

    // Preserve indentation ahead of formatting
    const auto firstNonSpace = input.find_first_not_of(' '); // Find first non-whitespace character

    const std::size_t indentSize = firstNonSpace == std::string::npos // Get size of indent
        ? 0
        : std::min(firstNonSpace, width - 1);

    const std::string indent(indentSize, ' '); // Create string of whitespace for leading indent


    std::size_t position = 0;

    while (position < input.size())
    {
        const std::string prefix =
            result.empty() ? "" : indent;

        const std::size_t available =
            width - prefix.size();

        if (input.size() - position <= available)
        {
            result.push_back(
                prefix + input.substr(position));
            break;
        }

        // Find the last space within the available width.
        const std::size_t limit =
            position + available;

        const std::size_t breakAt =
            input.rfind(' ', limit);

        if (breakAt == std::string::npos ||
            breakAt <= position)
        {
            // No usable space: split a long word.
            result.push_back(
                prefix + input.substr(position, available));

            position += available;
        }
        else
        {
            result.push_back(
                prefix + input.substr(
                    position, breakAt - position));

            position = breakAt + 1;

            // Skip additional spaces at the wrap boundary.
            while (position < input.size() &&
                input[position] == ' ')
            {
                ++position;
            }
        }
    }

    return result;
}
