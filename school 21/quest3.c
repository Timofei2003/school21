#include <stdio.h>
#include <stdlib.h>

int fibonacci(int n) {
    // Возвращение условий если вводимое число равно 0 или 1, то возвращается 0 или 1 так как эти числа в формуле Фибоначчи не изменны
    
    if (n == 0) return 0;
    if (n == 1) return 1;
    
    return fibonacci(n - 1) + fibonacci(n - 2);
}
    int main() {
        int n; // Вводимое число пользователем
        
        if (scanf("%d", &n) != 1 || n < 0) {  // Число вводимое пользователем не должно быть отрицательным или быть равно 1
            printf("n/a\n");
            return 1; // Ошибка ввода данных
        }
        int result = fibonacci(n);
        printf ("%d", result);
        
        return 0;
    }

