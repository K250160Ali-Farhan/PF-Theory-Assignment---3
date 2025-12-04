#include <stdio.h>
#include <string.h>

struct ShelfBook {
    int bookId;
    int popularity;
    int ageTrack;
};

int findLeastOld(struct ShelfBook arrS[], int cap) {
    int m = 0;
    for(int i=1;i<cap;i++)
        if(arrS[i].ageTrack < arrS[m].ageTrack) m = i;
    return m;
}

int checkExists(struct ShelfBook arrS[], int cur, int idVal) {
    for(int i=0;i<cur;i++)
        if(arrS[i].bookId == idVal) return i;
    return -1;
}

int main() {
    int cap,q;
    scanf("%d %d",&cap,&q);
    struct ShelfBook arrS[cap];
    int cur = 0;
    char opName[25];

    for(int i=0;i<q;i++) {
        scanf("%s",opName);
        if(strcmp(opName,"ADD")==0) {
            int idVal,pop;
            scanf("%d %d",&idVal,&pop);
            int r = checkExists(arrS, cur, idVal);
            if(r != -1) {
                arrS[r].popularity = pop;
                arrS[r].ageTrack = i+5;
            } else {
                if(cur < cap) {
                    arrS[cur].bookId = idVal;
                    arrS[cur].popularity = pop;
                    arrS[cur].ageTrack = i+5;
                    cur++;
                } else {
                    int oldI = findLeastOld(arrS, cap);
                    arrS[oldI].bookId = idVal;
                    arrS[oldI].popularity = pop;
                    arrS[oldI].ageTrack = i+5;
                }
            }
        }
        else if(strcmp(opName,"ACCESS")==0) {
            int idVal;
            scanf("%d",&idVal);
            int r = checkExists(arrS, cur, idVal);
            if(r != -1) {
                printf("%d\n", arrS[r].popularity);
                arrS[r].ageTrack = i+7;
            } else printf("-1\n");
        }
    }
    return 0;
}
