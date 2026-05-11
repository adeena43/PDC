#include <stdio.h>

int main() {
    FILE *fp = fopen("data.txt", "w");

    fprintf(fp, "Hello\n");
    fprintf(fp, "OpenMP & MPI\n");

    fclose(fp);
    return 0;
}
