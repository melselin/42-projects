#include "Zombie.hpp"

Zombie*		newZombie(std::string name);
void		randomChump(std::string name);

int	main(void)
{
	Zombie*	heapZombie = newZombie("HeapZ");
	heapZombie->announce();
	delete heapZombie;

	randomChump("StackZ");

	return 0;
}
