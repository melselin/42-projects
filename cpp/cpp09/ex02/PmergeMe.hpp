#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <vector>
#include <deque>
#include <string>

/*
** PmergeMe
** --------
** Implements the Ford-Johnson (merge-insertion) sort algorithm on a
** sequence of positive integers, once with std::vector and once with
** std::deque, so that the timings of the two containers can be compared.
**
** Both std::vector and std::deque are used here; std::map and std::stack,
** used respectively in ex00 and ex01, are forbidden in this exercise.
*/
class PmergeMe
{
	public:
		PmergeMe();
		PmergeMe(const PmergeMe &other);
		PmergeMe &operator=(const PmergeMe &other);
		~PmergeMe();

		void	run(int argc, char **argv);

	private:
		std::vector<long>	_vec;
		std::deque<long>	_deq;

		static void	_parseArgs(int argc, char **argv, std::vector<long> &out);
		static bool	_isValidNumberToken(const std::string &token);

		/* vector implementation */
		static std::vector<long>	_sortVector(std::vector<long> seq);
		static void	_vectorInsertionSort(std::vector<long> &chain,
					const std::vector<std::pair<long, long> > &pairs,
					std::vector<long>::size_type pendingStart);

		/* deque implementation */
		static std::deque<long>	_sortDeque(std::deque<long> seq);
		static void	_dequeInsertionSort(std::deque<long> &chain,
					const std::deque<std::pair<long, long> > &pairs,
					std::deque<long>::size_type pendingStart);

		template <typename T>
		static void	_printSequence(const std::string &label, const T &seq);

		static std::vector<long>	_jacobsthalInsertOrder(std::vector<long>::size_type count);
};

#endif
