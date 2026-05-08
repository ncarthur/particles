#!/bin/sh

set -xe

clang -o main main.c -I$HOME/software/raylib-6.0/src/ -L$HOME/software/raylib-6.0/src/ -Wall -Wextra -pedantic -ggdb -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
