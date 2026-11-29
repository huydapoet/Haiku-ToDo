PROGRAM := TodoApp

all: $(PROGRAM)

$(PROGRAM): main.cpp
	g++ -std=c++11 main.cpp -o $(PROGRAM) -lbe

clean:
	rm -f $(PROGRAM)

.PHONY: all clean
