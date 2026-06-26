CLANG=clang-23

run: build/program
	cd build && ./program

build/add.o: src/add.ll
	mkdir -p build
	$(CLANG) -c src/add.ll -o build/add.o

build/main.o: src/main.c
	mkdir -p build
	$(CLANG) -c src/main.c -o build/main.o

build/program: build/main.o build/add.o
	$(CLANG) build/main.o build/add.o -o build/program

clean:
	rm -rf build
