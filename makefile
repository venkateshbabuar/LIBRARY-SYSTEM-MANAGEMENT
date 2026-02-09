
outfile: main.o library.o
	cc main.c library.c -o outfile

main.o: main.c library.h
	cc -c main.c

library.o: library.c library.h
	cc -c library.c

clean:
	rm -f *.o outfile

