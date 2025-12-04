#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void insertLine(char **arrL, int *n, int idx, char data[]) {
    arrL = realloc(arrL, (*n+1)*sizeof(char*));
    if(arrL==NULL) exit(1);
    for(int i=*n; i>idx; i--) arrL[i] = arrL[i-1];
    arrL[idx] = malloc(strlen(data)+1);
    if(arrL[idx]==NULL) exit(1);
    strcpy(arrL[idx], data);
    (*n)++;
}

void deleteLine(char **arrL, int *n, int idx) {
    if(idx>=*n) return;
    free(arrL[idx]);
    for(int i=idx;i<*n-1;i++) arrL[i]=arrL[i+1];
    (*n)--;
}

void printAllLines(char **arrL, int n) {
    for(int i=0;i<n;i++) printf("%s\n",arrL[i]);
}

int main() {
    int n = 0;
    char **arrL = malloc(2*sizeof(char*));
    if(arrL==NULL) exit(1);
    char data[200];
    int idx;
    while(1) {
        printf("1. Add Line\n2. Insert At\n3. Delete\n4. Print\n5. Exit\n>> ");
        int ch; scanf("%d",&ch);
        if(ch==1) {
            printf("Enter text: "); scanf(" %[^\n]",data);
            insertLine(arrL,&n,n,data);
        }
        else if(ch==2) {
            printf("Index: "); scanf("%d",&idx);
            printf("Text: "); scanf(" %[^\n]",data);
            insertLine(arrL,&n,idx,data);
        }
        else if(ch==3) {
            printf("Index: "); scanf("%d",&idx);
            deleteLine(arrL,&n,idx);
        }
        else if(ch==4) {
            printAllLines(arrL,n);
        }
        else if(ch==5) break;
    }
    for(int i=0;i<n;i++) free(arrL[i]);
    free(arrL);
    return 0;
}
