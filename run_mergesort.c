#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

long long comparacoes = 0;
long long movimentacoes = 0;

void merge(int arr[], int left, int mid, int right, int temp[]) {
    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right) {
        comparacoes++;
        if (arr[i] <= arr[j]) {
            temp[k++] = arr[i++];
            movimentacoes++;
        } else {
            temp[k++] = arr[j++];
            movimentacoes++;
        }
    }

    while (i <= mid) {
        temp[k++] = arr[i++];
        movimentacoes++;
    }

    while (j <= right) {
        temp[k++] = arr[j++];
        movimentacoes++;
    }

    for (i = left; i <= right; i++) {
        arr[i] = temp[i];
        movimentacoes++;
    }
}

void mergesort_recursivo(int arr[], int left, int right, int temp[]) {
    if (left < right) {
        int mid = left + (right - left) / 2;

        mergesort_recursivo(arr, left, mid, temp);
        mergesort_recursivo(arr, mid + 1, right, temp);
        merge(arr, left, mid, right, temp);
    }
}

void mergesort(int arr[], int n) {
    int *temp = (int *)malloc(n * sizeof(int));
    if (temp == NULL) {
        fprintf(stderr, "Erro ao alocar memória temporária\n");
        exit(1);
    }
    mergesort_recursivo(arr, 0, n - 1, temp);
    free(temp);
}

int* ler_arquivo(const char *filename, int *n) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Erro ao abrir arquivo: %s\n", filename);
        return NULL;
    }

    *n = 0;
    int temp;
    while (fscanf(file, "%d", &temp) == 1) {
        (*n)++;
    }

    int *arr = (int *)malloc(*n * sizeof(int));
    if (arr == NULL) {
        fprintf(stderr, "Erro ao alocar memória\n");
        fclose(file);
        return NULL;
    }

    rewind(file);
    for (int i = 0; i < *n; i++) {
        fscanf(file, "%d", &arr[i]);
    }

    fclose(file);
    return arr;
}

void executar_teste(const char *filename, const char *dataset_name, FILE *output) {
    int n;
    int *arr = ler_arquivo(filename, &n);

    if (arr == NULL) {
        return;
    }

    comparacoes = 0;
    movimentacoes = 0;

    clock_t inicio = clock();
    mergesort(arr, n);
    clock_t fim = clock();

    double tempo_ms = ((double)(fim - inicio) / CLOCKS_PER_SEC) * 1000.0;

    fprintf(output, "Mergesort,%s,%d,%.3f,%lld,%lld\n",
            dataset_name, n, tempo_ms, comparacoes, movimentacoes);

    printf("Processado: %s (n=%d, tempo=%.3f ms, comp=%lld, mov=%lld)\n",
           dataset_name, n, tempo_ms, comparacoes, movimentacoes);

    free(arr);
}

int main() {
    FILE *output = fopen("mergesort_results.csv", "w");
    if (output == NULL) {
        fprintf(stderr, "Erro ao criar arquivo de resultados\n");
        return 1;
    }

    fprintf(output, "algoritmo,dataset,n,tempo_ms,comparacoes,movimentacoes\n");

    printf("=== Executando testes do Mergesort ===\n\n");

    executar_teste("ordered_1000.txt", "ordered_1k", output);
    executar_teste("ordered_10000.txt", "ordered_10k", output);
    executar_teste("reverse_1000.txt", "reverse_1k", output);
    executar_teste("reverse_10000.txt", "reverse_10k", output);
    executar_teste("random_1000.txt", "random_1k", output);
    executar_teste("random_10000.txt", "random_10k", output);

    fclose(output);

    printf("\n=== Testes concluídos! ===\n");
    printf("Resultados salvos em: mergesort_results.csv\n");

    return 0;
}

