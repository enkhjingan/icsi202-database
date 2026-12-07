#include "myinclude.h"

void read(int A[], int n)
{
        int i;
        for (i = 0; i < n; i++)
                scanf("%d", &A[i]);
}

void print(int A[], int n)
{
        int i;
        for (i = 0; i < n; i++)
                printf("%d ", A[i]);
        printf("\n");
}

int max(int A[], int n) /*hamgiin ih toog butsaah*/
{
        int max=A[0];
        for(int i=1; i<n; i++){
                if(max<A[i]){
                        max=A[i];
                }
        }
        return max;
}

int min(int A[], int n) /*hamgiin baga toog butsaah*/
{
        int min=A[0];
        for(int i=1; i<n; i++){
                if(min>A[i]){
                        min=A[i];
                }
        }
        return min;        
}

void copy(int A[], int n, int B[]) /*A husnegtiig B husnegted huulah*/
{
        for(int i=0; i<n; i++){
                B[i]=A[i];
        }      
}

int find(int A[], int n, int x) /*A husnegtees hamgiin ehend oldson x utgiin indexiig butsaah*/
{
        for(int i=0; i<n; i++){
                if(x==A[i]){
                        return i;
                }
        }     
        return -1;
}

int make_set(int A[], int n, int B[]) /*A husnegteer B olonlogiig baiguulah, baiguulsan olonlogiin hemjeeg butsaah*/
{
        int size=0 /*B husnegtiin olonlogiin hemjee*/, has_same_num;
        for(int i=0; i<n; i++){
                has_same_num=0; 
                for(int l=0; l<size; l++){
                        if(A[i]==B[l]){
                                has_same_num=1;
                                break;
                        }
                }
                if(has_same_num==0){
                        B[size]=A[i]; /*B husnegteed shineer too nemeh*/
                        size++;
                }
        }     
        return size; /*B olonlogiin hemjeeg butsaana*/
}

int union_set(int A[], int n, int B[], int m) /*A olonlogt B olonlog nemeed A olonlogiin hemjeeg butsaah*/
{
        int size=n, l;
        for(int i=0; i<m; i++){
                int has_same_num=0;
                for(l=0; l<n+i; l++){ /*A olonlogiin i elementiig B olonlogiin buh elementtei jishih*/
                        if(B[i]==A[l]){
                                has_same_num=1; 
                                break; /*ijil utgatai element oldson tul A olonlogiin daraagiin elemented shiljih*/
                        }
                }
                if(has_same_num==0){
                        A[size]=B[i]; /*A d baihgui Biin elementiig A husnegted nemeh*/
                        size++; 
                }
                l=0;
        }       
        return size; /*A olonlogiin etssiin hemjeeg butsaah*/
}

int intersection_set(int A[], int n, int B[], int m, int C[])
{
        int size=0; /*C olonlogiin hemjee*/
        for(int i=0; i<m; i++){
                for(int l=0; l<n; l++){ 
                        if(A[l]==B[i]){ /*A olonlogiin i elementiig B olonlogiin buh elementtei jishih*/
                                C[size]=A[l]; /*A ba B n olonog tul davhardal shalgah shaardlagagui gej uzev*/
                                size++;
                                break;
                        }
                }
                
        }
        return size;
}

