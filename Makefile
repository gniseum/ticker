CPPFLAGS += -Wall -Wextra -Wpedantic

CFLAGS += -std=c11

ARFLAGS += -U

debug: CFLAGS += -g

profile: PFLAGS += -pg

BINS = ticker

all: $(BINS)

ticker: ticker.o bst.a inputFuncs.a

bst.a: bst.a(bst.o) bst.a(bst.h)

inputFuncs.a: inputFuncs.a(inputFuncs.o) inputFuncs.a(inputFuncs.h)

.PHONY: clean all

clean:
	$(RM) *.o *.a $(BINS)
