#include "PmergeMe.hpp"
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <cctype>
#include <climits>
#include <cstdlib>
#include <cerrno>
#include <algorithm>
#include <sys/time.h>
#include <utility>

/* ------------------------- Orthodox Canonical Form ------------------------ */

PmergeMe::PmergeMe()
{
}

PmergeMe::PmergeMe(const PmergeMe &other)
{
	*this = other;
}

PmergeMe &PmergeMe::operator=(const PmergeMe &other)
{
	if (this != &other)
	{
		_vec = other._vec;
		_deq = other._deq;
	}
	return (*this);
}

PmergeMe::~PmergeMe()
{
}

/* -------------------------------- parsing -------------------------------- */

bool PmergeMe::_isValidNumberToken(const std::string &token)
{
	if (token.empty())
		return (false);
	std::string::size_type i = 0;
	if (token[i] == '+')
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

void PmergeMe::_parseArgs(int argc, char **argv, std::vector<long> &out)
{
	for (int i = 1; i < argc; ++i)
	{
		std::string token(argv[i]);
		if (!_isValidNumberToken(token))
			throw std::runtime_error("Error");

		errno = 0;
		char *end = 0;
		long value = std::strtol(token.c_str(), &end, 10);
		if (errno == ERANGE || value < 0 || value > INT_MAX || *end != '\0')
			throw std::runtime_error("Error");
		out.push_back(value);
	}
	if (out.empty())
		throw std::runtime_error("Error");
}

/* ------------------------------ Jacobsthal order --------------------------- */

std::vector<long> PmergeMe::_jacobsthalInsertOrder(std::vector<long>::size_type count)
{
	std::vector<long> order;
	if (count < 2)
		return (order);

	std::vector<long> jacobsthal;
	jacobsthal.push_back(1);
	jacobsthal.push_back(3);
	while (jacobsthal.back() < static_cast<long>(count))
	{
		std::vector<long>::size_type sz = jacobsthal.size();
		long next = jacobsthal[sz - 1] + 2 * jacobsthal[sz - 2];
		jacobsthal.push_back(next);
	}

	long prevBound = 1;
	for (std::vector<long>::size_type k = 1; k < jacobsthal.size(); ++k)
	{
		long bound = jacobsthal[k];
		if (bound > static_cast<long>(count))
			bound = static_cast<long>(count);
		for (long idx = bound; idx > prevBound; --idx)
			order.push_back(idx);
		prevBound = bound;
		if (prevBound >= static_cast<long>(count))
			break;
	}
	return (order);
}

/* ------------------------------ vector version ------------------------------ */

std::vector<long> PmergeMe::_sortVector(std::vector<long> seq)
{
	if (seq.size() <= 1)
		return (seq);

	bool hasStray = (seq.size() % 2 != 0);
	long stray = 0;
	if (hasStray)
	{
		stray = seq.back();
		seq.pop_back();
	}

	std::vector<std::pair<long, long> > pairs;
	for (std::vector<long>::size_type i = 0; i < seq.size(); i += 2)
	{
		long a = seq[i];
		long b = seq[i + 1];
		if (a < b)
			std::swap(a, b);
		pairs.push_back(std::make_pair(a, b));
	}

	std::vector<long> largers;
	for (std::vector<std::pair<long, long> >::size_type i = 0; i < pairs.size(); ++i)
		largers.push_back(pairs[i].first);

	std::vector<long> sortedLargers = _sortVector(largers);

	/* reorder pairs to match the sorted order of the "larger" elements */
	std::vector<bool> used(pairs.size(), false);
	std::vector<std::pair<long, long> > sortedPairs;
	for (std::vector<long>::size_type i = 0; i < sortedLargers.size(); ++i)
	{
		for (std::vector<std::pair<long, long> >::size_type j = 0; j < pairs.size(); ++j)
		{
			if (!used[j] && pairs[j].first == sortedLargers[i])
			{
				used[j] = true;
				sortedPairs.push_back(pairs[j]);
				break;
			}
		}
	}

	std::vector<long>::size_type n = sortedPairs.size();

	/* main chain: a1 followed by b1..bn (already sorted) */
	std::vector<long> chain;
	chain.push_back(sortedPairs[0].second);
	std::vector<std::vector<long>::size_type> bPos(n);
	bPos[0] = chain.size();
	chain.push_back(sortedPairs[0].first);
	for (std::vector<long>::size_type i = 1; i < n; ++i)
	{
		bPos[i] = chain.size();
		chain.push_back(sortedPairs[i].first);
	}

	std::vector<long> order = _jacobsthalInsertOrder(n);
	for (std::vector<long>::size_type k = 0; k < order.size(); ++k)
	{
		std::vector<long>::size_type idx = static_cast<std::vector<long>::size_type>(order[k]) - 1;
		long value = sortedPairs[idx].second;
		std::vector<long>::size_type limit = bPos[idx];

		std::vector<long>::iterator low = chain.begin();
		std::vector<long>::iterator high = chain.begin() + limit;
		std::vector<long>::iterator pos = std::lower_bound(low, high, value);
		std::vector<long>::size_type insertIndex =
			static_cast<std::vector<long>::size_type>(pos - chain.begin());

		chain.insert(pos, value);
		for (std::vector<long>::size_type j = 0; j < n; ++j)
		{
			if (bPos[j] >= insertIndex)
				bPos[j] += 1;
		}
	}

	if (hasStray)
	{
		std::vector<long>::iterator pos =
			std::lower_bound(chain.begin(), chain.end(), stray);
		chain.insert(pos, stray);
	}

	return (chain);
}

/* ------------------------------- deque version ------------------------------- */

std::deque<long> PmergeMe::_sortDeque(std::deque<long> seq)
{
	if (seq.size() <= 1)
		return (seq);

	bool hasStray = (seq.size() % 2 != 0);
	long stray = 0;
	if (hasStray)
	{
		stray = seq.back();
		seq.pop_back();
	}

	std::deque<std::pair<long, long> > pairs;
	for (std::deque<long>::size_type i = 0; i < seq.size(); i += 2)
	{
		long a = seq[i];
		long b = seq[i + 1];
		if (a < b)
			std::swap(a, b);
		pairs.push_back(std::make_pair(a, b));
	}

	std::deque<long> largers;
	for (std::deque<std::pair<long, long> >::size_type i = 0; i < pairs.size(); ++i)
		largers.push_back(pairs[i].first);

	std::deque<long> sortedLargers = _sortDeque(largers);

	std::deque<bool> used(pairs.size(), false);
	std::deque<std::pair<long, long> > sortedPairs;
	for (std::deque<long>::size_type i = 0; i < sortedLargers.size(); ++i)
	{
		for (std::deque<std::pair<long, long> >::size_type j = 0; j < pairs.size(); ++j)
		{
			if (!used[j] && pairs[j].first == sortedLargers[i])
			{
				used[j] = true;
				sortedPairs.push_back(pairs[j]);
				break;
			}
		}
	}

	std::deque<long>::size_type n = sortedPairs.size();

	std::deque<long> chain;
	chain.push_back(sortedPairs[0].second);
	std::deque<std::deque<long>::size_type> bPos(n);
	bPos[0] = chain.size();
	chain.push_back(sortedPairs[0].first);
	for (std::deque<long>::size_type i = 1; i < n; ++i)
	{
		bPos[i] = chain.size();
		chain.push_back(sortedPairs[i].first);
	}

	std::vector<long> order = _jacobsthalInsertOrder(n);
	for (std::vector<long>::size_type k = 0; k < order.size(); ++k)
	{
		std::deque<long>::size_type idx = static_cast<std::deque<long>::size_type>(order[k]) - 1;
		long value = sortedPairs[idx].second;
		std::deque<long>::size_type limit = bPos[idx];

		std::deque<long>::iterator low = chain.begin();
		std::deque<long>::iterator high = chain.begin() + limit;
		std::deque<long>::iterator pos = std::lower_bound(low, high, value);
		std::deque<long>::size_type insertIndex =
			static_cast<std::deque<long>::size_type>(pos - chain.begin());

		chain.insert(pos, value);
		for (std::deque<long>::size_type j = 0; j < n; ++j)
		{
			if (bPos[j] >= insertIndex)
				bPos[j] += 1;
		}
	}

	if (hasStray)
	{
		std::deque<long>::iterator pos =
			std::lower_bound(chain.begin(), chain.end(), stray);
		chain.insert(pos, stray);
	}

	return (chain);
}

/* --------------------------------- display --------------------------------- */

template <typename T>
void PmergeMe::_printSequence(const std::string &label, const T &seq)
{
	if (!label.empty())
		std::cout << label << " ";
	bool first = true;
	for (typename T::const_iterator it = seq.begin(); it != seq.end(); ++it)
	{
		if (!first)
			std::cout << " ";
		std::cout << *it;
		first = false;
	}
	std::cout << std::endl;
}

/* ---------------------------------- run ------------------------------------- */

void PmergeMe::run(int argc, char **argv)
{
	_parseArgs(argc, argv, _vec);
	for (std::vector<long>::size_type i = 0; i < _vec.size(); ++i)
		_deq.push_back(_vec[i]);

	_printSequence("Before:", _vec);

	struct timeval start, end;

	gettimeofday(&start, 0);
	std::vector<long> sortedVec = _sortVector(_vec);
	gettimeofday(&end, 0);
	double vecTime = (end.tv_sec - start.tv_sec) * 1000000.0
		+ (end.tv_usec - start.tv_usec);

	gettimeofday(&start, 0);
	std::deque<long> sortedDeq = _sortDeque(_deq);
	gettimeofday(&end, 0);
	double deqTime = (end.tv_sec - start.tv_sec) * 1000000.0
		+ (end.tv_usec - start.tv_usec);

	std::cout << "After:" << std::endl;
	_printSequence("", sortedVec);

	std::cout.setf(std::ios::fixed);
	std::cout.precision(5);
	std::cout << "Time to process a range of " << sortedVec.size()
		<< " elements with std::vector : " << vecTime << " us" << std::endl;
	std::cout << "Time to process a range of " << sortedDeq.size()
		<< " elements with std::deque : " << deqTime << " us" << std::endl;
}
