

/*
 * signals.c
 *
 * SIGNAL HANDLING IN C
 *
 * Compile:
 *     gcc -Wall -Wextra -Wpedantic -std=c11 signals.c -o signals
 *
 * Run:
 *     ./signals
 *
 * Stop:
 *     Ctrl+C
 */

#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

/* ============================================================
 * 1. WHAT IS A SIGNAL?
 * ============================================================
 *
 * A signal is a software notification sent to a process to
 * notify it that a particular event has occurred.
 *
 * Signals can originate from:
 *
 *     - The operating system.
 *     - Another process.
 *     - The user (Ctrl+C, Ctrl+Z).
 *     - The process itself (raise()).
 *
 * Examples:
 *
 *     SIGINT   Interrupt (Ctrl+C)
 *     SIGTERM  Termination request
 *     SIGKILL  Forcefully terminate
 *     SIGSEGV  Invalid memory access
 */

/* ============================================================
 * 2. DEFAULT SIGNAL BEHAVIOUR
 * ============================================================
 *
 * Signals have default actions:
 *
 *     Terminate: Process terminates.
 *     Ignore:    Signal is ignored.
 *     Stop:      Process stops.
 *     Continue:  Process resumes.
 *
 * Example:
 *
 *     int main(void) {
 *         while (1) {
 *             printf("Hello world\n");
 *         }
 *     }
 *
 * Pressing Ctrl+C sends SIGINT.
 * Its default action is to terminate the process.
 *
 * A process can customize most signal behaviours.
 * SIGKILL and SIGSTOP cannot be caught or ignored.
 */

/* ============================================================
 * 3. USER-DEFINED SIGNAL HANDLER
 * ============================================================
 *
 * A signal handler is a function called when a particular
 * signal is delivered to the process.
 *
 * Syntax:
 *
 *     void handler(int signal_number);
 *
 * IMPORTANT:
 * Signal handlers have restrictions.
 * Avoid printf(), malloc(), exit(), and other functions that
 * are not async-signal-safe inside a handler.
 *
 * write() and _exit() are async-signal-safe.
 */

void signal_handler(int sig) {
    if (sig == SIGINT) {
        const char msg[] = "\nCaught SIGINT (Ctrl+C)\n";
        write(STDOUT_FILENO, msg, sizeof(msg) - 1);
    } else if (sig == SIGTERM) {
        const char msg[] = "\nCaught SIGTERM\n";
        write(STDOUT_FILENO, msg, sizeof(msg) - 1);
    } else if (sig == SIGUSR1) {
        const char msg[] = "\nCaught SIGUSR1\n";
        write(STDOUT_FILENO, msg, sizeof(msg) - 1);
    }
}

/* ============================================================
 * 4. signal()
 * ============================================================
 *
 * Registers a signal handler.
 *
 * Syntax:
 *
 *     signal(signal_type, handler_function);
 *
 * Example:
 *
 *     signal(SIGINT, signal_handler);
 *
 * SIG_ERR is returned if registration fails.
 *
 * Note: sigaction() is generally preferred for more reliable
 * POSIX signal handling.
 */

/* ============================================================
 * 5. raise()
 * ============================================================
 *
 * Sends a signal to the current process.
 *
 * Syntax:
 *
 *     raise(signal_type);
 *
 * Example:
 *
 *     raise(SIGINT);
 *
 * Returns:
 *     0 on success.
 *     Non-zero on failure.
 */

/* ============================================================
 * 6. kill()
 * ============================================================
 *
 * Sends a signal to another process or process group.
 *
 * Syntax:
 *
 *     kill(pid, signal_type);
 *
 * Example:
 *
 *     kill(pid, SIGTERM);
 *
 * Returns:
 *     0 on success.
 *     -1 on failure.
 *
 * getpid() returns the current process ID.
 *
 * Example:
 *
 *     pid_t pid = getpid();
 *     kill(pid, SIGUSR1);
 *
 * Note: kill() is a POSIX function.
 */

/* ============================================================
 * 7. COMMON SIGNAL TYPES
 * ============================================================
 *
 * Signal      Description                 Default action
 *
 * SIGABRT     Abnormal termination        Terminate
 * SIGFPE      Arithmetic exception        Terminate
 * SIGILL      Illegal instruction         Terminate
 * SIGINT      Keyboard interrupt          Terminate
 * SIGSEGV     Invalid memory access       Terminate
 * SIGTERM     Termination request         Terminate
 * SIGKILL     Forceful termination        Terminate
 * SIGBUS      Bus error                   Terminate
 * SIGQUIT     Quit from terminal          Terminate + core
 * SIGCHLD     Child process status change Ignore
 * SIGCONT     Continue stopped process    Continue
 * SIGTSTP     Terminal stop (Ctrl+Z)      Stop
 *
 * Signal numbers and some default actions are system-dependent.
 */

/* ============================================================
 * 8. MAIN
 * ============================================================
 */

int main(void) {
    printf("Process ID: %ld\n", (long)getpid());

    // Register custom handlers
    if (signal(SIGINT, signal_handler) == SIG_ERR) {
        perror("signal SIGINT");
        return EXIT_FAILURE;
    }

    if (signal(SIGTERM, signal_handler) == SIG_ERR) {
        perror("signal SIGTERM");
        return EXIT_FAILURE;
    }

    if (signal(SIGUSR1, signal_handler) == SIG_ERR) {
        perror("signal SIGUSR1");
        return EXIT_FAILURE;
    }

    printf("\nSignal handlers registered.\n");

    // Generate a signal manually using raise()
    printf("\nGenerating SIGUSR1 using raise()...\n");

    if (raise(SIGUSR1) != 0) {
        perror("raise");
        return EXIT_FAILURE;
    }

    // Generate a signal using kill()
    printf("\nGenerating SIGUSR1 using kill()...\n");

    if (kill(getpid(), SIGUSR1) == -1) {
        perror("kill");
        return EXIT_FAILURE;
    }

    printf("\nWaiting for signals...\n");
    printf("Press Ctrl+C to send SIGINT.\n");
    printf("Send SIGTERM using: kill -TERM %ld\n", (long)getpid());

    // Keep the process alive to receive signals
    for (;;) {
        pause();
    }

    return EXIT_SUCCESS;
}

// Important commands to experiment with
// While the program is running, open another terminal:

// # Send SIGINT
// kill -INT PID
//
// # Send SIGTERM
// kill -TERM PID
//
// # Send SIGUSR1
// kill -USR1 PID
//
// # Forcefully terminate (cannot be caught)
// kill -KILL PID

// Replace PID with the process ID printed by the program.

// Important distinction
// Function	Purpose
// signal()	Register a signal handler
// raise()	Send a signal to the current process
// kill()	Send a signal to a process or process group
// getpid()	Get the current process ID
// pause()	Wait until a signal is caught
// write()	Write directly to a file descriptor
