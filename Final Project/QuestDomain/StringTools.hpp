#pragma once

#include <iterator>
#include <vector>
#include <map>
#include <string>
#include <cstring>
#include <sstream>
#include <algorithm>
#include <random>
#include <cctype>

/// <summary>
/// Splits a string into vector of strings using character delimiter.
/// </summary>
std::vector<std::string> split(const std::string&, char);

/// <summary>
/// Joins vector of strings into a single string, using character delimiter.
/// </summary>
std::string join(const std::vector<std::string>& str, char delim);

/// <summary>
/// Splits a string into a vector of strings of a defined length.
/// </summary>
/// <param name="str"></param>
/// <param name="len"></param>
/// <returns></returns>
std::vector<std::string> splitLength(const std::string& input, int len);

/// <summary>
/// Returns vector of strings from reference string, ignoring whitespace
/// </summary>
std::vector<std::string> getWords(const std::string& str);

/// <summary>
/// Converts all alphabet characters to lowercase
/// </summary>
std::string toLowerCase(const std::string&);

/// <summary>
/// Splits string into lines which preserve words
/// </summary>
std::vector<std::string> wrapWords(const std::string& input, std::size_t width);