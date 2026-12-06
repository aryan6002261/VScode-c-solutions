#include<stdio.h>
#define MAX 100

void read(int nums[MAX], int n) {
	for (int i=0; i<n; i++) {
		scanf("%d", &nums[i]);
	}
}

void display(int nums[MAX], int n) {
	for (int i=0; i<n; i++) {
		printf("%d ", nums[i]);
	}
}

// maintains Max Heap property
void heapify(int nums[], int n, int i) {
	int largest = i;
	int left = 2*i + 1;
	int right = 2*i + 2;

	if (left<n && nums[left]>nums[largest]) {
		largest = left;
	}

	if (right<n && nums[right]>nums[largest]) {
		largest = right;
	}

	if (largest != i) {
		int temp = nums[i];
		nums[i] = nums[largest];
		nums[largest] = temp;

		heapify(nums, n, largest);
	}
}

// Heap Sort
void heapSort(int nums[], int n) {

	// BUILD MAX HEAP
	for (int i=n/2-1; i>=0; i--) {
		heapify(nums, n, i);
	}

	// EXTRACT ELEMENTS FROM HEAP
	for (int i=n-1; i>0; i--) {
		int temp = nums[0];
		nums[0] = nums[i];
		nums[i] = temp;

		heapify(nums, i, 0);
	}
}

int main() {
	int nums[MAX], n;

	printf("How many elements do you want?\n");
	scanf("%d", &n);

	if (n<1 || n>MAX) return 0;

	printf("\nEnter %d elements:\n", n);
	read(nums, n);

	printf("\nOriginal Array:\n");
	display(nums, n);

	heapSort(nums, n);

	printf("\n\nSorted Array:\n");
	display(nums, n);

	return 0;
}