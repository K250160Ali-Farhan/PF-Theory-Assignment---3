#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct StudentRec {
    int studentId;
    char fullName[100];
    char batch[20];
    char memberType[8];
    char regDate[12];
    char birthDate[12];
    char interestType[8];
};

struct StudentRec *dbArr = NULL;
int recCount = 0;

int verifyUnique(int idVal) {
    for(int i=0;i<recCount;i++)
        if(dbArr[i].studentId==idVal) return 0;
    return 1;
}

void addStudent(struct StudentRec s) {
    if(!verifyUnique(s.studentId)) {
        printf("Record exists.\n");
        return;
    }
    FILE *f = fopen("members.dat","ab");
    if(f==NULL) exit(1);
    fwrite(&s,sizeof(s),1,f);
    fclose(f);

    dbArr = realloc(dbArr,(recCount+1)*sizeof(s));
    if(dbArr==NULL) exit(1);
    dbArr[recCount++] = s;
}

void loadAll() {
    FILE *f = fopen("members.dat","rb");
    if(f==NULL) return;
    struct StudentRec tmp;
    while(fread(&tmp,sizeof(tmp),1,f)==1) {
        dbArr = realloc(dbArr,(recCount+1)*sizeof(tmp));
        if(dbArr==NULL) exit(1);
        dbArr[recCount++] = tmp;
    }
    fclose(f);
}

void printBatchWise(char batchName[]) {
    for(int i=0;i<recCount;i++)
        if(strcmp(dbArr[i].batch,batchName)==0)
            printf("%d %s %s %s\n",dbArr[i].studentId,dbArr[i].fullName,dbArr[i].batch,dbArr[i].memberType);
}

int main() {
    loadAll();
    int choice;
    struct StudentRec s;
    while(1) {
        printf("1.Register\n2.Batch Report\n3.Exit\n>> ");
        scanf("%d",&choice);
        if(choice==1) {
            printf("ID: "); scanf("%d",&s.studentId);
            printf("Name: "); scanf("%s",s.fullName);
            printf("Batch: "); scanf("%s",s.batch);
            printf("Type: "); scanf("%s",s.memberType);
            printf("RegDate: "); scanf("%s",s.regDate);
            printf("Birth: "); scanf("%s",s.birthDate);
            printf("Interest: "); scanf("%s",s.interestType);
            addStudent(s);
        }
        else if(choice==2) {
            char batchName[20];
            printf("Enter batch name: "); scanf("%s",batchName);
            printBatchWise(batchName);
        }
        else if(choice==3) break;
    }
    free(dbArr);
    return 0;
}
