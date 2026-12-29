#!/bin/bash

clang ./src/main.c -o ./bin/editor.out -lSDL2 -lSDL2_image -L../debug/ -I../include/ -lCoSider -g -O0
