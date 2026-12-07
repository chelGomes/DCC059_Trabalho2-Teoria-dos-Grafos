all:
	g++ -O2 -std=c++17 -Wall -Wextra -o trabalho src/*.cpp
clean:
	rm -f trabalho
