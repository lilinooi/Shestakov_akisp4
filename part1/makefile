CC     := gcc
LDFLAGS := -g -nostdlib -static
PROGS  := lab1_intel lab1_att

.PHONY: all run clean

all: $(PROGS)

%: %.s
	$(CC) $(LDFLAGS) $< -o $@

run: all
	./lab1_intel
	./lab1_att

clean:
	rm -f $(PROGS)
