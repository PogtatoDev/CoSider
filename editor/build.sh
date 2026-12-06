#!/bin/bash

clang editor.c -o editor.out -lSDL2 -lSDL2_image -L../debug/ -I../include/ -lCoSider -g -O0
