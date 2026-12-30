#!/bin/bash

clang ./src/main.c -o ./bin/editor.exe -lmingw32 -lSDL2main -lSDL2 -lSDL2_image -L../debug/ -I../include/ -lCoSider -g -O0
