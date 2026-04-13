##
## EPITECH PROJECT, 2025
## Makefile
## File description:
## Makefile for my_printf.
##

SRC = lib/pool/diucso.c \
      lib/pool/xfnz.c \
      lib/pool/e.c \
      lib/pool/e2.c \
      lib/pool/a.c \
      lib/pool/a2.c \
      lib/pool/w_diucso.c \
      lib/pool/w_xfa.c \
      lib/pool/w_nz.c \
      lib/pool/my_printf.c \
      lib/pool/functions.c \
      lib/trim1/function_setting_up.c \
      lib/trim1/radar.c \
      lib/errors.c \
      lib/header.c \
      lib/header2.c \
      lib/processes.c \
      lib/processes2.c \
      my_top.c

OBJ = $(SRC:.c=.o)

NAME = libmy.a

all: $(NAME)

$(NAME): $(OBJ)
	ar rc $(NAME) $(OBJ)
	epiclang my_top.c -L. -lmy -lm -lncurses -o my_top

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)
	rm my_top

re:     clean fclean all
