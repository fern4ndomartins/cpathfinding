all:
	gcc main.c -o hello -lraylib -lwayland-client -lxkbcommon -lm -ldl
	./hello