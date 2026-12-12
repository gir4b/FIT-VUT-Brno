CC = gcc
CFLAGS = -g -std=c11 -pedantic -Wall -Wextra
LDFLAGS = -lm

all: primes primes-i no-comment

primes: error.o primes.o eratosthenes.o
	$(CC) $(CFLAGS)  $^ -o $@ $(LDFLAGS)

primes-i: error.o primes-i.o eratosthenes.o bitarray.o
	$(CC) $(CFLAGS) -DUSE_INLINE  $^ -o $@ $(LDFLAGS)

no-comment: no-comment.o error.o
	$(CC) $(CFLAGS)  $^ -o $@ $(LDFLAGS)

error.o: error.c error.h
	$(CC) $(CFLAGS) -c $< -o $@

primes.o: primes.c bitarray.h
	$(CC) $(CFLAGS) -c $< -o $@

primes-i.o: primes.c bitarray.h
	$(CC) $(CFLAGS) -DUSE_INLINE -c $< -o $@

eratosthenes.o: eratosthenes.c bitarray.h
	$(CC) $(CFLAGS) -c $< -o $@

bitarray.o: bitarray.c bitarray.h
	$(CC) $(CFLAGS) -DUSE_INLINE -c $< -o $@

no-comment.o: no-comment.c error.h
	$(CC) $(CFLAGS) -c $< -o $@

run: all
	ulimit -s unlimited && ./primes
	ulimit -s unlimited && ./primes-i

#aj ked clean nieje v zadani, je dobre ho mat
clean:
	rm -f *.o primes primes-i no-comment




