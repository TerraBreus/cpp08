NAME := easyfind
FLAGS := -Wall -Wextra -Werror -std=c++11
CPP = c++

all : $(NAME)

$(NAME) : main.cpp
	$(CPP) $(FLAGS) main.cpp -o $@

clean : 
	@echo "No objects for a simple program like this"

fclean : 
	rm -f $(NAME)

re : fclean all
	
