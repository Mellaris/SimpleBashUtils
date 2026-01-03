#ifndef S21_CAT_H
#define S21_CAT_H

#include <stdio.h>

typedef struct {
  int line_number;
  int simvol;
} values_cat;

typedef struct {
  int n_flags;
  int b_flags;
  int s_flags;
  int e_flags;
  int t_flags;
} all_flags;

int check_flag(int count, char* files[], all_flags* names);
int enter_flag(int count, char* files[], values_cat* values, all_flags* names);
int work_with_flags(int count, char* files[], values_cat* values,
                    all_flags* names);
void print_with_flags(int c, all_flags* names);
int writeFile(FILE* file, values_cat* values);
int readFile(int count, char* files[], values_cat* values);

#endif