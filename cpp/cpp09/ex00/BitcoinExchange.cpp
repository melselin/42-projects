#include "BitcoinExchange.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <cctype>
#include <stdexcept>

/* ------------------------- Orthodox Canonical Form ------------------------ */

BitcoinExchange::BitcoinExchange()
{
	_loadDatabase("data.csv");
}

BitcoinExchange::BitcoinExchange(const std::string &databaseFile)
{
	_loadDatabase(databaseFile);
}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &other)
{
	*this = other;
}

BitcoinExchange &BitcoinExchange::operator=(const BitcoinExchange &other)
{
	if (this != &other)
		_db = other._db;
	return (*this);
}

BitcoinExchange::~BitcoinExchange()
{
}

/* -------------------------------- helpers -------------------------------- */

std::string BitcoinExchange::_trim(const std::string &str)
{
	std::string::size_type start = str.find_first_not_of(" \t\r\n");
	if (start == std::string::npos)
		return ("");
	std::string::size_type end = str.find_last_not_of(" \t\r\n");
	return (str.substr(start, end - start + 1));
}

bool BitcoinExchange::_isLeapYear(int year)
{
	if (year % 4 != 0)
		return (false);
	if (year % 100 != 0)
		return (true);
	if (year % 400 != 0)
		return (false);
	return (true);
}

bool BitcoinExchange::_isValidDate(const std::string &date)
{
	if (date.size() != 10)
		return (false);
	if (date[4] != '-' || date[7] != '-')
		return (false);
	for (std::string::size_type i = 0; i < date.size(); ++i)
	{
		if (i == 4 || i == 7)
			continue;
		if (!std::isdigit(static_cast<unsigned char>(date[i])))
			return (false);
	}

	int year = std::atoi(date.substr(0, 4).c_str());
	int month = std::atoi(date.substr(5, 2).c_str());
	int day = std::atoi(date.substr(8, 2).c_str());

	if (month < 1 || month > 12)
		return (false);
	if (day < 1)
		return (false);

	static const int daysInMonth[12] =
		{31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
	int maxDay = daysInMonth[month - 1];
	if (month == 2 && _isLeapYear(year))
		maxDay = 29;
	if (day > maxDay)
		return (false);
	return (true);
}

bool BitcoinExchange::_isValidNumberFormat(const std::string &value)
{
	if (value.empty())
		return (false);

	std::string::size_type i = 0;
	if (value[i] == '+' || value[i] == '-')
		++i;
	if (i == value.size())
		return (false);

	bool hasDigits = false;
	bool hasDot = false;
	for (; i < value.size(); ++i)
	{
		if (value[i] == '.')
		{
			if (hasDot)
				return (false);
			hasDot = true;
		}
		else if (std::isdigit(static_cast<unsigned char>(value[i])))
			hasDigits = true;
		else
			return (false);
	}
	return (hasDigits);
}

/* -------------------------------- database -------------------------------- */

void BitcoinExchange::_loadDatabase(const std::string &filename)
{
	std::ifstream file(filename.c_str());
	if (!file.is_open())
		throw std::runtime_error("could not open database file.");

	std::string line;
	std::getline(file, line); // skip header
	while (std::getline(file, line))
	{
		if (line.empty())
			continue;
		std::string::size_type comma = line.find(',');
		if (comma == std::string::npos)
			continue;
		std::string date = _trim(line.substr(0, comma));
		std::string rateStr = _trim(line.substr(comma + 1));
		if (!_isValidDate(date) || !_isValidNumberFormat(rateStr))
			continue;
		_db[date] = std::atof(rateStr.c_str());
	}
}

double BitcoinExchange::_getRateForDate(const std::string &date) const
{
	std::map<std::string, double>::const_iterator it = _db.lower_bound(date);

	if (it != _db.end() && it->first == date)
		return (it->second);
	if (it == _db.begin())
		throw std::runtime_error("no database entry before this date.");
	--it;
	return (it->second);
}

/* --------------------------------- parsing --------------------------------- */

void BitcoinExchange::_processLine(const std::string &line) const
{
	std::string::size_type sep = line.find('|');
	if (sep == std::string::npos)
	{
		std::cout << "Error: bad input => " << line << std::endl;
		return;
	}

	std::string date = _trim(line.substr(0, sep));
	std::string valueStr = _trim(line.substr(sep + 1));

	if (!_isValidDate(date))
	{
		std::cout << "Error: bad input => " << line << std::endl;
		return;
	}
	if (!_isValidNumberFormat(valueStr))
	{
		std::cout << "Error: bad input => " << line << std::endl;
		return;
	}

	double value = std::atof(valueStr.c_str());
	if (value < 0)
	{
		std::cout << "Error: not a positive number." << std::endl;
		return;
	}
	if (value > 1000)
	{
		std::cout << "Error: too large a number." << std::endl;
		return;
	}

	try
	{
		double rate = _getRateForDate(date);
		double result = value * rate;
		std::cout << date << " => " << valueStr << " = " << result << std::endl;
	}
	catch (const std::exception &e)
	{
		std::cout << "Error: bad input => " << line << std::endl;
	}
}

void BitcoinExchange::processInputFile(const std::string &filename) const
{
	std::ifstream file(filename.c_str());
	if (!file.is_open())
	{
		std::cout << "Error: could not open file." << std::endl;
		return;
	}

	std::string line;
	bool firstLine = true;
	while (std::getline(file, line))
	{
		if (!line.empty() && line[line.size() - 1] == '\r')
			line.erase(line.size() - 1);
		if (firstLine)
		{
			firstLine = false;
			if (line.find("date") != std::string::npos
				&& line.find('|') != std::string::npos
				&& line.find("value") != std::string::npos)
				continue;
		}
		if (line.empty())
			continue;
		_processLine(line);
	}
}
