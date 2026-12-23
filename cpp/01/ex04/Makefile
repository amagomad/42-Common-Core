CC= c++
FLAGS= -Wall -Wextra -Werror -std=c++98
SRC= Replace.cpp main.cpp
OBJ= $(SRC:.cpp=.o)
NAME=replace

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(FLAGS) $(SRC) -o $(NAME)

%.o: %.cpp
	$(CC) $(FLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: fclean clean all re