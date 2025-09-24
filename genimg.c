// #include <netpbm/pam.h>
#include <stdio.h>
#include <netpbm/pam.h>


int main(int argc, char *argv[]) {
    FILE *file;
    int cols, rows;
    pixval maxval;
    char *filename = "input.ppm";  // Replace with your PPM file

    file = pm_openr(filename);
    ppm_readppminit(file, &cols, &rows, &maxval, PGM_OVERALLMAXVAL);
    

    printf("Image dimensions: %d x %d\n", cols, rows);
    pm_close(file);

    return 0;
}
