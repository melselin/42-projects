#ifndef BITCOINEXCHANGE_HPP
#define BITCOINEXCHANGE_HPP

#include <string>
#include <map>

/*
** BitcoinExchange
** ----------------
** Loads a "date,exchange_rate" CSV database and is able to evaluate,
** for any given date/value pair, the value of that amount of bitcoin
** converted with the exchange rate of the closest date (lower or equal)
** found in the database.
**
** The only container used in this exercise is std::map, used to store
** the database (date -> rate). It will not be reused later in the module.
*/
class BitcoinExchange
{
	public:
		BitcoinExchange();
		BitcoinExchange(const std::string &databaseFile);
		BitcoinExchange(const BitcoinExchange &other);
		BitcoinExchange &operator=(const BitcoinExchange &other);
		~BitcoinExchange();

		void	processInputFile(const std::string &filename) const;

	private:
		std::map<std::string, double>	_db;

		void		_loadDatabase(const std::string &filename);
		void		_processLine(const std::string &line) const;
		double		_getRateForDate(const std::string &date) const;

		static std::string	_trim(const std::string &str);
		static bool			_isValidDate(const std::string &date);
		static bool			_isLeapYear(int year);
		static bool			_isValidNumberFormat(const std::string &value);
};

#endif
