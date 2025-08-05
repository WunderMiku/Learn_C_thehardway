#include <cstdlib>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>

/** Our old friend die from ex17. */
void die(const char *message)
{
    if(errno) {
        perror(message);
    } else {
        printf("ERROR: %s\n", message);
    }

    exit(1);
}

// a typedef creates a fake type, in this
// case for a function pointer
typedef int (*compare_cb)(int a, int b);
typedef int *(*sort_fun)(int *number, int l, int r, compare_cb cmp);

/**
 * A classic bubble sort function that uses the
 * compare_cb to do the sorting.
 */
int *bubble_sort(int *numbers, int l, int r, compare_cb cmp)
{
	int count = r - l + 1;
    int temp = 0;
    int i = 0;
    int j = 0;
    int *target = (int *)malloc(count * sizeof(int));

    if(!target) die("Memory error.");

    memcpy(target, numbers, count * sizeof(int));

    for(i = 0; i < count; i++) {
        for(j = 0; j < count - 1; j++) {
            if(cmp(target[j], target[j+1]) > 0) {
                temp = target[j+1];
                target[j+1] = target[j];
                target[j] = temp;
            }
        }
    }

    return target;
}

int *merge_sort(int *numbers, int l, int r, compare_cb cmp)
{	
	int mid = (l + r) >> 1;

	int *target = (int*) malloc((r - l + 1) * sizeof(int));
	if(!target) die("Memory error.");

	if(l == r)
	{
		target[0] = numbers[l];
		return target;
	}

	int *left = merge_sort(numbers, l, mid, cmp);
	int *right = merge_sort(numbers, mid + 1, r, cmp);
	
	int i = 0, j = 0, k = 0;
	int count_l = mid - l + 1, count_r = r - mid;
	while(i < count_l && j < count_r)
	{
		if(cmp(left[i], right[j]) > 0)
		target[k++] = right[j++];
		else
		target[k++] = left[i++];
	}

	while(i < count_l) target[k++] = left[i++];
	while(j < count_r) target[k++] = right[j++];

	free(left);
	free(right);

	return target;
}

int sorted_order(int a, int b)
{
    return a - b;
}

int reverse_order(int a, int b)
{
    return b - a;
}

int strange_order(int a, int b)
{
    if(a == 0 || b == 0) {
        return 0;
    } else {
        return a % b;
    }
}

/**
 * Used to test that we are sorting things correctly
 * by doing the sort and printing it out.
 */
void test_sorting(int *numbers, int count, compare_cb cmp, sort_fun sort_f)
{
    int i = 0;
	int *sorted = sort_f(numbers, 0, count - 1, cmp);
    if(!sorted) die("Failed to sort as requested.");

    for(i = 0; i < count; i++) {
        printf("%d ", sorted[i]);
    }
    printf("\n");

    free(sorted);

	unsigned char *data = (unsigned char *)cmp;

	for(i = 0; i < 25; i++) {
		printf("%02x:", data[i]);
	}

	printf("\n");

}


int main(int argc, char *argv[])
{
    if(argc < 2) die("USAGE: ex18 4 3 1 5 6");

    int count = argc - 1;
    int i = 0;
    char **inputs = argv + 1;

    int *numbers = (int *)malloc(count * sizeof(int));
    if(!numbers) die("Memory error.");

    for(i = 0; i < count; i++) {
        numbers[i] = atoi(inputs[i]);
    }

    test_sorting(numbers, count, sorted_order, merge_sort);
    test_sorting(numbers, count, reverse_order, bubble_sort);
    test_sorting(numbers, count, strange_order, merge_sort);


    free(numbers);

    return 0;
}
