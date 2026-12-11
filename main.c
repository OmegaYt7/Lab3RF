#include <stdio.h>
#include <stdlib.h>

// Обмен двух чисел через указатели //
void swap(int *a, int *b) {
    int t = *a;
    *a = *b;
    *b = t;
}

// I.2 Простейшая сортировка: нашли пару не по порядку, поменяли, i = 0 //
void sort_simple(int *mass, int n) {
    int i = 0;
    while (i < n - 1) {
        if (mass[i] > mass[i + 1]) {
            swap(&mass[i], &mass[i + 1]);
            i = 0;
        } else {
            i++;
        }
    }
}

// I.3 Обменная сортировка: новый элемент меняется с соседями влево //
void sort_exchange(int *mass, int n) {
    for (int i = 1; i < n; i++) {
        for (int j = i; j > 0 && mass[j - 1] > mass[j]; j--) {
            swap(&mass[j - 1], &mass[j]);
        }
    }
}

// I.4 Сортировка вставками: найти позицию, сдвинуть вправо, вставить //
void sort_insert(int *mass, int n) {
    for (int i = 1; i < n; i++) {
        int x = mass[i];
        int j = 0;
        while (j < i && mass[j] <= x) j++;
        for (int k = i; k > j; k--) {
            mass[k] = mass[k - 1];
        }
        mass[j] = x;
    }
}

// I.5 Сортировка выбором: максимум ставим в конец //
void sort_select(int *mass, int n) {
    for (int last = n - 1; last > 0; last--) {
        int max = 0;
        for (int i = 1; i <= last; i++) {
            if (mass[i] > mass[max]) max = i;
        }
        swap(&mass[max], &mass[last]);
    }
}

// I.6 Слияние двух серий: [a..c] и [c+1..b] через Aux //
void merge(int *mass, int *aux, int a, int c, int b) {
    int i = a, j = c + 1, k = a;
    while (i <= c && j <= b) {
        if (mass[i] <= mass[j]) aux[k++] = mass[i++];
        else aux[k++] = mass[j++];
    }
    while (i <= c) aux[k++] = mass[i++];
    while (j <= b) aux[k++] = mass[j++];
    for (k = a; k <= b; k++) mass[k] = aux[k];
}

void merge_rec(int *mass, int *aux, int a, int b) {
    if (a >= b) return; 
    int c = (a + b) / 2;
    merge_rec(mass, aux, a, c);
    merge_rec(mass, aux, c + 1, b);
    merge(mass, aux, a, c, b);
}

void sort_merge(int *mass, int n) {
    if (n <= 1) return;
    int *aux = (int *)malloc(n * sizeof(int));
    if (aux == NULL) {
        printf("Нет памяти\n");
        return;
    }
    merge_rec(mass, aux, 0, n - 1);
    free(aux);                                  // освобождаем, утечки нет //
}

void print_array(const char *name, int *mass, int n) {
    printf("%s: ", name);
    for (int i = 0; i < n; i++) printf("%d ", mass[i]);
    printf("\n");
}

// Копия массива, чтобы каждая сортировка получила одинаковые данные //
void copy_array(int *from, int *to, int n) {
    for (int i = 0; i < n; i++) to[i] = from[i];
}

int main() {
    int n;
    printf("Введите n: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Неверное n\n");
        return 0;
    }

    int *orig = (int *)malloc(n * sizeof(int));
    int *work = (int *)malloc(n * sizeof(int));
    if (orig == NULL || work == NULL) {
        printf("Нет памяти\n");
        free(orig);
        free(work);
        return 0;
    }

    printf("Введите %d чисел: ", n);
    for (int i = 0; i < n; i++) scanf("%d", &orig[i]);

    print_array("Исходный      ", orig, n);

    copy_array(orig, work, n);
    sort_simple(work, n);
    print_array("Простейшая    ", work, n);

    copy_array(orig, work, n);
    sort_exchange(work, n);
    print_array("Обменная      ", work, n);

    copy_array(orig, work, n);
    sort_insert(work, n);
    print_array("Вставками     ", work, n);

    copy_array(orig, work, n);
    sort_select(work, n);
    print_array("Выбором       ", work, n);

    copy_array(orig, work, n);
    sort_merge(work, n);
    print_array("Слиянием      ", work, n);

    free(orig);
    free(work);
    return 0;
}

/*Тесты

Ввод: 5 / 5 2 9 1 5
Все пять сортировок: 1 2 5 5 9

Ввод: 1 / 7
Все пять сортировок: 7

Ввод: 6 / -3 0 10 -3 8 2
Все пять сортировок: -3 -3 0 2 8 10

Ввод: 4 / 4 3 2 1
Все пять сортировок: 1 2 3 4
*/
