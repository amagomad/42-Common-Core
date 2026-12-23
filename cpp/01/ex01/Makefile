CC= c++
SRC= Zombie.cpp zombieHorde.cpp main.cpp
FLAGS= -Wall -Wextra -Werror -std=c++98
NAME= zombieHorde
OBJ= $(SRC:.cpp=.o)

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

.PHONY: all clean fclean re