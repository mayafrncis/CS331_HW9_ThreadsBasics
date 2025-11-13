#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>


void* numbers(void* arg) {
	for (int i = 0; i < 5; i++)
		printf("Thread %ld: %d\n", pthread_self(),i + 1);
	return NULL;
}

int main() {
	pthread_t thread1, thread2, thread3;


	if (pthread_create(&thread1, NULL, numbers, NULL) != 0) {
		perror("Failed to create thread 1\n");
		return 1;
	}
	if (pthread_create(&thread2, NULL, numbers, NULL) != 0) {
		perror("Failed to create thread 2\n");
		return 1;
	}
	if (pthread_create(&thread3, NULL, numbers, NULL) != 0) {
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


	return 0;
}

