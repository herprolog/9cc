CFLAGS=-std=c11 -g -static
SRCS=codegen.c main.c parse.c
OBJS=$(SRCS:.c=.o)

9cc: $(OBJS)
	$(CC) -o 9cc $(OBJS) $(LDFLAGS)

$(OBJS): 9cc.h

test: 9cc test.c
	./test.sh

clean:
	rm -f 9cc *.o *~ tmp*

.PHONY: test clean
