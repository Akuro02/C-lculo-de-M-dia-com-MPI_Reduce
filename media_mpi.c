#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>
#include <time.h>

int main(int argc, char* argv[]) {

    int sizeOfVector = atoi(argv[1]);  // Transforma a entrada em inteiro
    int rank, size;
    float local_sum = 0;  // soma local
    float global_sum = 0; // soma global

    // Inicializacao do ambiente MPI
    MPI_Init(NULL, NULL);  
    MPI_Comm_rank(MPI_COMM_WORLD, &rank); 
    MPI_Comm_size(MPI_COMM_WORLD, &size);  

    // Gerar numéros aleatórios para o vetor local
    srand(time(NULL) * rank);
    float *random_numbers = (float *)malloc(sizeof(float) * sizeOfVector);
    for (int i = 0; i < sizeOfVector; ++i) {
        random_numbers[i] = (rand() / (float)RAND_MAX);  // número aleatório entre 0 e 1
    }

    // Calcula a soma local dos elementos
    for (int i = 0; i < sizeOfVector; ++i) {
        local_sum += random_numbers[i];
    }

    // Exibe a soma e média locais
    printf("Soma local do processo %d = %f, média = %f\n", rank, local_sum,
           local_sum / sizeOfVector);

    // Reduce para calcular a soma global
    MPI_Reduce(&local_sum, &global_sum, 1, MPI_FLOAT, MPI_SUM, 0, MPI_COMM_WORLD);

    // Rank 0 exibe a soma e média globais
    if (rank == 0) {
        printf("Soma total = %f, média global = %f\n",
               global_sum, global_sum / (sizeOfVector * size));
    }

    free(random_numbers);  // Libera a memória alocada

    MPI_Barrier(MPI_COMM_WORLD);
    MPI_Finalize(); 

    return 0;
}