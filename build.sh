#!/bin/sh

set -xe

clang -o main main.c -I$HOME/.local/include -L$HOME/.local/lib -Wall -Wextra -pedantic -ggdb -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
