NAME := no
FLAGS := -Wall -Wextra -Werror
COMP := c++

SRC := main.cpp 

OBJ := $(SRC:%.cpp = %.o)

all : $(NAME)

$(NAME) : $(OBJ)
	$(COMP) $(FLAGS) $(OBJ) -o $@

%.o : %.cpp
	$(COMP) $(FLAGS) -c $< -o $@

clean :
	rm -rf $(OBJ)

fclean : clean
	rm -rf $(NAME)

re : fclean all
