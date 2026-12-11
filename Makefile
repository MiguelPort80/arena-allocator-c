.DEFAULT_GOAL := help

.PHONY: help build test clean

SOURCES := $(wildcard src/*.c)
OBJECTS := $(patsubst src/%.c,build/%.o,$(SOURCES))

help:
	@grep -E '^[a-zA-Z_-]+:.*##' $(MAKEFILE_LIST) | \
	awk 'BEGIN {FS = ":.*##"}; {printf "  make %-12s %s\n", $$1, $$2}'

build: $(SOURCES)
	@mkdir -p build
	$(CC) -g -Wall -Wextra -fsanitize=address -pedantic -fno-omit-frame-pointer $(SOURCES) -o $(OBJECTS) -lm		

test: ## Executa os testes

clean: ## Remove os arquivos gerados
	rm -rf build

