#ifndef STRING_H
#define STRING_H

typedef unsigned int size_t;

char *my_strncpy(char *dest, const char *src, size_t n);
int uart_atoi(const char *s);
void uart_itoa(int num, char *buffer);
void uart_ftoa(float n, char *res);
float uart_atof(const char *s); 

#endif