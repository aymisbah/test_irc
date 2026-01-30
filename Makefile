NAME 	=	ircserv
CXX 		=	c++

HEADER 	=	./server/server.hpp \
			./client/client.hpp \
			./channel/channel.hpp \
			

CXXFLAGS 	= 	 -Wall -Wextra -Werror -std=c++98 -fsanitize=address 

SRC 	=	./server/server.cpp \
			./client/client.cpp \
			./channel/channel.cpp \
			./mode/mode.cpp \
			./mode/topic.cpp \
			./mode/privmsg.cpp \
			main.cpp \

OBJ 	= 	${SRC:.cpp=.o}

all: ${NAME}

${NAME} : ${OBJ}
	 ${CXX} $(CXXFLAGS) ${OBJ} -o ${NAME}

%.o : %.cpp $(HEADER) 
	 ${CXX} $(CXXFLAGS)  -c $< -o $@
	
clean :
	@rm -f ${OBJ}

re: fclean all

fclean : clean
	@rm -f ${NAME}
	
.PHONY: all clean fclean re