#include "string.h"

// Minimal implementation of strncpy
char *my_strncpy(char *dest, const char *src, size_t n) {
    size_t i;
    for(i = 0; i < n && src[i] != '\0'; i++) {
        dest[i] = src[i];
    }
    for(; i < n; i++) {
        dest[i] = '\0';
    }
    return dest;
}

// Simple function to convert string to integer
int uart_atoi(const char *s) {
    int num = 0;
    int sign = 1;
    int i = 0;

    // Handle optional sign
    if (s[i] == '-') {
        sign = -1;
        i++;
    }

    for (; s[i] >= '0' && s[i] <= '9'; i++) {
        num = num * 10 + (s[i] - '0');
    }

    return sign * num;
}

// Function to convert integer to string
void uart_itoa(int num, char *buffer) {
    int i = 0;
    int is_negative = 0;

    if (num == 0) {
        buffer[i++] = '0';
        buffer[i] = '\0';
        return;
    }

    if (num < 0) {
        is_negative = 1;
        num = -num;
    }

    while (num > 0 && i < 14) { // Reserve space for sign and null terminator
        buffer[i++] = '0' + (num % 10);
        num /= 10;
    }

    if (is_negative) {
        buffer[i++] = '-';
    }

    buffer[i] = '\0';

    // Reverse the string
    int start = 0, end = i - 1;
    char temp;
    while (start < end) {
        temp = buffer[start];
        buffer[start] = buffer[end];
        buffer[end] = temp;
        start++;
        end--;
    }
}

//funcion para convertir float a string (2 decimales)
void uart_ftoa(float n, char *res) {

    int ipart = (int)n; //extraer parte entera

    float fpart = n - (float)ipart;//extraer parte decimal
    if (fpart < 0) fpart = -fpart;//negativos

    int fpart_int = (int)(fpart * 100 + 0.5f); 

    //entera a astring
    char temp_buf[16];
    uart_itoa(ipart, temp_buf);
    
    int i = 0;
    while(temp_buf[i] != '\0') {
        res[i] = temp_buf[i];
        i++;
    }

    res[i++] = '.';


    // Convertir la parte decimal -> Si la parte decimal es menor a 10. Hay que poner un cero manual
    if (fpart_int < 10) {
        res[i++] = '0';
    }
    
    uart_itoa(fpart_int, temp_buf);
    int j = 0;
    while(temp_buf[j] != '\0') {
        res[i++] = temp_buf[j];
        j++;
    }
    res[i] = '\0';
}

float uart_atof(const char *s) {
    float res = 0.0f;
    float factor = 1.0f;
    float sign = 1.0f;
    int found_dot = 0;

    if (*s == '-') { 
      
        sign = -1.0f; 
        s++; 
    }

    for (; *s; s++) {
        if (*s == '.') { 
            found_dot = 1; 
            continue; 
        }

        int digit = *s - '0';
        if (digit >= 0 && digit <= 9) {
            if (!found_dot) {
                res = res * 10.0f + digit;
            } else {
                factor /= 10.0f;
                res = res + (float)digit * factor;
            }
        } else {
            break; // Caracter nulo
        }
    }
    return res * sign;
}