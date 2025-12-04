#include <stdio.h>

float totalRepaySum = 0;

void calculateRepayment(float loanVal, float rateVal, int yearLeft) {
    float payEach = 33000;
    if(yearLeft == 0 || loanVal <= 0) {
        printf("Total Repayment: %.2f\n", totalRepaySum);
        return;
    }
    loanVal = loanVal + (loanVal * (rateVal/100));
    loanVal = loanVal - payEach;
    if(loanVal < 0) loanVal = 0;
    totalRepaySum = totalRepaySum + payEach;
    printf("Year %d: Remaining loan = %.2f\n", 4 - yearLeft, loanVal);
    calculateRepayment(loanVal, rateVal, yearLeft-1);
}

int main() {
    float loanVal = 100000;
    float rateVal = 5;
    int yearLeft = 3;
    printf("Bank Loan Recursion Schedule\n");
    calculateRepayment(loanVal, rateVal, yearLeft);
    return 0;
}
