
NAME = get_next_line

CC = cc
FLAGS = -Wall -Wextra -Werror
SRCDIR = .


SRCS = $(SRCDIR)/get_next_line.c \
	   $(SRCDIR)/get_next_line_utils.c \

OBJ = $(SRCS:$(SRCDIR)/%.c=%.o)

$(NAME): $(OBJ)
	ar rcs $(NAME) $(OBJ)

all: $(NAME)

clean:
	rm -rf $(OBJ)

fclean: clean
	rm -f $(NAME) $(OBJ)

re: fclean all