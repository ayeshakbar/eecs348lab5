#include <stdio.h>

#define MONTHS 12

void printMonthlyReport(const char *months[], double sales[]) {
    int i;

    printf("Monthly Sales Report for 2024\n");
    printf("%-10s %s\n", "Month", "Sales");

    for (i = 0; i < MONTHS; i++) {
        printf("%-10s $%.2f\n", months[i], sales[i]);
    }
}

void printSalesSummary(const char *months[], double sales[]) {
    int i;
    int minIndex = 0, maxIndex = 0;
    double sum = 0.0, average;

    for (i = 0; i < MONTHS; i++) {
        if (sales[i] < sales[minIndex]) {
            minIndex = i;
        }
        if (sales[i] > sales[maxIndex]) {
            maxIndex = i;
        }
        sum += sales[i];
    }

    average = sum / MONTHS;

    printf("\nSales Summary Report:\n");
    printf("Minimum sales: $%.2f (%s)\n", sales[minIndex], months[minIndex]);
    printf("Maximum sales: $%.2f (%s)\n", sales[maxIndex], months[maxIndex]);
    printf("Average sales: $%.2f\n", average);
}

void printSixMonthMovingAverage(const char *months[], double sales[]) {
    int i, j;
    double sum, average;

    printf("\nSix-Month Moving Average Report:\n");

    for (i = 0; i <= MONTHS - 6; i++) {
        sum = 0.0;
        for (j = i; j < i + 6; j++) {
            sum += sales[j];
        }
        average = sum / 6.0;
        printf("%s - %s $%.2f\n", months[i], months[i + 5], average);
    }
}

void printSalesHighestToLowest(const char *months[], double sales[]) {
    int i, j;
    double tempSales[MONTHS];
    const char *tempMonths[MONTHS];
    double tempSale;
    const char *tempMonth;

    for (i = 0; i < MONTHS; i++) {
        tempSales[i] = sales[i];
        tempMonths[i] = months[i];
    }

    for (i = 0; i < MONTHS - 1; i++) {
        for (j = i + 1; j < MONTHS; j++) {
            if (tempSales[j] > tempSales[i]) {
                tempSale = tempSales[i];
                tempSales[i] = tempSales[j];
                tempSales[j] = tempSale;

                tempMonth = tempMonths[i];
                tempMonths[i] = tempMonths[j];
                tempMonths[j] = tempMonth;
            }
        }
    }

    printf("\nSales Report (Highest to Lowest):\n");
    printf("%-10s %s\n", "Month", "Sales");

    for (i = 0; i < MONTHS; i++) {
        printf("%-10s $%.2f\n", tempMonths[i], tempSales[i]);
    }
}

int main() {
    const char *months[MONTHS] = {
        "January", "February", "March", "April",
        "May", "June", "July", "August",
        "September", "October", "November", "December"
    };

    /* Sample values from the lab PDF */
    double sales[MONTHS] = {
        23458.01, 40112.00, 56011.85, 37820.88,
        37904.67, 60200.22, 72400.31, 56210.89,
        67230.84, 68233.12, 80950.34, 95225.22
    };

    printMonthlyReport(months, sales);
    printSalesSummary(months, sales);
    printSixMonthMovingAverage(months, sales);
    printSalesHighestToLowest(months, sales);

    return 0;
}