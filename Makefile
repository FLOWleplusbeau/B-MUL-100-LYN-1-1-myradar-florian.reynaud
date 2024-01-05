##
## EPITECH PROJECT, 2023
## B-MUL-100-LYN-1-1-myhunter-florian.reynaud
## File description:
## Makefile
##

SRC	=	src/main.c	\
		src/linked_list.c \
		src/utility/sfvector2f_create.c	\
		src/simulation/create_simulation.c	\
		src/simulation/create_entities.c	\
		src/simulation/simulation_loop.c	\
		src/simulation/destroy_simulation.c	\
		src/simulation/do_simulation.c	\
		src/simulation/read_file.c	\
		src/plane/create_plane.c	\
		src/plane/destroy_plane.c	\
		src/plane/update_planes.c	\
		src/plane/planes_has_arrived.c	\
		src/plane/planes_collision.c	\
		src/tower/create_tower.c	\
		src/tower/destroy_tower.c	\
		src/tower/update_towers.c	\
		src/blueprint_plane/create_blueprint_plane.c	\
		src/blueprint_plane/blueprint_to_plane.c	\


NAME = my_radar

LIB_SRC	= 	$(wildcard	lib/my/*.c)

LIB_OBJ	=	$(LIB_SRC:.c=.o)

LIB_NAME	=	libmy.a

LIB_FLAG	=	-L./ -lmy -lm

CSFML_FLAG	=	-lcsfml-graphics -lcsfml-system -lcsfml-window -lcsfml-audio

all:	make_lib	compile

make_lib:	$(LIB_OBJ)
	ar	rc	$(LIB_NAME)	lib/my/*.o

compile:
	gcc -g3 -o $(NAME) $(SRC) $(LIB_FLAG) $(CSFML_FLAG)

clean:
	rm -f $(LIB_OBJ)

fclean: clean
	rm -f $(LIB_NAME) $(NAME)

re:	fclean	all
