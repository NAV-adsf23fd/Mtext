# gcc -O3 -march=native -Wall -Wextra mtext.c -o myvim
mtext: mtext.c
	gcc  -o mtext -Wall -Wextra -pedantic -std=c99
