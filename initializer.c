////Adrian Sherard OS section 4
#include "buffer.h"

int main() {
    int shm_id = shmget(SHM_KEY, sizeof(shared_buffer_t), IPC_CREAT | 0666);
    if (shm_id < 0) { perror("shmget"); return 1; }

    shared_buffer_t* buffer = (shared_buffer_t*)shmat(shm_id, NULL, 0);
    if (buffer == (void*)-1) { perror("shmat"); return 1; }

    buffer->head = 0;
    buffer->tail = 0;
    buffer->count = 0;
    shmdt(buffer);

    sem_t* mutex = sem_open(SEM_MUTEX, O_CREAT, 0644, 1);
    sem_t* empty = sem_open(SEM_EMPTY, O_CREAT, 0644, BUFFER_SIZE);
    sem_t* full = sem_open(SEM_FULL, O_CREAT, 0644, 0);
    if (mutex == SEM_FAILED || empty == SEM_FAILED || full == SEM_FAILED) {
        perror("sem_open"); return 1;
    }

    sem_close(mutex);
    sem_close(empty);
    sem_close(full);

    printf("Shared memory and semaphores initialized.\n");
    return 0;
}
