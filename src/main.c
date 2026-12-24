#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <termios.h>

#ifndef STDIN_FILENO
#define STDIN_FILENO 0
#endif /* STDIN_FILENO */


#define INPUT_BUFFER_SIZE 6


typedef struct {
  FILE* file_ptr;
  int error;
} FileWrapper;


typedef struct termios TermiosConfig;


//puts terminal into raw mode and returns the original config
TermiosConfig enter_raw() {
  TermiosConfig original, raw_mode;
  tcgetattr(STDIN_FILENO, &original);
  raw_mode = original;
  raw_mode.c_lflag ^= ICANON;
  raw_mode.c_lflag ^= ECHO;
  tcsetattr(STDIN_FILENO, TCSANOW, &raw_mode);
  return original;
}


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

  TermiosConfig original_terminal_config = enter_raw();
  printf("\e[2J\e[H");
  printf("| Enter a char of any kind|\n:: ");
  char input_buffer[INPUT_BUFFER_SIZE];
  fgets(input_buffer, INPUT_BUFFER_SIZE, stdin);
  printf("You entered: %s\n", input_buffer);
  for(int x=0; input_buffer[x]; x++ ) {
        printf("%02X ", input_buffer[x]);
    }
  putchar('\n');
  printf("| KTHXBAI\n");
  tcsetattr(STDIN_FILENO, TCSANOW, &original_terminal_config);


  return 0;
}
