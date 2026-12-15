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
        /* Буурах дарааллаар: том утга урагшаа гарна. */
        int i, j, v;
        for (i = lo + 1; i <= hi; i++) {
                v = a[i];
                for (j = i - 1; j >= lo && a[j] < v; j--)
                        a[j + 1] = a[j];
                a[j + 1] = v;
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
    if (lo >= hi)
        return;

    if (init_seed == 0) {
        srand(time(NULL));
        init_seed = 1;
    }

    int i, j;

    for (i = hi; i > lo; i--) {
        j = lo + rand() % (i - lo + 1);
        swap(&a[i], &a[j]);
    }
}

/*
  1-pivot хурдан эрэмбэлэх функц.
*/
static void _single_pivot_qsort(int a[], int lo, int hi)
{
        if (hi - lo + 1 <= CUTOFF) {
                insertion_sort(a, lo, hi);
                return;
        }
        /* a[lo]-г pivot болгон хуваана: зүүн тал >= pivot, баруун тал <= pivot
           (буурах дараалал). Тэнцүү утгууд хоёр тал руу тархана. */
        int v = a[lo];
        int i = lo, j = hi + 1;
        for (;;) {
                while (a[++i] > v)
                        if (i == hi) break;
                while (v > a[--j])
                        if (j == lo) break;
                if (i >= j) break;
                swap(&a[i], &a[j]);
        }
        swap(&a[lo], &a[j]);
        _single_pivot_qsort(a, lo, j - 1);
        _single_pivot_qsort(a, j + 1, hi);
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
        if (hi - lo + 1 <= CUTOFF) {
                insertion_sort(a, lo, hi);
                return;
        }
        /* Буурах дараалал: p1 >= p2. Хэсгүүд: [> p1] [p1..p2] [< p2] */
        if (a[lo] < a[hi])
                swap(&a[lo], &a[hi]);
        int p1 = a[lo], p2 = a[hi];
        int lt = lo + 1, gt = hi - 1, i = lo + 1;
        while (i <= gt) {
                if (a[i] > p1)
                        swap(&a[i++], &a[lt++]);
                else if (a[i] < p2)
                        swap(&a[i], &a[gt--]);
                else
                        i++;
        }
        swap(&a[lo], &a[--lt]);
        swap(&a[hi], &a[++gt]);
        _dual_pivot_qsort(a, lo, lt - 1);
        if (a[lt] != a[gt])
                _dual_pivot_qsort(a, lt + 1, gt - 1);
        _dual_pivot_qsort(a, gt + 1, hi);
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

