#include "stdio.h"
#include "os.h"
#include "string.h"

void PRINT(char *format, ...) {
    char **arg = (char **)&format;
    arg++; 

    while (*format) {
        if (*format == '%') {
            format++;
            if (*format == 'd') {
                char buf[16];
                int val = *((int *)arg);
                uart_itoa(val, buf); 
                uart_puts(buf);
                arg++;
            } 
            else if (*format == 's') {
                char *str = *((char **)arg);
                if (str == 0) str = "(null)";
                uart_puts(str);
                arg++;
            }
        } else {
            uart_putc(*format);
        }
        format++;
    }
}

// Esta función es genial para mostrar tu resultado de "punto fijo"
void print_fixed(int valor_escalado) {
    int parte_entera = valor_escalado / 100;
    int parte_decimal = valor_escalado % 100;
    
    if (parte_decimal < 0) parte_decimal = -parte_decimal;

    // Usamos PRINT para mostrar los componentes
    PRINT("%d.", parte_entera);
    if (parte_decimal < 10) PRINT("0"); // Relleno para casos como .05
    PRINT("%d", parte_decimal);
}

void READ(void *ptr, int type) {
    char buffer[64];
    uart_gets_input(buffer, 64);
    
    if (buffer[0] == '\0') {
        if (type == TYPE_INT || type == TYPE_FIXED) *(int *)ptr = 0;
        return;
    }

    if (type == TYPE_INT) {
        *(int *)ptr = uart_atoi(buffer);
    } 
    else if (type == TYPE_FIXED) {
        // Tu idea: Leer el float y escalarlo x100 inmediatamente
        // Esto guarda 1.25 como 125 en un entero.
        *(int *)ptr = (int)(uart_atof(buffer) * 100.0f);
    }
    else if (type == TYPE_STR) {
        char *dest = (char *)ptr;
        int i = 0;
        while (buffer[i] != '\0' && i < 63) { 
            dest[i] = buffer[i];
            i++;
        }
        dest[i] = '\0';
    }
}