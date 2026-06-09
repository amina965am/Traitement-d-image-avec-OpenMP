/*
 * ================================================================
 *  TP OpenMP — Exercice 1 : Prise en main d'OpenMP
 * ================================================================
 *  Compilation :
 *    gcc -fopenmp ex1_hello_openmp.c -o ex1 && ./ex1
 * ================================================================
 */
#include <stdio.h>
#include <omp.h>

/* ----------------------------------------------------------------
 *  Exercice 1.1 — Affichage parallèle
 *  Chaque thread doit afficher son numéro et le nombre total
 *  de threads actifs.
 *
 *  TODO : ajoutez #pragma omp parallel avant le bloc { }
 * ---------------------------------------------------------------- */
void exercice_1_1() {
    printf("\n--- Exercice 1.1 : Hello depuis chaque thread ---\n");

    /* TODO : #pragma omp parallel ici */
    {
        int id = omp_get_thread_num();
        int nb = omp_get_num_threads();
        printf("  Bonjour depuis le thread %d / %d\n", id, nb);
    }

    /* Question : les threads s'affichent-ils dans l'ordre ? Pourquoi ? */
}

/* ----------------------------------------------------------------
 *  Exercice 1.2 — Somme parallèle avec reduction
 *  Calculez la somme des entiers de 0 à N en parallèle.
 *  Vérifiez que le résultat est correct : N*(N-1)/2
 *
 *  TODO : ajoutez #pragma omp parallel for reduction(+:somme)
 * ---------------------------------------------------------------- */
void exercice_1_2() {
    printf("\n--- Exercice 1.2 : Somme parallele avec reduction ---\n");
    long N = 100000000L;
    long somme = 0;

    double debut = omp_get_wtime();

    /* TODO : #pragma omp parallel for reduction(+:somme) */
    for (long i = 0; i < N; i++) {
        somme += i;
    }

    double temps = (omp_get_wtime() - debut) * 1000.0;

    printf("  Somme calculee : %ld\n", somme);
    printf("  Somme attendue : %ld\n", N * (N - 1) / 2);
    printf("  Resultat %s\n", (somme == N*(N-1)/2) ? "CORRECT ✓" : "INCORRECT ✗");
    printf("  Temps          : %.2f ms\n", temps);

    /*
     * Question : que se passe-t-il si vous oubliez reduction(+:somme) ?
     * Testez en le supprimant et observez le résultat.
     */
}

int main() {
    printf("================================================\n");
    printf("  TP OpenMP — Exercice 1 : Prise en main\n");
    printf("  Threads disponibles : %d\n", omp_get_max_threads());
    printf("================================================\n");

    exercice_1_1();
    exercice_1_2();

    return 0;
}
