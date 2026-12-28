NAME = iter
CXX = c++
CXXFLAGS = -Wall -Wextra -Werror -std=c++98

SRC = main.cpp iter.hpp
OBJ = $(SRC:.cpp=.o)

all: $(NAME)

$(NAME): main.o
	$(CXX) $(CXXFLAGS) main.o -o $(NAME)

main.o: main.cpp iter.hpp
	$(CXX) $(CXXFLAGS) -c main.cpp -o main.o

clean:
	rm -f *.o

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
