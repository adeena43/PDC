#include<stdio.h>
#include<stdlib.h>

int main(int argc, char *argv[])
{
    if(argc != 5)
    {
        printf("Usage: %s <row> <col> <input_file> <output_file>\n", argv[0]);
        return 1;
    }
    int rows = atoi(argv[1]);
    int cols = atoi(argv[2]);
    char * input_file = argv[3];
    char * output_file = argv[4];

    int **grid = (int**) malloc(rows*sizeof(int*));

    for(int i = 0; i<rows; i++)
    {
        grid[i] = (int*) malloc(cols*sizeof(int));
    }
    FILE *infile = fopen(input_file, "r");
    FILE *outfile = fopen(output_file, "w");

    for(int i = 0; i<rows; i++)
    {
        for(int j = 0; j<cols; j++)
        {
            fscanf(infile, "%d", &grid[i][j]);

            if(j < cols - 1)
            {
                fgetc(infile); //reads the characterand ignores it: for the commas in every row
            }

        }
    }
    fclose(infile);
    //do all the processing here

    //store back the modified grid to the same csv file
    for(int i = 0; i<rows; i++)
    {
        for(int j = 0; j<cols; j++)
        {
            fprintf(outfile, "%d", grid[i][j]);

            if(j<cols-1)
            {
                fprintf(outfile, ",");
            }
        }
        fprintf(outfile, "\n");
    }
    fclose(outfile);
    return 0;
}