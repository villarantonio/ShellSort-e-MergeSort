#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

long long comparacoes = 0;
long long movimentacoes = 0;

int ciura_sequence[] = {1, 4, 10, 23, 57, 132, 301, 701, 1577, 3548, 7983, 17961, 40412, 90927, 204585, 460316, 1035711};
int ciura_size = 17;

int* gerar_shell_original(int n, int *size) {
    int *gaps = (int *)malloc(100 * sizeof(int));
    *size = 0;

    for (int gap = n / 2; gap > 0; gap /= 2) {
        gaps[(*size)++] = gap;
    }

    return gaps;
}

int* gerar_knuth(int n, int *size) {
    int *gaps = (int *)malloc(100 * sizeof(int));
    *size = 0;

    int gap = 1;
    while (gap < n) {
        gaps[(*size)++] = gap;
        gap = gap * 3 + 1;
    }

    for (int i = 0; i < *size / 2; i++) {
        int temp = gaps[i];
        gaps[i] = gaps[*size - 1 - i];
        gaps[*size - 1 - i] = temp;
    }

    return gaps;
}

int* gerar_ciura(int n, int *size) {
    int *gaps = (int *)malloc(100 * sizeof(int));
    *size = 0;

    int i;
    for (i = 0; i < ciura_size && ciura_sequence[i] < n; i++) {
        gaps[i] = ciura_sequence[i];
    }
    *size = i;

    if (*size > 0) {
        int last = gaps[*size - 1];
        while (last * 2.25 < n) {
            last = (int)(last * 2.25);
            gaps[(*size)++] = last;
        }
    }

    for (i = 0; i < *size / 2; i++) {
        int temp = gaps[i];
        gaps[i] = gaps[*size - 1 - i];
        gaps[*size - 1 - i] = temp;
    }

    return gaps;
}

void shellsort(int arr[], int n, int gaps[], int gap_size) {
    for (int g = 0; g < gap_size; g++) {
        int gap = gaps[g];

        for (int i = gap; i < n; i++) {
            int temp = arr[i];
            movimentacoes++;

            int j = i;
            while (j >= gap) {
                comparacoes++;
                if (arr[j - gap] > temp) {
                    arr[j] = arr[j - gap];
                    movimentacoes++;
                    j -= gap;
                } else {
                    break;
                }
            }

            arr[j] = temp;
            movimentacoes++;
        }
    }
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

int* copiar_array(int arr[], int n) {
    int *copia = (int *)malloc(n * sizeof(int));
    if (copia == NULL) {
        fprintf(stderr, "Erro ao alocar memória para cópia\n");
        return NULL;
    }
    memcpy(copia, arr, n * sizeof(int));
    return copia;
}

void executar_teste(int arr[], int n, const char *seq_name, const char *dataset_name,
                    int gaps[], int gap_size, FILE *output) {
    int *arr_copia = copiar_array(arr, n);
    if (arr_copia == NULL) {
        return;
    }

    comparacoes = 0;
    movimentacoes = 0;

    clock_t inicio = clock();
    shellsort(arr_copia, n, gaps, gap_size);
    clock_t fim = clock();

    double tempo_ms = ((double)(fim - inicio) / CLOCKS_PER_SEC) * 1000.0;

    fprintf(output, "Shellsort (%s),%s,%d,%.3f,%lld,%lld\n",
            seq_name, dataset_name, n, tempo_ms, comparacoes, movimentacoes);

    printf("  %s: tempo=%.3f ms, comp=%lld, mov=%lld\n",
           seq_name, tempo_ms, comparacoes, movimentacoes);

    free(arr_copia);
}

void processar_dataset(const char *filename, const char *dataset_name, FILE *output) {
    int n;
    int *arr = ler_arquivo(filename, &n);

    if (arr == NULL) {
        return;
    }

    printf("\nProcessando: %s (n=%d)\n", dataset_name, n);

    int shell_size, knuth_size, ciura_size_local;
    int *shell_gaps = gerar_shell_original(n, &shell_size);
    int *knuth_gaps = gerar_knuth(n, &knuth_size);
    int *ciura_gaps = gerar_ciura(n, &ciura_size_local);

    executar_teste(arr, n, "Shell", dataset_name, shell_gaps, shell_size, output);
    executar_teste(arr, n, "Knuth", dataset_name, knuth_gaps, knuth_size, output);
    executar_teste(arr, n, "Ciura", dataset_name, ciura_gaps, ciura_size_local, output);

    free(arr);
    free(shell_gaps);
    free(knuth_gaps);
    free(ciura_gaps);
}

int main() {
    FILE *output = fopen("shellsort_results.csv", "w");
    if (output == NULL) {
        fprintf(stderr, "Erro ao criar arquivo de resultados\n");
        return 1;
    }

    fprintf(output, "algoritmo,dataset,n,tempo_ms,comparacoes,movimentacoes\n");

    printf("=== Executando testes do Shellsort ===\n");
    printf("Sequências: Shell Original, Knuth, Ciura\n");

    processar_dataset("ordered_1000.txt", "ordered_1k", output);
    processar_dataset("ordered_10000.txt", "ordered_10k", output);
    processar_dataset("reverse_1000.txt", "reverse_1k", output);
    processar_dataset("reverse_10000.txt", "reverse_10k", output);
    processar_dataset("random_1000.txt", "random_1k", output);
    processar_dataset("random_10000.txt", "random_10k", output);

    fclose(output);

    printf("\n=== Testes concluídos! ===\n");
    printf("Resultados salvos em: shellsort_results.csv\n");

    return 0;
}

