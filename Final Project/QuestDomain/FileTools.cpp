#include "FileTools.hpp"

bool getFileString(std::string filePath, std::string& fileString)
{
	std::ifstream inputFile(filePath);
    if (!inputFile.is_open())
    {
        return false;
    }

    std::ostringstream ss;

    ss << inputFile.rdbuf();
    fileString = ss.str();

    return true;
}