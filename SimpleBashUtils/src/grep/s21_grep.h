#ifndef S21_GREP_H
#define S21_GREP_H

#include <regex.h>
#include <stdio.h>

typedef struct {
  int e_flags;
  int i_flags;
  int v_flags;
  int c_flags;
  int l_flags;
  int n_flags;
  int h_flags;
  int o_flags;
  int s_flags;
} all_flags;

int search_everything(int count, char* files[], char** poisk, char* file_list[],
                      int* countSize);
void process_all_files(char* poisk, char* file_list[], int countSize,
                       all_flags* names);
void process_with_file(FILE* file, char* filename, char* poisk,
                       all_flags* names, int any_files);
int check_flag(int count, char* files[], all_flags* names);
int check_line_match(char* line, all_flags* names, regex_t* regex);
void print_match_result(char* line, char* filename, int line_num,
                        all_flags* names, int multiple_files, regex_t* regex);

#endif