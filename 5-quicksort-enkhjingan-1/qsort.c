#include "my_qsort.h"

/*
  quicksort эрэмбэлэх аргын цааш хуваагдах ёсгүй хэмжээ
*/
#ifndef CUTOFF
#define CUTOFF 10
#endif

static int init_seed = 0;  // Random seed 1 удаа эхлүүлнэ

/*
  Оруулан эрэмбэлэх функц.
  [lo, hi] завсрах тоонуудыг оруулан эрэмбэлэх аргаар эрэмбэлнэ.
*/
static void insertion_sort(int a[], int lo, int hi)
{
        for(int i=lo+1; i<=hi; i++){
                int temp=a[i];
                int j=i-1;
                while(j>=lo && a[j]>temp){
                        a[j+1]=a[j];
                        j--;
                }
                a[j+1]=temp;
        }
}

/*
  Хоёр утгыг хооронд солих функц
*/
static void swap(int *a, int *b)
{
        int tmp = *a;
        *a = *b;
        *b = tmp;
}

/*
  [lo, hi] завсрыг санамсаргүйгээр холих функц.
*/
static void random_shuffle(int a[], int lo, int hi)
{
        if (init_seed == 0) {
                srand(time(NULL));
                init_seed = 1;
        }
        int i, j;
        for (i = lo; i <= hi; i++) {
                j = rand() % (hi - lo) + lo;
                swap(&a[i], &a[j]);
        }
}

/*
  1-pivot хурдан эрэмбэлэх функц.
*/
static void _single_pivot_qsort(int a[], int lo, int hi)
{
        if(hi<=lo+CUTOFF-1){
                insertion_sort(a, lo, hi);
                return;
        }
        int pivot=a[hi];
        int i=lo-1;
        for(int j=lo; j<hi; j++){
                if(a[j]<pivot){
                        i++;
                        swap(&a[i], &a[j]);
                }
        }
        swap(&a[i+1], &a[hi]);
        int p=i+1;
        _single_pivot_qsort(a, lo, p-1);
        _single_pivot_qsort(a, p+1, hi);
}

/*
  wrapper function for _single_pivot_qsort
  _single_pivot_qsort-ыг дуудахад ашиглах функц
 */
void single_pivot_qsort(int a[], int lo, int hi)
{
        random_shuffle(a, lo, hi);
        _single_pivot_qsort(a, lo, hi);
}

/*
  Dual-pivot хурдан эрэмбэлэх функц
*/
static void _dual_pivot_qsort(int a[], int lo, int hi)
{
        if(hi<=lo+CUTOFF-1){
                insertion_sort(a, lo, hi);
                return;
        }
        if(a[lo]>a[hi]){
                swap(&a[lo], &a[hi]); 
        }
        int p1=a[lo], p2=a[hi];
        int left=lo+1, right=hi-1, i=left;

        while(i<=right){
                if (a[i]<p1) {
                        swap(&a[i], &a[left]);
                        left++;
                } 
                else if(a[i]>p2){
                        swap(&a[i], &a[right]);
                        right--;
                        i--;
                }
                i++;
        }
        left--;
        right++;
        swap(&a[lo], &a[left]);
        swap(&a[hi], &a[right]);
        _dual_pivot_qsort(a, lo, left-1);
        _dual_pivot_qsort(a, left+1, right-1);
        _dual_pivot_qsort(a, right+1, hi);
}
/*
  wrapper function for _dual_pivot_qsort
  _dual_pivot_qsort-ыг дуудахад ашиглах функц
*/
void dual_pivot_qsort(int a[], int lo, int hi)
{
        random_shuffle(a, lo, hi);
        _dual_pivot_qsort(a, lo, hi);
}

