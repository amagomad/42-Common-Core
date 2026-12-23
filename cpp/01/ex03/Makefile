CC= c++
FLAGS= -Wall -Wextra -Werror -std=c++98
SRC= HumanA.cpp HumanB.cpp Weapon.cpp main.cpp
NAME= violence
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

.PHONY: fclean clean all re