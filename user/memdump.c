#include "kernel/types.h"
#include "user/user.h"
#include "kernel/fcntl.h"

void memdump(char *fmt, char *data);

int
main(int argc, char *argv[])
{
  if(argc == 1){
    printf("Example 1:\n");
    int a[2] = { 61810, 2025 };
    memdump("ii", (char*) a);
    
    printf("Example 2:\n");
    memdump("S", "a string");
    
    printf("Example 3:\n");
    char *s = "another";
    memdump("s", (char *) &s);

    struct sss {
      char *ptr;
      int num1;
      short num2;
      char byte;
      char bytes[8];
    } example;
    
    example.ptr = "hello";
    example.num1 = 1819438967;
    example.num2 = 100;
    example.byte = 'z';
    strcpy(example.bytes, "xyzzy");
    
    printf("Example 4:\n");
    memdump("pihcS", (char*) &example);
    
    printf("Example 5:\n");
    memdump("sccccc", (char*) &example);
  } else if(argc == 2){
    // format in argv[1], up to 512 bytes of data from standard input.
    char data[512];
    int n = 0;
    memset(data, '\0', sizeof(data));
    while(n < sizeof(data)){
      int nn = read(0, data + n, sizeof(data) - n);
      if(nn <= 0)
        break;
      n += nn;
    }
    memdump(argv[1], data);
  } else {
    printf("Usage: memdump [format]\n");
    exit(1);
  }
  exit(0);
}

void
memdump(char *fmt, char *data)
{
  // Your code here.
  while(*fmt != '\0') {
    char arg = *fmt;
    fmt = fmt + 1;

    switch (arg) {
      case 'i':
      {
        // print the next 4 bytes of the data as a 32-bit integer, in decimal.
        int *num = (int *)data;
        data = data + 4; // 跳过 4 字节
        printf("%d\n", *num);
      }
      break;
      case 'p':
      {
        //print the next 8 bytes of the data as a 64-bit integer, in hex. 
        long *num = (long *)data;
        data = data + 8;
        printf("%lx\n", *num);
      }
      break;
      case 'h':
      {
        // print the next 2 bytes of the data as a 16-bit integer, in decimal. 
        short *num = (short *)data;
        data = data + 2;
        printf("%d\n", *num);
      }
      break;
      case 'c':
      {
        // print the next 1 byte of the data as an 8-bit ASCII character. 
        char *c = (char *)data;
        data = data + 1;
        printf("%c\n", *c);
      }
      break;
      case 's':
      {
        // the next 8 bytes of the data contain a 64-bit pointer to a C string; print the string.
        char **str = (char **)data;
        data = data + 8;
        printf("%s\n", *str);
      }
      break;
      case 'S':
      {
        // the rest of the data contains the bytes of a null-terminated C string; print the string. 
        printf("%s\n", data);
      }
      break;
      default:
      ;
    }
  }
}
