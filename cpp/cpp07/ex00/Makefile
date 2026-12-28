NAME = whatever
CXX = c++
CXXFLAGS = -Wall -Wextra -Werror -std=c++98

SRC = main.cpp whatever.hpp
OBJ = $(SRC:.cpp=.o)

all: $(NAME)

$(NAME): main.o
	$(CXX) $(CXXFLAGS) main.o -o $(NAME)

main.o: main.cpp whatever.hpp
	$(CXX) $(CXXFLAGS) -c main.cpp -o main.o

clean:
	rm -f *.o

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
