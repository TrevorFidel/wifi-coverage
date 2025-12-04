// Mymar Min Lin
// Trevor Fidel Nyongesa
// Ryan Reilly Oduory

#include <stdio.h>

// function to compare and print to the output file
void file_printer(FILE *wfp, float *dsq, float *range, float a, float b)
{
    if (*dsq > *range)
    {
        printf("point (%.2f, %.2f) is out of range \n", a, b);
        fprintf(wfp, "point (%.2f, %.2f) is out of range \n", a, b);
    }
    else if (*dsq <= *range)
    {
        printf("point (%.2f, %.2f) is within the range \n", a, b);
        fprintf(wfp, "point (%.2f, %.2f) is within the range \n", a, b);
    }
}

int main()
{
    // opening the input and output files
    FILE *fp;
    FILE *wfp;
    fp = fopen("input.txt", "r");
    wfp = fopen("output.txt", "w");
    if (fp == NULL)
    {
        printf("Could not open inputfile");
        return 1;
    }
    if (wfp == NULL)
    {
        printf("Could not open outputfile");
        return 1;
    }
    /*
    Declaring float variables for the points (x,y) and Z
    (x,y) - position of the hotspot on a cartesian grid
    z - the range of the hotspot
    */
    float x, y, z;

    // reading through the input file
    while (fscanf(fp, "%f %f %f", &x, &y, &z) == 3)
    {
        printf("Hotspot X: %.2f, Y: %.2f, hotspot_radius:%.2f \n", x, y, z);

        // writing to the output file the hotspot position and range
        fprintf(wfp, "Hotspot X: %.2f, Y: %.2f, hotspot_radius:%.2f \n", x, y, z);

        /*
        Creating the testing points for ranges.
        Using the pythogras Theory to calculate whether the points are within range
        */
        float a, b;
        // dx - distance between the hotspot and the x co-ordinate and the point being tested x co-ordinate
        // dy - distance between the hotspot and the y co-ordinate and the point being tested y co-ordinate
        // dsq is the sum of the squares of dx and dy
        float dx, dy, dsq;

        // range is the square of the z
        float range = z * z;
        a = 0;
        while (a <= 100)
        {
            dx = a - x;
            b = 0;
            while (b <= 100)
            {
                dy = b - y;
                dsq = (dy * dy) + (dx * dx);

                file_printer(wfp, &dsq, &range, a, b);

                b++;
            }
            a++;
        }
    }

    // close all files
    fclose(wfp);
    fclose(fp);

    return 0;
}