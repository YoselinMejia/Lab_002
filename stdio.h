//Language Library Level
#ifndef STDIO_H
#define STDIO_H

// Definimos tipos para nuestra función READ
#define TYPE_INT 0
#define TYPE_STR 1
#define TYPE_FLOAT 2
#define TYPE_FIXED 3

void PRINT(char *format, ...);
void READ(void *ptr, int type);
void print_fixed(int valor_escalado);
#endif
