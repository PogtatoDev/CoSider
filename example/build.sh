#!/bin/bash

clang game.c -o example.out -lSDL2 -lSDL2_image -L../debug/ -I../include/ -lCoSider
