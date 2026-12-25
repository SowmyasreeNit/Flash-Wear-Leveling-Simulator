FLAGS = -Wall -Wextra -Werror -pedantic
.PHONY: test clean sim
test: sim
	./sim hot
	./sim mixed
	./sim uniform
	! ./sim invalid 2>/dev/null
sim:
	$(CC) -std=c11 $(FLAGS) flash/sim.c -o sim
clean:
	rm -f sim
