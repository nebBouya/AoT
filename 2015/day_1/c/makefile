CC = gcc
CFLAGS = -Wall

compile: compile_v1 compile_v2

compile_v1:
	$(CC) $(CFLAGS) -o moveSantaV1 move_santa.c -lcunit

compile_v2:
	$(CC) $(CFLAGS) -o moveSantaV2 move_santa_v2.c -lcunit

clean:
	rm -f moveSantaV1 moveSantaV2
