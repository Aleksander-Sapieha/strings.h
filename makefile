install:
	@install -m 644 src/strings.h /usr/local/include/sourceguy/strings.h

test:
	@mkdir -p tests/build
	@gcc -std=c23 tests/test.c -o tests/build/test
	@tests/build/test