#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

// This global flag can be checked by the main loop.
// 'volatile sig_atomic_t' is a special type for variables shared
// with a signal handler to prevent certain compiler optimizations.
volatile sig_atomic_t exit_requested = 0;

void handle_sigint(int sig_num) {
    // if (exit_requested == 1) {
    //     // Exit on the second Ctrl+C
    //     char msg[] = "Exiting now.\n";
    //     write(STDOUT_FILENO, msg, sizeof(msg) - 1);
    //     _exit(0); // _exit is async-signal-safe
    // } else {
    //     exit_requested = 1;
    //     char msg[] = "\nCaught Ctrl+C! Press Ctrl+C again to exit.\n";
    //     write(STDOUT_FILENO, msg, sizeof(msg) - 1);
    // }
    printf("you press\n");
    exit(0);
}

int main() {
    // Register the handler for SIGINT (Ctrl+C).
    signal(SIGINT, handle_sigint);

    printf("Program running with custom Ctrl+C handler. PID: %d\n", getpid());
    printf("Press Ctrl+C to see the custom message.\n");

    // Loop forever to keep the program running.
    while (1) {
        sleep(1);
    }

    return 0; // This line is never reached.
}