FILE = main.cpp \
	Graph.cpp \
	Vector2.cpp

OBJ = $(FILE:.cpp=.o) 

CXX = c++

CXXFLAGS = -std=c++98 -Wall -Wextra -Werror

NAME = graph

all: $(NAME)

$(NAME): $(OBJ)
	@$(CXX) $(CXXFLAGS) -o $(NAME) $(OBJ)
	@echo "ok compilation"

$(OBJ): $(FILE)
	@$(CXX) $(CXXFLAGS) -c $(FILE)

clean:
	@rm -f *.o

fclean: clean
	@rm -f $(NAME)
	@echo "ok fclean"

re: fclean all

.PHONY: all clean fclean re
