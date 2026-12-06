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

// REVERSAL
void reverse(int nums[], int n) {
	for (int *left=nums, *right=nums+n-1; left<right; left++, right--) {
		int temp = *left;
		*left = *right;
		*right = temp;
	}
}

int main() {
	int nums[MAX], n;

	printf("How many elements do you want in the array?\n");
	scanf("%d", &n);

	if (n<1 || n>MAX) return 0;

	printf("\nEnter %d elements:\n", n);
	read(nums, n);

	// TRAVERSAL
	printf("\nOriginal array:\n");
	display(nums, n);

	// REVERSAL
	reverse(nums, n);

	printf("\n\nArray after reversal:\n");
	display(nums, n);

	return 0;
}