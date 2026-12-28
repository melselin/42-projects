#ifndef TEMPLATEFUNCTIONS_HPP
#define TEMPLATEFUNCTIONS_HPP

// Swap two values
template <typename T>
void swap(T& a, T& b)
{
    T tmp = a;
    a = b;
    b = tmp;
}

// Return the smaller of two values, return second if equal
template <typename T>
T const& min(T const& a, T const& b)
{
    return (b < a ? b : a);
}

// Return the greater of two values, return second if equal
template <typename T>
T const& max(T const& a, T const& b)
{
    return (b > a ? b : a);
}

#endif // TEMPLATEFUNCTIONS_HPP
