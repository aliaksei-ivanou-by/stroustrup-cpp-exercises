#include <time.h>
#include <stdio.h>
#include <stdlib.h>

struct Statistics
{
	int min;
	int max;
	double mean;
	double median;
};

static int cmp(const void* a, const void* b)
{
    const int i = *(const int*)a;
    const int j = *(const int*)b;
    return (i > j) - (i < j);
}

double median(int arr[], const int size)
{
	qsort(arr, size, sizeof(int), cmp);
	if (size % 2 == 1)
	{
		return arr[size / 2];
	}
	else
	{
		return ((double)arr[size / 2 - 1] + arr[size / 2]) / 2;
	}
}

struct Statistics* get_statistics(int arr[], const int size)
{
	struct Statistics* statistics = (struct Statistics*)malloc(sizeof(struct Statistics));
	if (!statistics) return NULL;
	statistics->min = arr[0];
	statistics->max = arr[0];
	double sum = 0;
	for (int i = 0; i < size; ++i)
	{
		if (arr[i] < statistics->min)
		{
			statistics->min = arr[i];
		}
		if (arr[i] > statistics->max)
		{
			statistics->max = arr[i];
		}
		sum += arr[i];
	}
	statistics->mean = sum / size;
	statistics->median = median(arr, size);
	return statistics;
}

int main()
{
	srand(time(NULL));
	const int n = 5;
	int arr[5];
	for (int i = 0; i < n; ++i)
	{
		arr[i] = rand();
	}
	for (int i = 0; i < n; ++i)
	{
		printf("%d ", arr[i]);
	}
	printf("\n");

	struct Statistics* statistics = get_statistics(arr, n);
	if (!statistics) return 1;

	printf("min: %d\nmax: %d\nmean: %lf\nmedian: %lf\n",
		statistics->min,
		statistics->max,
		statistics->mean,
		statistics->median);
	free(statistics);
}
