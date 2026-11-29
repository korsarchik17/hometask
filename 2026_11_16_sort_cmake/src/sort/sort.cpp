#include "sort.hpp"

#include <algorithm>
#include <utility>

namespace biv {

// ---------- Пузырьки ----------

void bubble_sort_classic(int* arr, const int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) std::swap(arr[j], arr[j + 1]);
        }
    }
}

void bubble_sort_no_swapped_opt(int* arr, const int size) {
    bool is_swapped = true;
    for (int i = 0; is_swapped && i < size - 1; i++) {
        is_swapped = false;
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                std::swap(arr[j], arr[j + 1]);
                is_swapped = true;
            }
        }
    }
}

void bubble_sort_bound_opt(int* arr, const int size) {
    int end = size - 1;  // правая граница (индекс последнего непроверенного элемента)
    while (end > 0) {
        int last_swap = 0;
        for (int j = 0; j < end; j++) {
            if (arr[j] > arr[j + 1]) {
                std::swap(arr[j], arr[j + 1]);
                last_swap = j;
            }
        }
        end = last_swap;  // всё правее места последнего обмена уже на своих местах
    }
}

// ---------- Шейкерные ----------

void shaker_sort(int* arr, const int size) {
    int begin = 0;
    int end = size - 1;
    bool is_swapped = true;
    while (is_swapped && begin < end) {
        is_swapped = false;
        for (int i = begin; i < end; i++) {
            if (arr[i] > arr[i + 1]) {
                std::swap(arr[i], arr[i + 1]);
                is_swapped = true;
            }
        }
        end--;
        if (!is_swapped) break;

        is_swapped = false;
        for (int i = end; i > begin; i--) {
            if (arr[i] < arr[i - 1]) {
                std::swap(arr[i], arr[i - 1]);
                is_swapped = true;
            }
        }
        begin++;
    }
}

void shaker_sort_bound_opt(int* arr, const int size) {
    int begin = 0;
    int end = size - 1;
    while (begin < end) {
        int new_end = begin;
        for (int i = begin; i < end; i++) {
            if (arr[i] > arr[i + 1]) {
                std::swap(arr[i], arr[i + 1]);
                new_end = i;
            }
        }
        end = new_end;

        int new_begin = end;
        for (int i = end; i > begin; i--) {
            if (arr[i] < arr[i - 1]) {
                std::swap(arr[i], arr[i - 1]);
                new_begin = i;
            }
        }
        begin = new_begin;
    }
}

// ---------- Чёт-нечет ----------

void odd_even_sort(int* arr, const int size) {
    bool is_swapped = true;
    while (is_swapped) {
        is_swapped = false;
        for (int j = 0; j < size - 1; j += 2) {
            if (arr[j] > arr[j + 1]) {
                std::swap(arr[j], arr[j + 1]);
                is_swapped = true;
            }
        }
        for (int j = 1; j < size - 1; j += 2) {
            if (arr[j] > arr[j + 1]) {
                std::swap(arr[j], arr[j + 1]);
                is_swapped = true;
            }
        }
    }
}

// ---------- Расчёска ----------

void comb_sort(int* arr, const int size) {
    if (size < 2) return;  // пустой массив и массив из 1 элемента уже отсортированы

    const double factor = 1.25;
    int step = size;
    bool is_swapped = true;
    // Шаг уменьшаем В НАЧАЛЕ итерации, чтобы обязательно выполнился хотя бы один
    // проход с шагом 1 и мы не вышли из цикла раньше времени.
    while (step > 1 || is_swapped) {
        if (step > 1) {
            step = static_cast<int>(step / factor);
            if (step < 1) step = 1;
        }
        is_swapped = false;
        for (int i = 0; i + step < size; i++) {
            if (arr[i] > arr[i + step]) {
                std::swap(arr[i], arr[i + step]);
                is_swapped = true;
            }
        }
    }
}

// ---------- Выбором ----------

void selection_sort(int* arr, const int size) {
    for (int i = 0; i < size - 1; i++) {
        int min = i;
        for (int j = i + 1; j < size; j++) {
            if (arr[j] < arr[min]) min = j;
        }
        if (min != i) std::swap(arr[i], arr[min]);
    }
}

// ---------- Вставками ----------

void insertion_sort(int* arr, const int size) {
    for (int i = 1; i < size; i++) {
        int j = i;
        const int x = arr[j];
        while (j > 0 && x < arr[j - 1]) {
            arr[j] = arr[j - 1];
            j--;
        }
        arr[j] = x;
    }
}

void insertion_sort_binary(int* arr, const int size) {
    for (int i = 1; i < size; i++) {
        const int x = arr[i];

        // Ищем позицию вставки в отсортированной части [0, i).
        // Условие "x < arr[mid]" (строго) сохраняет устойчивость.
        int beg = 0;
        int end = i;
        while (beg < end) {
            const int mid = beg + (end - beg) / 2;
            if (x < arr[mid]) {
                end = mid;
            } else {
                beg = mid + 1;
            }
        }

        for (int j = i; j > beg; j--) arr[j] = arr[j - 1];
        arr[beg] = x;
    }
}

// ---------- Шелла ----------

void shell_sort(int* arr, const int size) {
    int step = size / 2;
    while (step > 0) {
        for (int i = step; i < size; i++) {
            int j = i;
            const int x = arr[j];
            while (j >= step && x < arr[j - step]) {
                arr[j] = arr[j - step];
                j -= step;
            }
            arr[j] = x;
        }
        step /= 2;
    }
}

// ---------- Быстрая (медиана трёх) ----------

static int median_of_three(const int a, const int b, const int c) {
    if ((a <= b && b <= c) || (c <= b && b <= a)) return b;
    if ((b <= a && a <= c) || (c <= a && a <= b)) return a;
    return c;
}

static void quick_sort_rec(int* const arr, const int beg, const int end) {
    if (beg >= end) return;

    const int pivot = median_of_three(arr[beg], arr[(beg + end) / 2], arr[end]);

    int i = beg, j = end;
    while (i <= j) {
        while (arr[i] < pivot) i++;
        while (arr[j] > pivot) j--;
        if (i <= j) {
            std::swap(arr[i], arr[j]);
            i++;
            j--;
        }
    }

    quick_sort_rec(arr, beg, j);
    quick_sort_rec(arr, i, end);
}

void quick_sort_median3(int* arr, const int size) {
    quick_sort_rec(arr, 0, size - 1);
}

// ---------- Слиянием ----------

static void merge(int* const arr, int* const buf, const int beg, const int mid, const int end) {
    int i = beg, j = mid + 1, k = beg;

    while (i <= mid && j <= end) {
        if (arr[i] <= arr[j]) buf[k++] = arr[i++];  // "<=" — для устойчивости
        else buf[k++] = arr[j++];
    }
    while (i <= mid) buf[k++] = arr[i++];
    while (j <= end) buf[k++] = arr[j++];

    for (int t = beg; t <= end; t++) arr[t] = buf[t];
}

static void merge_sort_rec(int* const arr, int* const buf, const int beg, const int end) {
    if (beg >= end) return;

    const int mid = beg + (end - beg) / 2;
    merge_sort_rec(arr, buf, beg, mid);
    merge_sort_rec(arr, buf, mid + 1, end);
    merge(arr, buf, beg, mid, end);
}

void merge_sort(int* arr, const int size) {
    if (size < 2) return;
    int* buf = new int[size];
    merge_sort_rec(arr, buf, 0, size - 1);
    delete[] buf;
}

// ---------- Пирамидальная ----------

static void heapify(int* const arr, const int size, const int root) {
    int max = root;
    const int left = 2 * root + 1;
    const int right = 2 * root + 2;

    if (left < size && arr[left] > arr[max]) max = left;
    if (right < size && arr[right] > arr[max]) max = right;

    if (max != root) {
        std::swap(arr[root], arr[max]);
        heapify(arr, size, max);
    }
}

void heap_sort(int* arr, const int size) {
    // Для сортировки по возрастанию строим кучу с максимумом в корне.
    for (int i = size / 2 - 1; i >= 0; i--) heapify(arr, size, i);

    for (int i = size - 1; i > 0; i--) {
        std::swap(arr[0], arr[i]);
        heapify(arr, i, 0);
    }
}

}  // namespace biv
