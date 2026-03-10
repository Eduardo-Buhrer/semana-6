#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Estrutura para armazenar estatísticas
typedef struct {
    int comparacoes;
    int trocas;
} Estatisticas;

// Protótipos das funções de ordenação
void bubbleSort(int vetor[], int n, Estatisticas *est);
void selectionSort(int vetor[], int n, Estatisticas *est);
void insertionSort(int vetor[], int n, Estatisticas *est);
void quickSort(int vetor[], int low, int high, Estatisticas *est);
int partition(int vetor[], int low, int high, Estatisticas *est);
void mergeSort(int vetor[], int left, int right, Estatisticas *est);
void merge(int vetor[], int left, int mid, int right, Estatisticas *est);
void shellSort(int vetor[], int n, Estatisticas *est);
void heapSort(int vetor[], int n, Estatisticas *est);
void heapify(int vetor[], int n, int i, Estatisticas *est);

// Funções auxiliares
void exibirVetor(int vetor[], int n);
void copiarVetor(int origem[], int destino[], int n);
void resetarEstatisticas(Estatisticas *est);
void exibirEstatisticas(Estatisticas est);

int main() {
    int opcao, quantidade, valor;
    int *vetorOriginal = NULL;
    int *vetorTrabalho = NULL;
    Estatisticas est;
    
    printf("===========================================\n");
    printf("   ORDENACAO DINAMICA COM MULTIPLOS ALGORITMOS\n");
    printf("===========================================\n\n");
    
    // Menu de seleção do algoritmo
    printf("Escolha o algoritmo:\n");
    printf("1 - Bubble Sort\n");
    printf("2 - Selection Sort\n");
    printf("3 - Insertion Sort\n");
    printf("4 - Quick Sort\n");
    printf("5 - Merge Sort\n");
    printf("6 - Shell Sort\n");
    printf("7 - Heap Sort\n");
    printf("Opcao: ");
    scanf("%d", &opcao);
    
    // Validação da opção
    if (opcao < 1 || opcao > 7) {
        printf("Opcao invalida! Usando Bubble Sort como padrao.\n");
        opcao = 1;
    }
    
    printf("\nQuantos valores deseja inserir? ");
    scanf("%d", &quantidade);
    
    if (quantidade <= 0) {
        printf("Quantidade invalida!\n");
        return 1;
    }
    
    // Alocação dos vetores
    vetorOriginal = (int*)malloc(quantidade * sizeof(int));
    vetorTrabalho = (int*)malloc(quantidade * sizeof(int));
    
    if (vetorOriginal == NULL || vetorTrabalho == NULL) {
        printf("Erro de alocacao de memoria!\n");
        return 1;
    }
    
    printf("\n-------------------------------------------\n");
    
    // Processamento das inserções
    for (int i = 0; i < quantidade; i++) {
        printf("Digite o valor: ");
        scanf("%d", &valor);
        
        vetorOriginal[i] = valor;
        
        // Copia o vetor original para o vetor de trabalho
        copiarVetor(vetorOriginal, vetorTrabalho, i + 1);
        
        // Reseta as estatísticas
        resetarEstatisticas(&est);
        
        // Aplica o algoritmo escolhido
        switch(opcao) {
            case 1:
                bubbleSort(vetorTrabalho, i + 1, &est);
                printf("Bubble Sort aplicado.\n");
                break;
            case 2:
                selectionSort(vetorTrabalho, i + 1, &est);
                printf("Selection Sort aplicado.\n");
                break;
            case 3:
                insertionSort(vetorTrabalho, i + 1, &est);
                printf("Insertion Sort aplicado.\n");
                break;
            case 4:
                quickSort(vetorTrabalho, 0, i, &est);
                printf("Quick Sort aplicado.\n");
                break;
            case 5:
                mergeSort(vetorTrabalho, 0, i, &est);
                printf("Merge Sort aplicado.\n");
                break;
            case 6:
                shellSort(vetorTrabalho, i + 1, &est);
                printf("Shell Sort aplicado.\n");
                break;
            case 7:
                heapSort(vetorTrabalho, i + 1, &est);
                printf("Heap Sort aplicado.\n");
                break;
        }
        
        // Exibe o resultado
        printf("Estrutura atual: ");
        exibirVetor(vetorTrabalho, i + 1);
        exibirEstatisticas(est);
        printf("-------------------------------------------\n");
    }
    
    // Libera a memória alocada
    free(vetorOriginal);
    free(vetorTrabalho);
    
    return 0;
}

// FUNÇÕES DE ORDENAÇÃO 

// 1. BUBBLE SORT
void bubbleSort(int vetor[], int n, Estatisticas *est) {
    int i, j, temp;
    
    for (i = 0; i < n-1; i++) {
        for (j = 0; j < n-i-1; j++) {
            est->comparacoes++;
            if (vetor[j] > vetor[j+1]) {
                temp = vetor[j];
                vetor[j] = vetor[j+1];
                vetor[j+1] = temp;
                est->trocas++;
            }
        }
    }
}

// 2. SELECTION SORT
void selectionSort(int vetor[], int n, Estatisticas *est) {
    int i, j, min_idx, temp;
    
    for (i = 0; i < n-1; i++) {
        min_idx = i;
        for (j = i+1; j < n; j++) {
            est->comparacoes++;
            if (vetor[j] < vetor[min_idx]) {
                min_idx = j;
            }
        }
        if (min_idx != i) {
            temp = vetor[i];
            vetor[i] = vetor[min_idx];
            vetor[min_idx] = temp;
            est->trocas++;
        }
    }
}

// 3. INSERTION SORT
void insertionSort(int vetor[], int n, Estatisticas *est) {
    int i, key, j;
    
    for (i = 1; i < n; i++) {
        key = vetor[i];
        j = i - 1;
        
        while (j >= 0) {
            est->comparacoes++;
            if (vetor[j] > key) {
                vetor[j + 1] = vetor[j];
                est->trocas++;
                j = j - 1;
            } else {
                break;
            }
        }
        vetor[j + 1] = key;
        if (j + 1 != i) {
            // Conta a troca implícita (atribuição do key)
            est->trocas++;
        }
    }
}

// 4. QUICK SORT
int partition(int vetor[], int low, int high, Estatisticas *est) {
    int pivot = vetor[high];
    int i = (low - 1);
    int j, temp;
    
    for (j = low; j <= high - 1; j++) {
        est->comparacoes++;
        if (vetor[j] < pivot) {
            i++;
            temp = vetor[i];
            vetor[i] = vetor[j];
            vetor[j] = temp;
            est->trocas++;
        }
    }
    
    temp = vetor[i + 1];
    vetor[i + 1] = vetor[high];
    vetor[high] = temp;
    est->trocas++;
    
    return (i + 1);
}

void quickSort(int vetor[], int low, int high, Estatisticas *est) {
    if (low < high) {
        int pi = partition(vetor, low, high, est);
        quickSort(vetor, low, pi - 1, est);
        quickSort(vetor, pi + 1, high, est);
    }
}

// 5. MERGE SORT
void merge(int vetor[], int left, int mid, int right, Estatisticas *est) {
    int i, j, k;
    int n1 = mid - left + 1;
    int n2 = right - mid;
    
    int *L = (int*)malloc(n1 * sizeof(int));
    int *R = (int*)malloc(n2 * sizeof(int));
    
    for (i = 0; i < n1; i++)
        L[i] = vetor[left + i];
    for (j = 0; j < n2; j++)
        R[j] = vetor[mid + 1 + j];
    
    i = 0;
    j = 0;
    k = left;
    
    while (i < n1 && j < n2) {
        est->comparacoes++;
        if (L[i] <= R[j]) {
            vetor[k] = L[i];
            i++;
        } else {
            vetor[k] = R[j];
            j++;
        }
        est->trocas++;
        k++;
    }
    
    while (i < n1) {
        vetor[k] = L[i];
        est->trocas++;
        i++;
        k++;
    }
    
    while (j < n2) {
        vetor[k] = R[j];
        est->trocas++;
        j++;
        k++;
    }
    
    free(L);
    free(R);
}

void mergeSort(int vetor[], int left, int right, Estatisticas *est) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(vetor, left, mid, est);
        mergeSort(vetor, mid + 1, right, est);
        merge(vetor, left, mid, right, est);
    }
}

// 6. SHELL SORT
void shellSort(int vetor[], int n, Estatisticas *est) {
    int gap, i, j, temp;
    
    for (gap = n/2; gap > 0; gap /= 2) {
        for (i = gap; i < n; i++) {
            temp = vetor[i];
            
            for (j = i; j >= gap; j -= gap) {
                est->comparacoes++;
                if (vetor[j - gap] > temp) {
                    vetor[j] = vetor[j - gap];
                    est->trocas++;
                } else {
                    break;
                }
            }
            vetor[j] = temp;
            if (j != i) {
                est->trocas++;
            }
        }
    }
}

// 7. HEAP SORT
void heapify(int vetor[], int n, int i, Estatisticas *est) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    int temp;
    
    if (left < n) {
        est->comparacoes++;
        if (vetor[left] > vetor[largest])
            largest = left;
    }
    
    if (right < n) {
        est->comparacoes++;
        if (vetor[right] > vetor[largest])
            largest = right;
    }
    
    if (largest != i) {
        temp = vetor[i];
        vetor[i] = vetor[largest];
        vetor[largest] = temp;
        est->trocas++;
        heapify(vetor, n, largest, est);
    }
}

void heapSort(int vetor[], int n, Estatisticas *est) {
    int i, temp;
    
    for (i = n / 2 - 1; i >= 0; i--)
        heapify(vetor, n, i, est);
    
    for (i = n - 1; i > 0; i--) {
        temp = vetor[0];
        vetor[0] = vetor[i];
        vetor[i] = temp;
        est->trocas++;
        heapify(vetor, i, 0, est);
    }
}

//  FUNÇÕES AUXILIARES 

void exibirVetor(int vetor[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", vetor[i]);
    }
    printf("\n");
}

void copiarVetor(int origem[], int destino[], int n) {
    for (int i = 0; i < n; i++) {
        destino[i] = origem[i];
    }
}

void resetarEstatisticas(Estatisticas *est) {
    est->comparacoes = 0;
    est->trocas = 0;
}

void exibirEstatisticas(Estatisticas est) {
    printf("Comparacoes: %d | Trocas: %d\n", est.comparacoes, est.trocas);
}