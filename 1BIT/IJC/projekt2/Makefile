CC=gcc
CFLAGS=-Wall -Wextra -std=c11

HTAB_OBJECTS=htab_hash_function.o htab_init.o htab_size.o htab_bucket_count.o htab_find.o htab_lookup_add.o \
			htab_erase.o htab_for_each.o htab_clear.o htab_free.o

all: tac maxwordcount maxwordcount-dynamic

tac: tac.c	
	$(CC) $(CFLAGS) tac.c -o tac

$(HTAB_OBJECTS): %.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

libhtab.a: $(HTAB_OBJECTS)
	ar rcs libhtab.a $(HTAB_OBJECTS)

maxwordcount: maxwordcount.o io.o libhtab.a
	$(CC) $(CFLAGS) maxwordcount.o io.o -L. -lhtab -o maxwordcount
  
HTAB_PIC_OBJECTS=$(HTAB_OBJECTS:.o=.pic.o)

$(HTAB_PIC_OBJECTS): %.pic.o: %.c
	$(CC) $(CFLAGS) -fPIC -c $< -o $@

libhtab.so: $(HTAB_PIC_OBJECTS)
	$(CC) -shared -o libhtab.so $(HTAB_PIC_OBJECTS)

maxwordcount-dynamic: maxwordcount.o io.o libhtab.so
	$(CC) $(CFLAGS) maxwordcount.o io.o -L. -lhtab -o maxwordcount-dynamic
clean:
	rm -f *.o *.a *.so tac maxwordcount maxwordcount-dynamic
