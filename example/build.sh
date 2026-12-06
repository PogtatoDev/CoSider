#!/bin/bash

clang game.c -o example.out -lSDL2 -lSDL2_image -L../bin/ -I../include/ -lCoSider
