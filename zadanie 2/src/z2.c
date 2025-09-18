#include <stdio.h>
#include <math.h>

#include "functions.h" // Swish funkcia a pomocne funkcie -- NEMENIT !!!
#include "data.h" // Makra, vahy a bias hodnoty -- NEMENIT !!!

double max(const double *arr, const int size) {
    double max = arr[0];

    for (int i = 0; i < size; i++) {
        if (max < arr[i])
            max = arr[i];
    }

    return max;
}

void soft_max(double *neurons_sum, const int size) {
    const double max_i = max(neurons_sum, size);
    double sum = 0;

    double temp[size];

    for (int i = 0; i < size; i++) {
        temp[i] = neurons_sum[i];
    }

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            sum += exp(temp[j] - max_i);
        }
        neurons_sum[i] = exp(temp[i]-max_i)/sum;
        sum = 0;
    }
}

int max_i(const double *arr, const int size) {
    int max_i = 0;
    double max = arr[0];

    for (int i = 0; i < size; i++) {
        if (max < arr[i]) {
            max = arr[i];
            max_i = i;
        }
    }

    return max_i;
}

double neuron_f(const double *img, const int neuron_n) {
    double summ = 0;

    for (int i = 0; i < IMAGE_SIZE; i++) {
        int weight = (IMAGE_SIZE * neuron_n) + i;
        summ += (img[i] * weights[weight]);
    }

    summ += bias[neuron_n];
    summ = swish(summ);
    return summ;
}

int main(void) {
    char mode;
    double img[IMAGE_SIZE];

    int expected[10];
    int result[10];

    int neuron, c_x, c_y, k, rignt;
    double summ = 0.0;
    double numb[10];
    double temp, accuracy;

    scanf("%c", &mode);

    switch (mode) {
        case ('1'):
            load_image(img,IMAGE_SIZE);
            print_image(img, IMAGE_WIDTH, IMAGE_HEIGHT);
            break;
        case ('2'):
            scanf("%d %d %d", &neuron, &c_x, &c_y);
            const int position = (IMAGE_SIZE * neuron) + (IMAGE_HEIGHT*c_x) + c_y;
            printf("%.2f", weights[position]);
            break;
        case ('3'):
            load_image(img, IMAGE_SIZE);

            for (int i = 0; i<10; i++) {
                for (int j = 0; j < IMAGE_SIZE; j++) {
                    summ = summ + img[j] * weights[(IMAGE_SIZE * i)+j];
                }
                summ += bias[i];
                printf("%8d%8.2f\n", i, summ);
                summ = 0.0;
            }
            break;
        case ('4'):
            for (int i = 0; i < NUMBER_OF_NEURONS; i++) {
                scanf("%lf", &temp);
                numb[i] = temp;
            }

            soft_max(numb, NUMBER_OF_NEURONS);

            for (int i = 0; i < NUMBER_OF_NEURONS; i++) {
                printf("%.2f ", numb[i]);
            }
            break;
        case ('5'):
            for (int i = 0; i < NUMBER_OF_NEURONS; i++) {
                scanf("%lf", &temp);
                numb[i] = temp;
            }

            printf("%d",max_i(numb, NUMBER_OF_NEURONS));
            break;
        case ('6'):
            load_image(img,IMAGE_SIZE);

            for (int i = 0; i < NUMBER_OF_NEURONS; i++) {
                numb[i] = neuron_f(img, i);
            }

            soft_max(numb, NUMBER_OF_NEURONS);

            printf("%d", max_i(numb, NUMBER_OF_NEURONS));

            break;
        case('7'):
            rignt = 0;
            scanf("%d", &k);


            for (int i = 0; i < k; i++) {
                scanf("%d", &expected[i]);
            }

            for (int i = 0; i < k; i++) {
                load_image(img, IMAGE_SIZE);

                for (int j = 0; j < NUMBER_OF_NEURONS; j++) {
                    numb[j] = neuron_f(img, j);
                }

                soft_max(numb, NUMBER_OF_NEURONS);

                result[i] = max_i(numb, NUMBER_OF_NEURONS);

                if (result[i] == expected[i]) {
                    rignt++;
                }
            }
            printf("%.2f ", (100.0/k) * rignt);

            for (int i = 0; i < k; i++) {
                printf("%d-%d-%d ", i, expected[i], result[i]);
            }
            break;
        default:
            break;
    }

    return 0;
}