#pragma once

#include <utility>

/// <summary>
/// Encapsulates inputs and returns either the decoded input type or an
/// error if the input is invalid.
/// </summary>
/// <typeparam name="T"></typeparam>
/// <typeparam name="E"></typeparam>
template <typename T, typename E>
class Result
{
public:
	// Returns a valid command
	static Result Ok(T value)
	{
		Result result;
		result.ok_ = true;
		result.value_ = std::move(value);
		return result;
	}

	// Returns an error
	static Result Err(E error)
	{
		Result result;
		result.ok_ = false;
		result.error_ = std::move(error);
		return result;
	}

	bool ok() const
	{
		return ok_;
	}

	// Only meaningful when ok() is true.
	const T& value() const
	{
		return value_;
	}

	// Only meaningful when ok() is false.
	const E& error() const
	{
		return error_;
	}

private:
	bool ok_ = false;
	T value_{};
	E error_{};
};