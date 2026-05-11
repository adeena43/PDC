#include<stdio.h>
#include<omp.h>
#include<stdlib.h>

int main(int argc, char * argv[])
{
	int n = atoi(argv[1]);
	int sum = 0;
	
	#pragma opm parallel for reduction(+:sum)
	for(int i = 1; i<n; i++)
	{
		sum += i;
	}
	printf("Sum = %d\n", sum);
	return 0;
}

