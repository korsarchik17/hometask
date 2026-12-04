#include "sort.hpp"

#include <algorithm>

namespace biv {

void bubble_sort_classic(int* const arr, const int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int t = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = t;
            }
        }
    }
}

void bubble_sort_no_swapped_opt(int* const arr, const int size) {
    bool is_swapped;
    int i = 0;
    do {
        is_swapped = false;
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int t = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = t;
                is_swapped = true;
            }
        }
        i++;
    } while (is_swapped);
}

void bubble_sort_bound_opt(int* const arr, const int size) {
    int end = size - 1;
    while (end > 0) {
        int last_swap = 0;
        for (int j = 0; j < end; j++) {
            if (arr[j] > arr[j + 1]) {
                int t = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = t;
                last_swap = j;
            }
        }
        end = last_swap;
    }
}

void shaker_sort(int* const arr, const int size) {
    int begin = 0;
    int end = size - 1;
    bool is_swapped = true;

    while (is_swapped) {
        is_swapped = false;
        for (int i = begin; i < end; i++) {
            if (arr[i] > arr[i + 1]) {
                int t = arr[i];
                arr[i] = arr[i + 1];
                arr[i + 1] = t;
                is_swapped = true;
            }
        }
        end--;

        if (!is_swapped) break;

        is_swapped = false;
        for (int i = end; i > begin; i--) {
            if (arr[i] < arr[i - 1]) {
                int t = arr[i];
                arr[i] = arr[i - 1];
                arr[i - 1] = t;
                is_swapped = true;
            }
        }
        begin++;
    }
}

void shaker_sort_bound_opt(int* const arr, const int size) {
    int begin = 0;
    int end = size - 1;

    while (begin < end) {
        int last_swap = begin;
        for (int i = begin; i < end; i++) {
            if (arr[i] > arr[i + 1]) {
                int t = arr[i];
                arr[i] = arr[i + 1];
                arr[i + 1] = t;
                last_swap = i;
            }
        }
        end = last_swap;

        last_swap = end;
        for (int i = end; i > begin; i--) {
            if (arr[i] < arr[i - 1]) {
                int t = arr[i];
                arr[i] = arr[i - 1];
                arr[i - 1] = t;
                last_swap = i;
            }
        }
        begin = last_swap;
    }
}

void odd_even_sort(int* const arr, const int size) {
    bool is_swapped;
    do {
        is_swapped = false;
        for (int j = 0; j < size - 1; j += 2) {
            if (arr[j] > arr[j + 1]) {
                int t = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = t;
                is_swapped = true;
            }
        }
        for (int j = 1; j < size - 1; j += 2) {
            if (arr[j] > arr[j + 1]) {
                int t = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = t;
                is_swapped = true;
            }
        }
    } while (is_swapped);
}

void comb_sort(int* const arr, const int size) {
    if (size < 2) return;

    double factor = 1.25;
    int step = size - 1;
    bool is_swapped = true;
    while (step > 1 || is_swapped) {
        is_swapped = false;
        for (int i = 0; i + step < size; i++) {
            if (arr[i] > arr[i + step]) {
                int t = arr[i];
                arr[i] = arr[i + step];
                arr[i + step] = t;
                is_swapped = true;
            }
        }
        if (step > 1) {
            step /= factor;
            is_swapped = true;
        }
    }
}

void selection_sort(int* const arr, const int size) {
    for (int i = 0; i < size - 1; i++) {
        int min = i;
        for (int j = i + 1; j < size; j++) {
            if (arr[j] < arr[min]) {
                min = j;
            }
        }
        if (min != i) {
            int t = arr[i];
            arr[i] = arr[min];
            arr[min] = t;
        }
    }
}

void insertion_sort(int* const arr, const int size) {
    for (int i = 1; i < size; i++) {
        int j = i;
        int x = arr[j];
        while (j > 0 && x < arr[j - 1]) {
            arr[j] = arr[j - 1];
            j--;
        }
        arr[j] = x;
    }
}

void insertion_sort_binary(int* const arr, const int size) {
    for (int i = 1; i < size; i++) {
        int x = arr[i];

        int beg = 0;
        int end = i - 1;
        while (beg < end) {
            int mid = (beg + end) / 2;
            if (x < arr[mid]) {
                end = mid;
            } else {
                beg = mid + 1;
            }
        }

        if (x < arr[beg]) {
            for (int j = i; j > beg; j--) {
                arr[j] = arr[j - 1];
            }
            arr[beg] = x;
        }
    }
}

void shell_sort(int* const arr, const int size) {
    int step = size / 2;
    while (step > 0) {
        for (int i = step; i < size; i++) {
            int j = i;
            int x = arr[j];
            while (j >= step && x < arr[j - step]) {
                arr[j] = arr[j - step];
                j -= step;
            }
            arr[j] = x;
        }
        step /= 2;
    }
}

static int median_of_three(const int a, const int b, const int c) {
    if ((a <= b && b <= c) || (c <= b && b <= a)) return b;
    if ((b <= a && a <= c) || (c <= a && a <= b)) return a;
    return c;
}

static void quick_sort_recursive(int* arr, const int beg, const int end) {
    if (beg >= end) return;

    int pivot = median_of_three(arr[beg], arr[(beg + end) / 2], arr[end]);

    int i = beg, j = end;
    while (i <= j) {
        while (arr[i] < pivot) i++;
        while (arr[j] > pivot) j--;
        if (i <= j) std::swap(arr[i++], arr[j--]);
    }

    quick_sort_recursive(arr, beg, j);
    quick_sort_recursive(arr, i, end);
}

void quick_sort_median3(int* const arr, const int size) {
    quick_sort_recursive(arr, 0, size - 1);
}

static void merge(int* arr, int* buf, const int beg, const int mid, const int end) {
    int i = beg, j = mid + 1, k = beg;

    while (i <= mid && j <= end) {
        if (arr[i] <= arr[j]) buf[k++] = arr[i++];
        else buf[k++] = arr[j++];
    }

    if (i > mid) {
        while (j <= end) buf[k++] = arr[j++];
    } else {
        while (i <= mid) buf[k++] = arr[i++];
    }

    for (i = beg; i <= end; i++) arr[i] = buf[i];
}

static void merge_recursive(int* arr, int* buf, const int beg, const int end) {
    if (beg >= end) return;

    int mid = (beg + end) / 2;

    merge_recursive(arr, buf, beg, mid);
    merge_recursive(arr, buf, mid + 1, end);

    merge(arr, buf, beg, mid, end);
}

void merge_sort(int* const arr, const int size) {
    if (size < 2) return;

    int* buf = new int[size];
    merge_recursive(arr, buf, 0, size - 1);
    delete[] buf;
}

static void heapify(int* arr, const int arr_size, const int current_root) {
    int max = current_root;
    int left = 2 * current_root + 1;
    int right = 2 * current_root + 2;

    if (left < arr_size && arr[left] > arr[max]) {
        max = left;
    }

    if (right < arr_size && arr[right] > arr[max]) {
        max = right;
    }

    if (max != current_root) {
        std::swap(arr[current_root], arr[max]);
        heapify(arr, arr_size, max);
    }
}

void heap_sort(int* const arr, const int arr_size) {
    for (int i = arr_size / 2 - 1; i >= 0; i--) {
        heapify(arr, arr_size, i);
    }

    for (int i = arr_size - 1; i >= 0; i--) {
        std::swap(arr[0], arr[i]);
        heapify(arr, i, 0);
    }
}

}

void introsort(int* arr, const int size) {

}

void msd_sort(int* arr, const int size) {

}

void lsd_sort(int* arr, const int size) {

}

