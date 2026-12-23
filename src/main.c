#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>

typedef struct {
  FILE* file_ptr;
  int error;
} FileWrapper;


FileWrapper open_file(char* file_path, char* modes) {
  FILE* file_ptr;

  file_ptr = fopen(file_path, modes);
  fseek(file_ptr, 0, 0);
  FileWrapper file = {file_ptr, errno};

  return file;
}


void append_string(FILE* file_ptr, char* input_string) {
  rewind(file_ptr);
  fseek(file_ptr, -1, SEEK_END);
  fputs("\n", file_ptr);
  fputs(input_string, file_ptr);
  fputs("\n", file_ptr);
}


int main(void) {
  FileWrapper text_file = open_file("test.txt", "a+");
  if (text_file.error != 0) {
    printf("Error encountered while opening file: %s\n", strerror(text_file.error));
    return -1;
  }
  
  char data[80];
  while (fgets(data, sizeof(data), text_file.file_ptr) != NULL) {
    printf("%s", data);
  }

  append_string(text_file.file_ptr, "MAKER STAMP [&/]");
  fclose(text_file.file_ptr);

  return 0;
}
