#ifndef SPAN_HPP
#define SPAN_HPP

#include <vector>
#include <exception>
#include <stdexcept>

class Span
{
private:
    unsigned int _max;
    std::vector<int> _v;

public:
    Span();
    Span(unsigned int n);
    Span(const Span &other);
    Span &operator=(const Span &other);
    ~Span();

    void addNumber(int n);

    template <typename It>
    void addNumbers(It begin, It end)
    {
        if (_v.size() + std::distance(begin, end) > _max)
            throw std::runtime_error("Too many elements");

        _v.insert(_v.end(), begin, end);
    }

    int shortestSpan();
    int longestSpan();
};

#endif
