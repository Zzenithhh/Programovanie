#include <math.h>
#include <stdio.h>
#include <stdlib.h>

double f1(double x) {
    if (x >= 0) {
        return 1.0;
    } else {
        return 0.0;
    }
}

double f2(double x) {
    if (x<=0) {
        return 0.0;
    } else {
        return x;
    }
}

double f3(double x) {
    return (x + sqrt(x*x+2.0))/2.0;
}

double f4(double x) {
    return exp(-(x*x));
}

double f5(double x) {
    return (exp(x)-exp(-x))/(exp(x)+exp(-x));
}

double f6(double x) {
    return x/(1.0+exp(-0.5*x));
}

void auto_mode(double x_s, double x_e, double step, int precision, int width) {
    for (int i = 0; i<=6; ++i) {
        if (i == 0) {
            printf("%*c", width, 'x');
        } else {
            printf("%*d", width, i);
        }
    }


    for (double flag = x_s; flag<=x_e; flag+=step) {
        printf("\n%*.*f", width, precision, flag);
        printf("%*.*f", width, precision, f1(flag));
        printf("%*.*f", width, precision, f2(flag));
        printf("%*.*f", width, precision, f3(flag));
        printf("%*.*f", width, precision, f4(flag));
        printf("%*.*f", width, precision, f5(flag));
        printf("%*.*f", width, precision, f6(flag));
    }
}

void manual_mode_init(double x_s, double x_e, double step, int precision, int width) {
    printf("%*c", width, 'x');
    for (double flag = x_s; flag<=x_e; flag+=step) {
            printf("%*.*f", width, precision, flag);
    }
}

void manual_mode(double x_s, double x_e, double step, int precision, int width, char function){
    switch (function) {
        case 1:
            printf("\n%*d", width, 1);
            for (double flag2 = x_s; flag2<=x_e; flag2+=step) {
                printf("%*.*f", width, precision, f1(flag2));
            }
        break;
        case 2:
            printf("\n%*d", width, 2);
            for (double flag2 = x_s; flag2<=x_e; flag2+=step) {
                printf("%*.*f", width, precision, f2(flag2));

            }
        break;
        case 3:
            printf("\n%*d", width, 3);
            for (double flag2 = x_s; flag2<=x_e; flag2+=step) {
                printf("%*.*f", width, precision, f3(flag2));
            }
        break;
        case 4:
            printf("\n%*d", width, 4);
            for (double flag2 = x_s; flag2<=x_e; flag2+=step) {
                printf("%*.*f", width, precision, f4(flag2));
            }
        break;
        case 5:
            printf("\n%*d", width, 5);
            for (double flag2 = x_s; flag2<=x_e; flag2+=step) {
                printf("%*.*f", width, precision, f5(flag2));

            }
        break;
        case 6:
            printf("\n%*d", width, 6);
            for (double flag2 = x_s; flag2<=x_e; flag2+=step) {
                printf("%*.*f", width, precision, f6(flag2));
            }
        break;
        default: printf("");
        break;
    }
}

int main(void) {
    int c = 0;
    double* inputParameters = malloc(5 * sizeof(double));

    if(inputParameters == NULL) {
        free(inputParameters);
        return 0;
    }

    while (1) {
        if (c < 5){
            if (scanf("%lf", &inputParameters[c]) != 1){
                printf("E1");
                free(inputParameters);
                return 0;
            }
        } else if (c == 5) {
            if (scanf("%lf", &inputParameters[c]) != 1) {
                if (inputParameters[0]>= inputParameters[1]) {
                    printf("E2");
                    free(inputParameters);
                    return 0;
                }
                auto_mode(inputParameters[0],inputParameters[1],inputParameters[2],inputParameters[3],inputParameters[4]);
                free(inputParameters);
                return 0;
            }
        } else if (c > 5){
            double* inputParameters = realloc(inputParameters, (c+1) * sizeof(double));

            if(inputParameters == NULL) {
                free(inputParameters);
                return 0;
            }

            if (scanf("%lf", &inputParameters[c]) != 1){
                if (inputParameters[0]>= inputParameters[1]) {
                    printf("E2");
                    free(inputParameters);
                    return 0;
                }
                break;
            }
        }
        ++c;
    }

    int a = c - 5;
    int b = 0;

    for (int j = 5; j < c; j++) {
        if ((inputParameters[j]<1) || (inputParameters[j]>6)) {
            b++;
        }
    }

    if (a == b) {
        return 0;
    }

    manual_mode_init(inputParameters[0],inputParameters[1],inputParameters[2],inputParameters[3],inputParameters[4]);

    for (int i = 5; i < c; i++) {
        manual_mode(inputParameters[0],inputParameters[1],inputParameters[2],inputParameters[3],inputParameters[4], inputParameters[i]);
    }


    free(inputParameters);
    return 0;
}