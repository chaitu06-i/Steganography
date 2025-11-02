Obj = $(patsubst %.c, %.o, $(wildcard *.c))
STEGANO_25017B.exe : $(Obj)
	gcc -o $@ $^
clean :
	rm *.exe *.o



