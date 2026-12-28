#include "RPN.hpp"
#include <sstream>
#include <stdexcept>
#include <cctype>

/* ------------------------- Orthodox Canonical Form ------------------------ */

RPN::RPN()
{
}

RPN::RPN(const RPN &other)
{
	*this = other;
}

RPN &RPN::operator=(const RPN &other)
{
	if (this != &other)
		_stack = other._stack;
	return (*this);
}

RPN::~RPN()
{
}

/* -------------------------------- helpers -------------------------------- */

bool RPN::_isOperator(const std::string &token)
{
	return (token.size() == 1
		&& (token[0] == '+' || token[0] == '-'
			|| token[0] == '*' || token[0] == '/'));
}

bool RPN::_isNumber(const std::string &token)
{
	if (token.empty())
		return (false);
	std::string::size_type i = 0;
	if (token[i] == '-' || token[i] == '+')
		++i;
	if (i == token.size())
		return (false);
	for (; i < token.size(); ++i)
	{
		if (!std::isdigit(static_cast<unsigned char>(token[i])))
			return (false);
	}
	return (true);
}

void RPN::_applyOperator(char op)
{
	if (_stack.size() < 2)
		throw std::runtime_error("Error");

	double b = _stack.top();
	_stack.pop();
	double a = _stack.top();
	_stack.pop();

	double result = 0;
	if (op == '+')
		result = a + b;
	else if (op == '-')
		result = a - b;
	else if (op == '*')
		result = a * b;
	else if (op == '/')
	{
		if (b == 0)
			throw std::runtime_error("Error");
		result = a / b;
	}
	_stack.push(result);
}

void RPN::_processToken(const std::string &token)
{
	if (_isNumber(token))
	{
		std::stringstream ss(token);
		double value;
		ss >> value;
		_stack.push(value);
	}
	else if (_isOperator(token))
		_applyOperator(token[0]);
	else
		throw std::runtime_error("Error");
}

double RPN::evaluate(const std::string &expression)
{
	while (!_stack.empty())
		_stack.pop();

	std::stringstream ss(expression);
	std::string token;
	bool any = false;

	while (ss >> token)
	{
		any = true;
		_processToken(token);
	}

	if (!any || _stack.size() != 1)
		throw std::runtime_error("Error");

	return (_stack.top());
}
