#include <stdio.h>
#include <string.h>

void printCommandUsageError();

int main(int argc, char *argv[]) {

  if (3 != argc) {
    printCommandUsageError();
  } else {
    if (0 == strcmp(argv[1], "-c")) {
      FILE *pfile;

      pfile = fopen(argv[2], "r");

      if (NULL != pfile) {
        fseek(pfile, 0, SEEK_END);
        printf("\t%ld\t%s\n", ftell(pfile), argv[2]);
      } else {
        printf("Bad filepath.");
        printCommandUsageError();
      }

      fclose(pfile);
    } else if (0 == strcmp(argv[1], "-l")) {
      FILE *pfile = fopen(argv[2], "r");
      int counter = 0;

      while (1) {
        if (feof(pfile)) {
          counter++;
          fclose(pfile);
          break;
        }

        if ('\n' == fgetc(pfile)) {
          counter++;
        }
      }

      printf("\t%d\t%s\n", counter - 1, argv[2]);
    }
  }

  return 0;
}

void printCommandUsageError() {
  printf("Command usage: ccwc [option] [filepath].\n");
  printf("\t-c");
  printf("\t\t output the number of bytes.\n");
}
