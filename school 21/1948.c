#include <stdio.h>

int is_prime(int n) {
    if (n <= 1) return 0; // Числа <= 1 не являются простыми
    for (int i = 2; i * i <= n; i++) { // Проверяем делители до sqrt(n)
        int temp = n;
        while (temp > 0) {
            temp -= i;
        }
        if (temp == 0) // Если temp == 0, значит n делится на i
            return 0; // n не является простым
    }
    return 1; // n является простым
}

int largest_prime_factor(int a) {
    if (a <= 1) return -1; // Ошибка для a <= 1
    int largest = -1;

    for (int i = 2; i <= a; i++) {
        // Проверяем, является ли i делителем a через вычитание
        int temp = a;
        while (temp > 0) {
            temp -= i;
        }
        if (temp == 0 && is_prime(i)) {
            largest = i; // i - простой делитель
        }
    }
    return largest;
}

int main() {
    int a;
    printf("%d");
    if (scanf("%d", &a) != 1) {
        printf("n/a\n"); // Обработка ошибки
        return 1;
    }

    int result = largest_prime_factor(a);
    if (result == -1) {
        printf("n/a\n"); // Ошибка для a <= 1
    } else {
        printf("%d\n", result);
    }

    return 0;
}

