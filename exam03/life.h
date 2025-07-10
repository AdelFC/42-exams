#ifndef LIFE_H
#define LIFE_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

char **create_board(int w, int h);
void draw(char **b, int w, int h);
void evolve(char **b, int w, int h);
void free_board(char **b, int h);
int neighbors(char **b, int w, int h, int x, int y);
void print_board(char **b, int w, int h);

#endif