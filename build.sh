#!/bin/sh

set -xe

clang -o main main.c -I/home/nick/software/raylib-6.0/src/ -L/home/nick/software/raylib-6.0/src/ -Wall -Wextra -pedantic -ggdb -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
