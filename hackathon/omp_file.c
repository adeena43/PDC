#include<omp.h>
#include<stdio.h>

int main()
{
	FILE *fp = fopen("numbers.txt", "r");
	int arr[100], n = 0;
	
	while(fscanf(fp, "%d", &arr[n])==1){
		n++;}
	fclose(fp);
	int sum = 0;
	
	#pragma omp parallel for reduction(+:sum)
	for(int i = 0; i<n; i++)
	{
		sum+=arr[i];
	}
	
	printf("Sum: %d", sum);
	fp = fopen("numbers.txt", "a");
	fprintf(fp, "\nSum: %d\n", sum);
	fclose(fp);

	return 0;
}



