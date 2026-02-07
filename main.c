#include "os.h" 
#include "stdio.h" //PRINT y READ
#include "string.h" // Para usar uart_itoa y uart_atoi
#define TYPE_FIXED 3 // Nuevo tipo para números de punto fijo

void main() {
    int op, n1, n2, res;

    while (1) {
        PRINT("\n--- MENU PRINCIPAL ---\n");
        PRINT("1. Sumar\n");
        PRINT("2. Restar\n");
        PRINT("3. Multiplicar\n");
        PRINT("4. Dividir\n");
        PRINT("Seleccione una opcion: ");
        READ(&op, TYPE_INT);

        if (op >= 1 && op <= 4) {
            PRINT("Ingrese primer numero: ");
            READ(&n1, TYPE_FIXED);
            PRINT("Ingrese segundo numero: ");
            READ(&n2, TYPE_FIXED);

            if (op == 1) res = n1 + n2;
            else if (op == 2) res = n1 - n2;
            else if (op == 3) res = (n1 * n2) / 100;
            else if (op == 4) {
                if (n2 != 0) {
                    res = (n1 * 100) / n2;
                } else {
                    PRINT("Error: Division por cero\n");
                    continue;
                }
            }

            PRINT("Resultado: ");
            print_fixed(res);
            PRINT("\n");
        } else {
            PRINT("Opcion no valida :(\n");
        }
    }
}