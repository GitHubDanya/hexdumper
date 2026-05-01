#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define BYTES_PER_ROW 10

void print_safe_byte(unsigned char b);

int main(int argc, char* argv[])
{
  if (argc < 2)
  {
    printf("Usage: %s <filename>\n", argv[0]);
    return 1;
  }

  FILE *fp = fopen(argv[1], "rb");

  if (fp == NULL)
  {
    perror("Error opening file\n");
    return 1;
  }

  fseek(fp, 0, SEEK_END);
  long file_size = ftell(fp);
  rewind(fp);

  unsigned char *buffer = malloc(file_size);

  if (!buffer)
  {
    perror("Error allocating buffer size\n");
    return 1;
  }

  fread(buffer, 1, file_size, fp);

  for (int i = 0; i < file_size / sizeof(char) - BYTES_PER_ROW; i += BYTES_PER_ROW)
  {
    for (int b = 0; b < BYTES_PER_ROW; b++)
    {
      printf("0x%02x ", buffer[i+b]);
    }
    printf("     ");
    for (int b = 0; b < BYTES_PER_ROW; b++)
    {
      print_safe_byte(buffer[i+b]);
    }
    printf("\n");
  }

  free(buffer);
}

void print_safe_byte(unsigned char b) {
  if (b == '\n') {
    printf("\\n");
  } 
  else if (b == '\r') {
    printf("\\r");
  }
  else if (isprint(b)) {
    printf("%c", b);
  }
  else {
    printf("."); 
  }
}
