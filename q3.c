#include <stdio.h>
#include <string.h>

struct Employee {
    int empId;
    char nameVal[60];
    char jobRole[60];
    float salaryNum;
};

void displayEmployees(struct Employee arrVal[], int totalEmp) {
    printf("ID\tName\t\tRole\t\tSalary\n");
    for(int i = 0; i < totalEmp; i++)
        printf("%d\t%s\t\t%s\t\t%.2f\n", arrVal[i].empId, arrVal[i].nameVal, arrVal[i].jobRole, arrVal[i].salaryNum);
}

void findHighestSalary(struct Employee arrVal[], int totalEmp) {
    int highIndex = 0;
    for(int i = 1; i < totalEmp; i++)
        if(arrVal[i].salaryNum > arrVal[highIndex].salaryNum)
            highIndex = i;
    printf("\nHighest Salary Record:\n");
    printf("ID: %d\nName: %s\nRole: %s\nSalary: %.2f\n", arrVal[highIndex].empId, arrVal[highIndex].nameVal, arrVal[highIndex].jobRole, arrVal[highIndex].salaryNum);
}

void searchEmployee(struct Employee arrVal[], int totalEmp, int idFind, char nameFind[]) {
    int gotRes = 0;
    for(int i = 0; i < totalEmp; i++) {
        if(idFind != -1 && arrVal[i].empId == idFind) {
            printf("Found ID Match: %s\n", arrVal[i].nameVal);
            gotRes = 1;
        }
        if(strcmp(nameFind,"")!=0 && strcmp(arrVal[i].nameVal, nameFind)==0) {
            printf("Found Name Match: ID = %d, Salary = %.2f\n", arrVal[i].empId, arrVal[i].salaryNum);
            gotRes = 1;
        }
    }
    if(!gotRes) printf("Employee Not Found\n");
}

int main() {
    int totalEmp;
    printf("Enter employee count: ");
    scanf("%d",&totalEmp);
    struct Employee arrVal[totalEmp];
    for(int i = 0; i < totalEmp; i++) {
        printf("Enter ID: "); scanf("%d",&arrVal[i].empId);
        printf("Enter Name: "); scanf("%s",arrVal[i].nameVal);
        printf("Enter Role: "); scanf("%s",arrVal[i].jobRole);
        printf("Enter Salary: "); scanf("%f",&arrVal[i].salaryNum);
    }
    displayEmployees(arrVal, totalEmp);
    findHighestSalary(arrVal, totalEmp);
    int idFind; char nameFind[60];
    printf("\nFind ID (-1 skip): "); scanf("%d",&idFind);
    printf("Find Name ('na' for skip): "); scanf("%s",nameFind);
    if(strcmp(nameFind,"na")==0) strcpy(nameFind,"");
    searchEmployee(arrVal, totalEmp, idFind, nameFind);
    return 0;
}
