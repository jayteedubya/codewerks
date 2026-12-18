#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>

typedef struct {
  FILE* file_text;
  int error;
} FileWrapper;


FileWrapper open_file(char* file_path) {
  FILE* file_ptr;

  file_ptr = fopen(file_path, "r");

  FileWrapper file = {file_ptr, errno};

  return file;
}


int main(void) {
  FileWrapper text_file = open_file("test.txt");
  if (text_file.error != 0) {
    printf("Error encountered while opening file: %s", strerror(text_file.error));
    return -1;
  }
  
  char data[80];
  while (fgets(data, 80, text_file.file_text) != NULL) {
    printf("%s", data);
  }

  return 0;
}
