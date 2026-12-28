#include "ScalarConverter.hpp"
#include <cstdlib>
#include <limits>
#include <cctype>
#include <cmath>

// ---------- TYPE CHECK ----------

static bool isPseudo(const std::string& s)
{
    return (s == "nan" || s == "nanf" ||
            s == "+inf" || s == "-inf" ||
            s == "+inff" || s == "-inff");
}

static bool isChar(const std::string& s)
{
    return (s.length() == 1 && !isdigit(s[0]));
}

static bool isInt(const std::string& s)
{
    int i = 0;

    if (s[i] == '+' || s[i] == '-')
        i++;

    if (i >= (int)s.length())
        return false;

    for (; i < (int)s.length(); i++)
    {
        if (!isdigit(s[i]))
            return false;
    }
    return true;
}

static bool isFloat(const std::string& s)
{
    if (s[s.length() - 1] != 'f')
        return false;

    bool dot = false;
    int i = 0;

    if (s[i] == '+' || s[i] == '-')
        i++;

    for (; i < (int)s.length() - 1; i++)
    {
        if (s[i] == '.')
        {
            if (dot)
                return false;
            dot = true;
        }
        else if (!isdigit(s[i]))
            return false;
    }
    return dot;
}

static bool isDouble(const std::string& s)
{
    bool dot = false;
    int i = 0;

    if (s[i] == '+' || s[i] == '-')
        i++;

    for (; i < (int)s.length(); i++)
    {
        if (s[i] == '.')
        {
            if (dot)
                return false;
            dot = true;
        }
        else if (!isdigit(s[i]))
            return false;
    }
    return dot;
}

// ---------- PRINT HELPERS ----------

static void printChar(double d)
{
    if (std::isnan(d) || d < 0 || d > 127)
    {
        std::cout << "char: impossible\n";
        return;
    }

    char c = static_cast<char>(d);

    if (!isprint(c))
        std::cout << "char: Non displayable\n";
    else
        std::cout << "char: '" << c << "'\n";
}

static void printInt(double d)
{
    if (std::isnan(d) ||
        d > std::numeric_limits<int>::max() ||
        d < std::numeric_limits<int>::min())
    {
        std::cout << "int: impossible\n";
        return;
    }

    std::cout << "int: " << static_cast<int>(d) << "\n";
}

static void printFloat(double d)
{
    float f = static_cast<float>(d);

    std::cout << "float: " << f;

    if (f == static_cast<int>(f))
        std::cout << ".0";

    std::cout << "f\n";
}

static void printDouble(double d)
{
    std::cout << "double: " << d;

    if (d == static_cast<int>(d))
        std::cout << ".0";

    std::cout << "\n";
}

// ---------- MAIN FUNCTION ----------

void ScalarConverter::convert(const std::string& literal)
{
    double value;

    // pseudo
    if (isPseudo(literal))
    {
        value = std::strtod(literal.c_str(), NULL);
    }
    else if (isChar(literal))
    {
        value = static_cast<double>(literal[0]);
    }
    else if (isInt(literal) || isDouble(literal) || isFloat(literal))
    {
        value = std::strtod(literal.c_str(), NULL);
    }
    else
    {
        std::cout << "char: impossible\n";
        std::cout << "int: impossible\n";
        std::cout << "float: impossible\n";
        std::cout << "double: impossible\n";
        return;
    }

    printChar(value);
    printInt(value);
    printFloat(value);
    printDouble(value);
}
