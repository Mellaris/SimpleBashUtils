#include "s21_cat.h"

#include <stdio.h>
#include <stdlib.h>

int main(int count, char* files[]) {
  values_cat values = {1, 0};
  all_flags names = {0, 0, 0, 0, 0};
  if (count < 2) {
    printf("Error! \n");
    return 1;
  } else {
    check_flag(count, files, &names);
    enter_flag(count, files, &values, &names);
    return 0;
  }
}

int enter_flag(int count, char* files[], values_cat* values, all_flags* names) {
  if (names->n_flags == 1 || names->b_flags == 1 || names->s_flags == 1 ||
      names->e_flags == 1 || names->t_flags == 1) {
    work_with_flags(count, files, values, names);
  } else {
    readFile(count, files, values);
  }
  return 1;
}

int writeFile(FILE* file, values_cat* values) {
  while ((values->simvol = fgetc(file)) != EOF) {
    putchar(values->simvol);
  }
  return 1;
}

int readFile(int count, char* files[], values_cat* values) {
  for (int i = 1; i < count; i++) {
    FILE* file = fopen(files[i], "rb");
    if (file == NULL) {
      printf("Error with the file %s \n", files[i]);
      continue;
    } else {
      writeFile(file, values);
      fclose(file);
    }
  }
  return 1;
}

int check_flag(int count, char* files[], all_flags* names) {
  for (int i = 1; i < count; i++) {
    if (files[i][0] == '-') {
      for (int j = 1; files[i][j] != '\0'; j++) {
        switch (files[i][j]) {
          case 'n':
            names->n_flags = 1;
            break;
          case 'b':
            names->b_flags = 1;
            break;
          case 's':
            names->s_flags = 1;
            break;
          case 'e':
            names->e_flags = 1;
            break;
          case 't':
            names->t_flags = 1;
            break;
          default:
            printf("Error");
            break;
        }
      }
    }
  }
  return 1;
}

int work_with_flags(int count, char* files[], values_cat* values,
                    all_flags* names) {
  for (int i = 1; i < count; i++) {
    if (files[i][0] == '-') continue;
    FILE* file = fopen(files[i], "rb");
    if (file == NULL) {
      printf("Error with the file %s \n", files[i]);
      continue;
    }
    values->line_number = 1;
    int counter = 0;
    int new_line = 1;
    while ((values->simvol = fgetc(file)) != EOF) {
      if (names->s_flags && values->simvol == '\n') {
        counter++;
        if (counter > 1) continue;
      } else if (names->s_flags && values->simvol != '\n') {
        counter = 0;
      }
      if (new_line) {
        if (names->b_flags && values->simvol != '\n') {
          printf("%6d\t", values->line_number++);
        } else if (names->n_flags && names->b_flags != 1) {
          printf("%6d\t", values->line_number++);
        }
        new_line = 0;
      }
      print_with_flags(values->simvol, names);
      if (values->simvol == '\n') {
        new_line = 1;
      }
    }
    fclose(file);
  }
  return 1;
}

void print_with_flags(int c, all_flags* names) {
  int show_printing = (names->t_flags || names->e_flags);

  if (show_printing) {
    if (c == 127) {
      printf("^?");
    } else if (c < 32 && c != 9 && c != 10) {
      printf("^%c", c + 64);
    } else {
      if (names->t_flags && c == 9) {
        printf("^I");
      } else if (names->e_flags && c == 10) {
        printf("$");
        putchar('\n');
      } else {
        putchar(c);
      }
    }
  } else {
    if (c == 9) {
      printf("\t");
    } else if (c == 10) {
      putchar('\n');
    } else {
      putchar(c);
    }
  }
}