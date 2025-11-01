// ===============================
// Лабораторна робота №4
// Завдання №1: Використання сигналів alarm() та signal()
// ===============================

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

// --- Обробник сигналу SIGALRM ---
// Викликається, коли спливає встановлений ліміт часу
void handle_timeout(int signo) {
    printf("\nЧас введення перевищено! Програма завершується.\n");
    exit(1);
}

// --- Функція для встановлення ліміту часу ---
// seconds — кількість секунд, після яких спрацьовує сигнал
void set_time_limit(int seconds) {
    // встановлюємо обробник сигналу SIGALRM
    signal(SIGALRM, handle_timeout);
    // запускаємо таймер
    alarm(seconds);
}

// --- Функція для скасування ліміту часу ---
void cancel_time_limit() {
    alarm(0); // вимикає попередній таймер
}

// --- Основна програма ---
int main() {
    char name[50];
    char surname[50];
    char group[20];

    printf("=== Введення реєстраційних даних користувача ===\n");
    printf("(Ви маєте 5 секунд на введення кожного пункту)\n\n");

    // --- Введення імені ---
    set_time_limit(5);
    printf("Введіть ім'я: ");
    scanf("%49s", name);
    cancel_time_limit();

    // --- Введення прізвища ---
    set_time_limit(5);
    printf("Введіть прізвище: ");
    scanf("%49s", surname);
    cancel_time_limit();

    // --- Введення групи ---
    set_time_limit(5);
    printf("Введіть групу: ");
    scanf("%19s", group);
    cancel_time_limit();

    printf("\n--- Дані успішно зчитано ---\n");
    printf("Ім'я: %s\n", name);
    printf("Прізвище: %s\n", surname);
    printf("Група: %s\n", group);

    printf("\nПрограма завершила роботу успішно.\n");
    return 0;
}
