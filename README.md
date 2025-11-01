# Exercício MPI: Cálculo de Média com `MPI_Reduce`

## Feito Por:
- Marco Antonio de Camargo - 10418309
- Natan Moreira Passos - 10417916
- Nicolas Henriques de Almeida - 10418357 <br> <br>
Sala 06G - Mackenzie

## Objetivo
Desenvolver um programa em **C com MPI** no qual cada processo calcule a soma local de um vetor contendo números aleatórios e, em seguida, envie esse resultado para o processo 0, que será responsável por calcular a média global.<br>

---
## Funcionamento
1. Ambiente MPI é inicializado.
2. Um vetor de tamanho N é preenchido com números aleatórios no intervalo de 0 a 1.
3. Cada processo calcula a soma local dos valores no vetor, somando os elementos de forma sequencial.
4. As somas locais são exibidas e, em seguida, enviadas para o processo raiz utilizando a função MPI_Reduce, que as acumula na variável de soma global.
5. O processo raiz calcula a média global a partir da soma global.
6. Processo raiz exibe soma global e média global
---
## Compilação e execução
### Compilar o código
- **Usando mpicc manualmente:**
``` bash
mpicc mpicc media_mpi.c -o media_mpi
```
- Isso criará o executável `media_mpi`.

### Execução
``` bash
mpirun -np <"Numero de Processos"> ./media_mpi <"Tamanho do vetor">
```
---