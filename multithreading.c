

/*
 * MULTITHREADING IN C
 *
 * POSIX Threads (pthreads)
 *
 * Compile:
 *   gcc -Wall -Wextra -Wpedantic -std=c11 -g \
 *       -fsanitize=address,undefined multithreading.c -o multithreading
 * -pthread
 *
 * Run:
 *   ./multithreading
 *
 * IMPORTANT:
 *   - A thread is an independent sequence of execution.
 *   - Threads within a process share memory and resources.
 *   - Each thread has its own stack, registers, and program counter.
 */

#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

/* ============================================================
 * 1. BASIC THREAD CREATION
 *
 * pthread_create() creates a new thread.
 *
 * Syntax:
 * pthread_create(&thread, attributes, function, argument);
 *
 * Arguments:
 *   thread     - Stores the new thread ID.
 *   attributes - NULL means default attributes.
 *   function   - Function the thread will execute.
 *   argument   - Argument passed to the thread function.
 *
 * Thread functions must have this signature:
 *   void *function(void *arg);
 * ============================================================ */

void *basic_thread(void *arg) {
    (void)arg;

    printf("[Basic] Thread is running.\n");

    return NULL;
}

/* ============================================================
 * 2. PASSING ARGUMENTS TO A THREAD
 *
 * The fourth argument of pthread_create() is passed to the
 * thread function.
 * ============================================================ */

void *greet_thread(void *arg) {
    const char *name = arg;

    printf("[Argument] Hello, %s!\n", name);

    return NULL;
}

/* ============================================================
 * 3. WAITING FOR A THREAD TO FINISH
 *
 * pthread_join() blocks the calling thread until the specified
 * thread terminates.
 *
 * The second argument can receive the thread's return value.
 * Pass NULL if you do not need it.
 * ============================================================ */

void *calculate_thread(void *arg) {
    int *result = arg;

    *result = 10 + 20;

    printf("[Join] Calculation completed.\n");

    return NULL;
}

/* ============================================================
 * 4. EXPLICITLY TERMINATING A THREAD
 *
 * pthread_exit() terminates the calling thread.
 *
 * The value passed to pthread_exit() can be collected using
 * pthread_join().
 * ============================================================ */

void *exit_thread(void *arg) {
    (void)arg;

    printf("[Exit] Thread is running.\n");

    pthread_exit(NULL);

    /* This statement never executes. */
    return NULL;
}

/* ============================================================
 * 5. GETTING THE CURRENT THREAD ID
 *
 * pthread_self() returns the ID of the calling thread.
 *
 * pthread_equal() compares two pthread_t values portably.
 * Do not assume pthread_t is an integer or print it using
 * %lu on every platform.
 * ============================================================ */

void *identify_thread(void *arg) {
    (void)arg;

    pthread_t current = pthread_self();

    printf("[ID] Current thread is running.\n");

    if (pthread_equal(current, pthread_self())) {
        printf("[ID] Thread IDs match.\n");
    }

    return NULL;
}

/* ============================================================
 * 6. SHARED DATA AND RACE CONDITIONS
 *
 * A race condition occurs when multiple threads access shared
 * data concurrently and at least one access modifies it
 * without proper synchronization.
 *
 * A mutex protects shared data.
 * ============================================================ */

#define THREAD_COUNT 4
#define INCREMENTS 100000

int counter = 0;

pthread_mutex_t counter_mutex = PTHREAD_MUTEX_INITIALIZER;

void *increment_thread(void *arg) {
    (void)arg;

    for (int i = 0; i < INCREMENTS; i++) {
        pthread_mutex_lock(&counter_mutex);

        counter++;

        pthread_mutex_unlock(&counter_mutex);
    }

    return NULL;
}

/* ============================================================
 * 7. CANCELLING A THREAD
 *
 * pthread_cancel() sends a cancellation request.
 *
 * Cancellation is deferred by default. The target thread
 * responds at cancellation points such as sleep().
 *
 * pthread_join() waits for the cancelled thread to terminate.
 * PTHREAD_CANCELED identifies a thread cancelled this way.
 * ============================================================ */

void *long_running_thread(void *arg) {
    (void)arg;

    while (1) {
        printf("[Cancel] Thread is working...\n");

        sleep(1);
    }

    return NULL;
}

/* ============================================================
 * 8. MAIN FUNCTION
 * ============================================================ */

int main(void) {
    pthread_t thread;
    int result = 0;
    int error;

    /* --------------------------------------------------------
     * BASIC THREAD CREATION
     * -------------------------------------------------------- */

    printf("\n========== THREAD CREATION ==========\n");

    error = pthread_create(&thread, NULL, basic_thread, NULL);

    if (error != 0) {
        fprintf(stderr, "pthread_create: %d\n", error);
        return EXIT_FAILURE;
    }

    error = pthread_join(thread, NULL);

    if (error != 0) {
        fprintf(stderr, "pthread_join: %d\n", error);
        return EXIT_FAILURE;
    }

    /* --------------------------------------------------------
     * PASSING ARGUMENTS
     * -------------------------------------------------------- */

    printf("\n========== PASSING ARGUMENTS ==========\n");

    const char *name = "Abayomi";

    error = pthread_create(&thread, NULL, greet_thread, (void *)name);

    if (error != 0) {
        fprintf(stderr, "pthread_create: %d\n", error);
        return EXIT_FAILURE;
    }

    error = pthread_join(thread, NULL);

    if (error != 0) {
        fprintf(stderr, "pthread_join: %d\n", error);
        return EXIT_FAILURE;
    }

    /* --------------------------------------------------------
     * WAITING FOR A THREAD
     * -------------------------------------------------------- */

    printf("\n========== PTHREAD JOIN ==========\n");

    error = pthread_create(&thread, NULL, calculate_thread, &result);

    if (error != 0) {
        fprintf(stderr, "pthread_create: %d\n", error);
        return EXIT_FAILURE;
    }

    error = pthread_join(thread, NULL);

    if (error != 0) {
        fprintf(stderr, "pthread_join: %d\n", error);
        return EXIT_FAILURE;
    }

    printf("[Join] Result: %d\n", result);

    /* --------------------------------------------------------
     * EXPLICIT THREAD TERMINATION
     * -------------------------------------------------------- */

    printf("\n========== PTHREAD EXIT ==========\n");

    error = pthread_create(&thread, NULL, exit_thread, NULL);

    if (error != 0) {
        fprintf(stderr, "pthread_create: %d\n", error);
        return EXIT_FAILURE;
    }

    error = pthread_join(thread, NULL);

    if (error != 0) {
        fprintf(stderr, "pthread_join: %d\n", error);
        return EXIT_FAILURE;
    }

    /* --------------------------------------------------------
     * CURRENT THREAD ID
     * -------------------------------------------------------- */

    printf("\n========== PTHREAD SELF ==========\n");

    error = pthread_create(&thread, NULL, identify_thread, NULL);

    if (error != 0) {
        fprintf(stderr, "pthread_create: %d\n", error);
        return EXIT_FAILURE;
    }

    error = pthread_join(thread, NULL);

    if (error != 0) {
        fprintf(stderr, "pthread_join: %d\n", error);
        return EXIT_FAILURE;
    }

    /* --------------------------------------------------------
     * MUTEX AND THREAD SYNCHRONIZATION
     * -------------------------------------------------------- */

    printf("\n========== MUTEX / SHARED DATA ==========\n");

    pthread_t workers[THREAD_COUNT];

    for (int i = 0; i < THREAD_COUNT; i++) {
        error = pthread_create(&workers[i], NULL, increment_thread, NULL);

        if (error != 0) {
            fprintf(stderr, "pthread_create: %d\n", error);
            return EXIT_FAILURE;
        }
    }

    for (int i = 0; i < THREAD_COUNT; i++) {
        error = pthread_join(workers[i], NULL);

        if (error != 0) {
            fprintf(stderr, "pthread_join: %d\n", error);
            return EXIT_FAILURE;
        }
    }

    printf("[Mutex] Expected counter: %d\n", THREAD_COUNT * INCREMENTS);

    printf("[Mutex] Actual counter:   %d\n", counter);

    pthread_mutex_destroy(&counter_mutex);

    /* --------------------------------------------------------
     * THREAD CANCELLATION
     * -------------------------------------------------------- */

    printf("\n========== PTHREAD CANCEL ==========\n");

    error = pthread_create(&thread, NULL, long_running_thread, NULL);

    if (error != 0) {
        fprintf(stderr, "pthread_create: %d\n", error);
        return EXIT_FAILURE;
    }

    sleep(3);

    printf("[Cancel] Requesting thread cancellation...\n");

    error = pthread_cancel(thread);

    if (error != 0) {
        fprintf(stderr, "pthread_cancel: %d\n", error);
        return EXIT_FAILURE;
    }

    void *thread_result = NULL;

    error = pthread_join(thread, &thread_result);

    if (error != 0) {
        fprintf(stderr, "pthread_join: %d\n", error);
        return EXIT_FAILURE;
    }

    if (thread_result == PTHREAD_CANCELED) {
        printf("[Cancel] Thread was cancelled successfully.\n");
    }

    printf("[Main] Main thread finished.\n");

    return EXIT_SUCCESS;
}
