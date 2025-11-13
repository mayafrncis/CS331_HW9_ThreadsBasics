#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>


int arr[] = {1,2,3,4,5};
int arr_size = 5;

void* square(void* arg) {
	int num = *((int*)arg);
	printf("The square of %d is %d\n", num, num*num);
	return NULL;
}


int main() {
	pthread_t threads[arr_size];

	for (int i = 0; i < arr_size; i++) {
		if (pthread_create(&threads[i], NULL, square,(void*)&arr[i]) != 0) {
			perror("Failed to create thread\n");
			return 1;
		}
	}

	for (int i = 0; i < arr_size; i++) {
		if (pthread_join(threads[i], NULL) != 0) {
			perror("Failed to join thread\n");
			return 1;
		}
	}

	return 0;
}

