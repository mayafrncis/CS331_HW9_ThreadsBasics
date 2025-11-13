#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>

int array[] = {1,24,76,3,5,2,8,9,5,35,73,12,65,38,12};
int arr_size = 15;

long partial_sums[2];

void* sum(void* arg) {
	int thread = *((int*)arg);
	long sum = 0;
	int start = thread * (arr_size / 2);
	int end;
	if (thread == 1) end = start + arr_size/2;
	else end = start + arr_size/2 - 1;
	if (arr_size % 2 == 1) end++;
	//printf("arr_size %d:\n", arr_size);
	//printf("end %d\n", end);
	for (int i = start; i < end; i++) {
		//printf("thread %d: %d\n", thread, array[i]);
		sum += array[i];
	}

	partial_sums[thread] = sum;
	return NULL;
}


int main() {
	int thread_id[2];

	pthread_t threads[2];


	for (int i = 0; i < 2; i++) {
		thread_id[i] = i;
		pthread_create(&threads[i], NULL, sum, (void*)&thread_id[i]);
	}


	for (int i = 0; i < 2; i++) {
		pthread_join(threads[i], NULL);
		printf("Partial sum of thread %d: %ld\n", i, partial_sums[i]);
	}


	return 0;
}
