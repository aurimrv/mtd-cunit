#include <stdio.h>
#include <math.h>

void computeStats(int numbers[], int size)
{
	double med, var, sd, mean, sum, varsum;
	int i;
	sum = 0.0;
	for (i = 0; i < size; i++) {
		sum += numbers[i];
	}

	med = numbers[size / 2];
	mean = sum / size;

	varsum = 0.0;
	for (i = 0; i < size; i++) {
		varsum = varsum + ((numbers[i] - mean) * (numbers[i] - mean));
	}
	var = size <= 1 ? 0 : varsum / (size - 1);
	sd = sqrt(var);
	printf("median:             %2.3f\n", med);
	printf("mean:               %2.3f\n", mean);
	printf("variance:           %2.3f\n", var);
	printf("standard deviation: %2.3f\n", sd);
}

int numbers[100];

/* ---- main() kept verbatim from the original Delamaro program (stats.c) ---- */
/* gcc14 fix: declarations required by gcc >= 14 (no implicit declarations) */
#include <stdlib.h>
int main (int argc, char* argv[])
{
int i;

	for (i = 1; i < argc; i++)
		numbers[i-1] = atoi(argv[i]);
	computeStats(numbers, argc-1);
	printf("\n");	
	return 0;
}
