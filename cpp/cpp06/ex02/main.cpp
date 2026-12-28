#include <iostream>
#include <cstdlib>
#include <ctime>
#include "Base.hpp"

// function prototypes
Base* generate(void);
void identify(Base* p);
void identify(Base& p);

int main()
{
	std::srand(std::time(0));

	Base* obj = generate();

	std::cout << "Pointer identify: ";
	identify(obj);

	std::cout << "Reference identify: ";
	identify(*obj);

	delete obj;
	return 0;
}
