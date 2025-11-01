// ===============================
// Лабораторна робота №4
// Завдання №3: Взаємодія між процесами через сигнали
// ===============================

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>

// --- Обробник сигналів у дочірньому процесі ---
void child_handler(int signo) {
    if (signo == SIGUSR1) {
        printf("Дочірній процес: отримано сигнал SIGUSR1\n");
    } else if (signo == SIGUSR2) {
        printf("Дочірній процес: отримано сигнал SIGUSR2\n");
    } else if (signo == SIGTERM) {
        printf("Дочірній процес: отримано сигнал SIGTERM — завершення роботи.\n");
        exit(0);
    }
}

int main() {
    pid_t pid = fork(); // створюємо дочірній процес

    if (pid < 0) {
        perror("Помилка створення процесу");
        exit(1);
    }

    if (pid == 0) {
        // --- дочірній процес ---
        signal(SIGUSR1, child_handler);
        signal(SIGUSR2, child_handler);
        signal(SIGTERM, child_handler);

        printf("Дочірній процес запущено. PID = %d\n", getpid());

        // нескінченне очікування сигналів
        while (1) {
            pause(); // очікування сигналу
        }
    } 
    else {
        // --- батьківський процес ---
        printf("Батьківський процес запущено. PID = %d, PID дитини = %d\n", getpid(), pid);

        sleep(2);
        printf("Батьківський процес: надсилаю SIGUSR1\n");
        kill(pid, SIGUSR1);

        sleep(2);
        printf("Батьківський процес: надсилаю SIGUSR2\n");
        kill(pid, SIGUSR2);

        sleep(2);
        printf("Батьківський процес: надсилаю SIGTERM\n");
        kill(pid, SIGTERM);

        printf("Батьківський процес завершив роботу.\n");
    }

    return 0;
}
