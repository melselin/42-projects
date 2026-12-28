#ifndef RPN_HPP
#define RPN_HPP

#include <string>
#include <stack>

/*
** RPN
** ---
** Evaluates a Reverse Polish Notation expression using std::stack
** (a container adaptor, built on top of std::deque by default).
** This is a different container from the one used in ex00 (std::map).
*/
class RPN
{
	public:
		RPN();
		RPN(const RPN &other);
		RPN &operator=(const RPN &other);
		~RPN();

		double	evaluate(const std::string &expression);

	private:
		std::stack<double>	_stack;

		void	_processToken(const std::string &token);
		void	_applyOperator(char op);
		static bool	_isOperator(const std::string &token);
		static bool	_isNumber(const std::string &token);
};

#endif
