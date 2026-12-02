NAME = philo

SRC = src/main.c src/init.c src/parse.c src/parse_utils_1.c src/parse_utils_2.c src/string_utils.c src/utils.c src/terminate.c src/dinner.c src/sleep.c

CC = cc -Wall -Werror -Wextra 

OBJ = $(patsubst src/%.c, obj/%.o, $(SRC))

$(NAME) : $(OBJ)
		$(CC) -o $(NAME) $(OBJ)

obj/%.o: src/%.c
		@mkdir -p obj
		$(CC) -c $< -o $@
	
all: $(NAME)

clean:
	rm -rf ./obj

fclean: clean
		rm -rf $(NAME)

re: fclean all

.PHONY: clean fclean re all