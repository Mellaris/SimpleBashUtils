#include "s21_grep.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define BUFFER_SIZE 1024

int main(int count, char* files[]) {
  char* poisk = NULL;
  char* file_list[100];
  int countSize = 0;
  all_flags names = {0, 0, 0, 0, 0, 0, 0, 0, 0};
  if (count < 3) {
    printf("Error! \n");
    return 1;
  } else {
    search_everything(count, files, &poisk, file_list, &countSize);
    check_flag(count, files, &names);
    process_all_files(poisk, file_list, countSize, &names);
  }
  return 0;
}

void process_all_files(char* poisk, char* file_list[], int countSize,
                       all_flags* names) {
  int any_files = (countSize > 1);

  for (int i = 0; i < countSize; i++) {
    FILE* file = fopen(file_list[i], "rb");
    if (file == NULL) {
      if (!names->s_flags) {
        printf("Error: %s: No such file or directory\n", file_list[i]);
      }
      continue;
    }
    process_with_file(file, file_list[i], poisk, names, any_files);
    fclose(file);
  }
}

void process_with_file(FILE* file, char* filename, char* poisk,
                       all_flags* names, int any_files) {
  char line[BUFFER_SIZE];
  int line_num = 0;
  int match_count = 0;

  regex_t regex;
  int reg_flags = REG_EXTENDED | REG_NEWLINE;
  if (names->i_flags) {
    reg_flags |= REG_ICASE;
  }

  if (regcomp(&regex, poisk, reg_flags) != 0) {
    if (!names->s_flags) {
      fprintf(stderr, "Invalid regex pattern: %s\n", poisk);
    }
    regfree(&regex);
    return;
  }

  while (fgets(line, BUFFER_SIZE, file)) {
    line_num++;
    int matches = check_line_match(line, names, &regex);
    if (matches) {
      match_count++;
      if (names->l_flags) {
        printf("%s\n", filename);
        break;
      }
      if (!names->c_flags && !names->l_flags) {
        print_match_result(line, filename, line_num, names, any_files, &regex);
      }
    }
  }
  if (names->c_flags && !names->l_flags) {
    if (any_files && !names->h_flags) {
      printf("%s:", filename);
    }
    printf("%d\n", match_count);
  }
  regfree(&regex);
}

int check_line_match(char* line, all_flags* names, regex_t* regex) {
  int matches = 0;
  char line_copy[BUFFER_SIZE];

  strcpy(line_copy, line);
  size_t len = strlen(line_copy);
  if (len > 0 && line_copy[len - 1] == '\n') {
    line_copy[len - 1] = '\0';
  }

  int regex_result = regexec(regex, line_copy, 0, NULL, 0);
  matches = (regex_result == 0);

  if (names->v_flags) {
    matches = !matches;
  }

  return matches;
}

int search_everything(int count, char* files[], char** poisk, char* file_list[],
                      int* countSize) {
  *countSize = 0;
  *poisk = NULL;
  int skip_next = 0;
  for (int i = 1; i < count; i++) {
    if (skip_next) {
      skip_next = 0;
      continue;
    }

    if (files[i][0] == '-') {
      if (strstr(files[i], "e") != NULL) {
        if (i + 1 < count) {
          *poisk = files[i + 1];
          skip_next = 1;
        }
      }
      continue;
    }
    if (*poisk == NULL) {
      *poisk = files[i];
    } else {
      file_list[*countSize] = files[i];
      (*countSize)++;
    }
  }
  return 1;
}

void print_match_result(char* line, char* filename, int line_num,
                        all_flags* names, int multiple_files, regex_t* regex) {
  if (multiple_files && !names->h_flags && filename[0] != '\0') {
    printf("%s:", filename);
  }

  if (names->n_flags) {
    printf("%d:", line_num);
  }

  if (names->o_flags && regex != NULL) {
    regmatch_t match;
    const char* search_start = line;
    char line_copy[BUFFER_SIZE];
    strcpy(line_copy, line);
    size_t len = strlen(line_copy);
    if (len > 0 && line_copy[len - 1] == '\n') {
      line_copy[len - 1] = '\0';
    }

    while (regexec(regex, search_start, 1, &match, 0) == 0) {
      if (match.rm_so == -1) break;

      for (int i = match.rm_so; i < match.rm_eo; i++) {
        putchar(search_start[i]);
      }
      putchar('\n');

      search_start += match.rm_eo;
      if (*search_start == '\0') break;
    }
  } else {
    printf("%s", line);
    if (line[strlen(line) - 1] != '\n') printf("\n");
  }
}

int check_flag(int count, char* files[], all_flags* names) {
  for (int i = 1; i < count; i++) {
    if (files[i][0] == '-') {
      for (int j = 1; files[i][j] != '\0'; j++) {
        switch (files[i][j]) {
          case 'e':
            names->e_flags = 1;
            break;
          case 'i':
            names->i_flags = 1;
            break;
          case 'v':
            names->v_flags = 1;
            break;
          case 'c':
            names->c_flags = 1;
            break;
          case 'l':
            names->l_flags = 1;
            break;
          case 'n':
            names->n_flags = 1;
            break;
          case 'h':
            names->h_flags = 1;
            break;
          case 'o':
            names->o_flags = 1;
            if (names->v_flags || names->c_flags || names->l_flags) {
              names->o_flags = 0;
            }
            break;
          case 's':
            names->s_flags = 1;
            break;
          default:
            printf("Error: Unknown flag '%c'\n", files[i][j]);
            break;
        }
      }
    }
  }
  if (names->c_flags && names->l_flags) {
    names->c_flags = 0;
  }
  return 1;
}