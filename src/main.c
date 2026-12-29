#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <termios.h>
#include <stdarg.h>

#ifndef STDIN_FILENO
#define STDIN_FILENO 0
#endif /* STDIN_FILENO */


#define INPUT_BUFFER_SIZE 6


typedef struct {
  FILE* file_ptr;
  int error;
} FileWrapper;


typedef struct termios TermiosConfig;
TermiosConfig original_terminal_config;


// puts terminal into raw mode, clears the screen, and send the cursor home
void start_session() {
  tcgetattr(STDIN_FILENO, &original_terminal_config);
  TermiosConfig raw_mode = original_terminal_config;
  raw_mode.c_lflag ^= ICANON;
  raw_mode.c_lflag ^= ECHO;
  tcsetattr(STDIN_FILENO, TCSANOW, &raw_mode);
  printf("\e[2J\e[H");

}


void end_session() {
  tcsetattr(STDIN_FILENO, TCSANOW, &original_terminal_config);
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
  
  //char data[80];
  //while (fgets(data, sizeof(data), text_file.file_ptr) != NULL) {
    //printf("%s", data);
  //}

  //append_string(text_file.file_ptr, "MAKER STAMP [&/]");
  fclose(text_file.file_ptr);

  printf("\033[?1049h\033[H");
  start_session();
    printf("| Enter a char of any kind|\n:: ");
  char input_buffer[INPUT_BUFFER_SIZE];
  fread(input_buffer, sizeof(char), INPUT_BUFFER_SIZE, stdin); // no fgets, exits on enter.
  printf("You entered: %s\n", input_buffer);
  for(int i = 0; input_buffer[i]; i++ ) {
        printf("%02X ", input_buffer[i]);
    }
  putchar('\n');
  printf("| KTHXBAI\n");
  tcsetattr(STDIN_FILENO, TCSANOW, &original_terminal_config);
  printf("\033[?1049l");

  return 0;
}
