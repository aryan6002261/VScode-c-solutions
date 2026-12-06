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

// MAXIMUM AND MINIMUM
void findMinMax(int nums[], int n, int *max, int *min) {
	*max = *min = nums[0];

	for (int *ptr=nums+1; ptr<nums+n; ptr++) {
		if (*ptr > *max) {
			*max = *ptr;
		}

		if (*ptr < *min) {
			*min = *ptr;
		}
	}
}

int main() {
	int nums[MAX], n, max, min;

	printf("How many elements do you want in the array?\n");
	scanf("%d", &n);

	if (n<1 || n>MAX) return 0;

	printf("\nEnter %d elements:\n", n);
	read(nums, n);

	// TRAVERSAL
	printf("\nOriginal array:\n");
	display(nums, n);

	// MAXIMUM AND MINIMUM
	findMinMax(nums, n, &max, &min);

	printf("\n\nMaximum element = %d", max);
	printf("\nMinimum element = %d", min);

	return 0;
}