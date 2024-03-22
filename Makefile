cc = gcc
src = main.c jeu.c stats.c
CFLAGS = -Wall -Wextra
OBJS = $(src:.c=.o)
DOC = ./doc
TARGET = bataille



link: compile
	$(cc)  $(OBJS) -o  $(TARGET)


compile:
	$(cc) -c  $(src) $(CFLAGs)


test: link

html:
	pandoc README.md -o $(DOC)/README.html

clean: compile
	rm -f $(OBJS) $(TARGET)

