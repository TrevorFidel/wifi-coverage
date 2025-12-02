#include <stdio.h>


int main() {
    FILE *fp;
    FILE *wfp;
    fp = fopen("input.txt", "r");
    wfp = fopen("output.txt", "w");
    if(fp == NULL) {
        printf("Could not open inputfile");
        return 1;
    }
    if(wfp == NULL) {
        printf("Could not open outputfile");
        return 1;
    }

    float x,y;
    float z;

    while (fscanf(fp, "%f %f %f",&x, &y,&z)==3) {
        printf("Hotspot X: %.2f, Y: %.2f, hotspot_radius:%.2f \n", x, y, z);
        fprintf(wfp, "Hotspot X: %.2f, Y: %.2f, hotspot_radius:%.2f \n", x, y, z);
        float a,b;
        float dx,dy,dsq;
        float range = z*z;
        a = 0;
        while(a<=100){
            dx = a-x;
            b = 0;
            while(b<=100) {
                dy = b-y;
                dsq = (dy*dy)+(dx*dx);
                
                if(dsq > range) {
                    printf("point (%.2f, %.2f) is out of range \n", a,b);
                    fprintf(wfp,"point (%.2f, %.2f) is out of range \n", a,b);
                }
                else if(dsq == range){
                    printf("point (%.2f, %.2f) is on the edge of range \n", a,b);
                    fprintf(wfp,"point (%.2f, %.2f) is on the edge of range \n", a,b);
                } else if (dsq < range) {
                    printf("point (%.2f, %.2f) is within range \n", a,b);
                    fprintf(wfp,"point (%.2f, %.2f) is within range \n", a,b);
                }

                b++;
            }
            a++;
        }
    }
    fclose(wfp);
    fclose(fp);


    return 0;
}