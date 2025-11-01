// ===============================
// Лабораторна робота №4
// Завдання №2: робота з сигналами (SIGHUP, SIGTERM)
// ===============================

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <string.h>

char symbol = '*';
int count = 5;
int running = 1;

// --- функція читання конфігурації ---
void read_config() {
    FILE *f = fopen("config.txt", "r");
    if (f == NULL) {
        perror("Не вдалося відкрити config.txt");
        return;
    }

    char sym;
    int num;

    if (fscanf(f, " %c", &sym) == 1 && fscanf(f, "%d", &num) == 1) {
        symbol = sym;
        count = num;
        printf("\nКонфігурацію оновлено: символ '%c', кількість %d\n", symbol, count);
    } else {
        printf("\nПомилка читання config.txt. Використовуються попередні значення.\n");
    }
    fclose(f);
}

// --- обробник сигналів ---
void signal_handler(int signo) {
    if (signo == SIGHUP) {
        printf("\nОтримано сигнал SIGHUP — перечитую конфігурацію...\n");
        read_config();
    } else if (signo == SIGTERM) {
        printf("\nОтримано сигнал SIGTERM — завершую процес.\n");
        running = 0;
    }
}

// --- головна функція ---
int main() {
    // встановлення обробників
    signal(SIGHUP, signal_handler);
    signal(SIGTERM, signal_handler);

    // перше читання конфігурації
    read_config();

    printf("Процес запущено. PID = %d\n", getpid());
    printf("Для оновлення конфігурації: kill -SIGHUP %d\n", getpid());
    printf("Для завершення процесу: kill -SIGTERM %d\n\n", getpid());

    while (running) {
        for (int i = 0; i < count; i++) {
            printf("%c", symbol);
        }
        printf("\n");
        fflush(stdout);
        sleep(3);
    }

    printf("Процес завершено.\n");
    return 0;
}
