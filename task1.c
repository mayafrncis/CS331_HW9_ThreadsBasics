#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

void* message(void* arg) {
	printf("Thread %ld is running\n", pthread_self());
	return NULL;
}

int main() {
	pthread_t thread1, thread2, thread3;
	if (pthread_create(&thread1, NULL, message, NULL) != 0) {
		perror("Failed to create thread 1\n");
		return 1;
	}

	if (pthread_create(&thread2, NULL, message, NULL) != 0) {
		perror("Failed to create thread 2\n");
		return 1;
	}

	if (pthread_create(&thread3, NULL, message, NULL) != 0) {
		perror("Failed to create thread 3\n");
		return 1;
	}

	if (pthread_join(thread1, NULL) != 0) {
		perror("Failed to join thread 1\n");
		return 1;
	}

	if (pthread_join(thread2, NULL) != 0) {
		perror("Failed to join thread 2\n");
		return 1;
	}

	if (pthread_join(thread3, NULL) != 0) {
		perror("Failed to join thread 3\n");
		return 1;
	}

	printf("Threads successfully joined. Exiting.\n");

	return 0;
}


