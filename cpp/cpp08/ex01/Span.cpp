#include "Span.hpp"
#include <algorithm>

Span::Span() : _max(0) {}

Span::Span(unsigned int n) : _max(n) {}

Span::Span(const Span &other) : _max(other._max), _v(other._v) {}

Span &Span::operator=(const Span &other)
{
    if (this != &other)
    {
        _max = other._max;
        _v = other._v;
    }
    return *this;
}

Span::~Span() {}

void Span::addNumber(int n)
{
    if (_v.size() >= _max)
        throw std::runtime_error("Span full");
    _v.push_back(n);
}

int Span::shortestSpan()
{
    if (_v.size() < 2)
        throw std::runtime_error("Not enough numbers");

    std::vector<int> tmp = _v;
    std::sort(tmp.begin(), tmp.end());

    int minSpan = tmp[1] - tmp[0];
    for (size_t i = 1; i < tmp.size(); i++)
    {
        int diff = tmp[i] - tmp[i - 1];
        if (diff < minSpan)
            minSpan = diff;
    }
    return minSpan;
}

int Span::longestSpan()
{
    if (_v.size() < 2)
        throw std::runtime_error("Not enough numbers");

    int min = *std::min_element(_v.begin(), _v.end());
    int max = *std::max_element(_v.begin(), _v.end());

    return max - min;
}
