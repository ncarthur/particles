#!/bin/sh

set -xe

clang -o main main.c -I./raylib-5.5/src -L./raylib-5.5/src -Wall -Wextra -pedantic -ggdb -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
