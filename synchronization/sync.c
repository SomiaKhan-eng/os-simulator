#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define THREADS 4

// Shared resource
int shared_counter = 0;
pthread_mutex_t mutex;
sem_t semaphore;

// ==========================================
// DEMO 1 — Race Condition (NO mutex)
// ==========================================
void *race_condition(void *arg) {
    int thread_id = *(int *)arg;
    int local = shared_counter;
    printf("Thread %d read counter: %d\n", thread_id, local);
    usleep(100); // simulate delay — causes race
    local++;
    shared_counter = local;
    printf("Thread %d wrote counter: %d\n", thread_id, shared_counter);
    return NULL;
}

// ==========================================
// DEMO 2 — Safe with Mutex
// ==========================================
void *mutex_safe(void *arg) {
    int thread_id = *(int *)arg;
    pthread_mutex_lock(&mutex);
    printf("Thread %d LOCKED mutex — counter: %d\n", thread_id, shared_counter);
    int local = shared_counter;
    usleep(100);
    local++;
    shared_counter = local;
    printf("Thread %d UNLOCKED mutex — counter now: %d\n", thread_id, shared_counter);
    pthread_mutex_unlock(&mutex);
    return NULL;
}

// ==========================================
// DEMO 3 — Semaphore (max 2 threads at once)
// ==========================================
void *semaphore_demo(void *arg) {
    int thread_id = *(int *)arg;
    printf("Thread %d waiting for semaphore...\n", thread_id);
    sem_wait(&semaphore);
    printf("Thread %d ENTERED critical section\n", thread_id);
    usleep(500000); // hold for 0.5 sec
    printf("Thread %d LEAVING critical section\n", thread_id);
    sem_post(&semaphore);
    return NULL;
}

// ==========================================
// DEMO 4 — Deadlock with mutex
// ==========================================
pthread_mutex_t lock_A, lock_B;

void *thread_one(void *arg) {
    printf("\nThread 1: Locking A...\n");
    pthread_mutex_lock(&lock_A);
    printf("Thread 1: Got A, waiting for B...\n");
    usleep(100000);
    pthread_mutex_lock(&lock_B);
    printf("Thread 1: Got both locks!\n");
    pthread_mutex_unlock(&lock_B);
    pthread_mutex_unlock(&lock_A);
    return NULL;
}

void *thread_two(void *arg) {
    printf("Thread 2: Locking B...\n");
    pthread_mutex_lock(&lock_B);
    printf("Thread 2: Got B, waiting for A...\n");
    usleep(100000);
    pthread_mutex_lock(&lock_A);
    printf("Thread 2: Got both locks!\n");
    pthread_mutex_unlock(&lock_A);
    pthread_mutex_unlock(&lock_B);
    return NULL;
}

int main() {
    pthread_t threads[THREADS];
    int ids[THREADS];
    for (int i = 0; i < THREADS; i++) ids[i] = i + 1;

    // DEMO 1 — Race Condition
    printf("==========================================\n");
    printf("DEMO 1: Race Condition (NO synchronization)\n");
    printf("==========================================\n");
    shared_counter = 0;
    for (int i = 0; i < THREADS; i++)
        pthread_create(&threads[i], NULL, race_condition, &ids[i]);
    for (int i = 0; i < THREADS; i++)
        pthread_join(threads[i], NULL);
    printf("Final counter (expected %d, got %d) — DATA CORRUPTED!\n\n", THREADS, shared_counter);

    // DEMO 2 — Mutex
    printf("==========================================\n");
    printf("DEMO 2: Safe Counter with Mutex\n");
    printf("==========================================\n");
    shared_counter = 0;
    pthread_mutex_init(&mutex, NULL);
    for (int i = 0; i < THREADS; i++)
        pthread_create(&threads[i], NULL, mutex_safe, &ids[i]);
    for (int i = 0; i < THREADS; i++)
        pthread_join(threads[i], NULL);
    printf("Final counter (expected %d, got %d) — CORRECT!\n\n", THREADS, shared_counter);
    pthread_mutex_destroy(&mutex);

    // DEMO 3 — Semaphore
    printf("==========================================\n");
    printf("DEMO 3: Semaphore (max 2 threads at once)\n");
    printf("==========================================\n");
    sem_init(&semaphore, 0, 2); // allow max 2 threads
    for (int i = 0; i < THREADS; i++)
        pthread_create(&threads[i], NULL, semaphore_demo, &ids[i]);
    for (int i = 0; i < THREADS; i++)
        pthread_join(threads[i], NULL);
    printf("Semaphore demo complete!\n\n");
    sem_destroy(&semaphore);

    // DEMO 4 — Mutex Deadlock
    printf("==========================================\n");
    printf("DEMO 4: Deadlock between two threads\n");
    printf("(will freeze — press Ctrl+C after 3 sec)\n");
    printf("==========================================\n");
    pthread_mutex_init(&lock_A, NULL);
    pthread_mutex_init(&lock_B, NULL);
    pthread_t t1, t2;
    pthread_create(&t1, NULL, thread_one, NULL);
    pthread_create(&t2, NULL, thread_two, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    return 0;
}
