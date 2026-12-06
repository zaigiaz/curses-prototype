FLAGS = -std=c99 -lncurses -lmenu -b -Wall -Wextra

build:
	tcc main.c $(FLAGS) -o curse_test

run:
	./curse_test

br:
	tcc main.c $(FLAGS) -o curse_test && ./curse_test

menu_example:
	tcc menu_example.c $(FLAGS) -o menu_test
