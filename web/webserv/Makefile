NAME = webserv

CXX = c++
CXXFLAGS = -Wall -Wextra -Werror -std=c++98 -Iincludes

SRCS = srcs/main.cpp \
       srcs/config/ConfigFile.cpp \
       srcs/network/EpollWrapper.cpp \
       srcs/network/SocketManager.cpp \
       srcs/network/HttpProtocolUtils.cpp \
       srcs/network/CgiSessionManager.cpp \
       srcs/network/ClientConnectionHandler.cpp \
       srcs/network/HttpServer.cpp \
       srcs/routing/Router.cpp \
       srcs/routing/FileServer.cpp \
       srcs/routing/CgiHandler.cpp \
       srcs/routing/ErrorHandler.cpp \
       srcs/http/request.cpp \
       srcs/http/response.cpp \
       srcs/http/validRequest.cpp \
       srcs/http/SessionManager.cpp

OBJS = $(SRCS:.cpp=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(NAME) $(OBJS)

srcs/%.o: srcs/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

srcs/config/%.o: srcs/config/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

srcs/network/%.o: srcs/network/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
