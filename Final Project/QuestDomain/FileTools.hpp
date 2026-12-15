#pragma once

#include <string>
#include <fstream>
#include <iostream>
#include <sstream>

/// <summary>
/// Attempts to open a file and save the contents to a string. Returns false if unsuccessful.
/// </summary>
bool getFileString(std::string filePath, std::string& fileString);