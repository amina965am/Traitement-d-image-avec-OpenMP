/*
 * ================================================================
 *  TP OpenMP — Exercice 5 : Histogramme avec clause reduction
 * ================================================================
 *  Compilation :
 *    gcc -fopenmp -O2 ex5_histogramme.c -o ex5 -lm && ./ex5 image_test.jpg
 * ================================================================
 */
#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image.h"
#include "stb_image_write.h"

#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

typedef struct { unsigned char *data; int width, height, channels; } Image;
Image charger_image(const char *c){Image img;img.data=stbi_load(c,&img.width,&img.height,&img.channels,3);img.channels=3;if(!img.data){printf("ERREUR\n");exit(1);}printf("Image : %dx%d\n",img.width,img.height);return img;}
void liberer_image(Image *img){free(img->data);img->data=NULL;}

/* ----------------------------------------------------------------
 *  TODO : Implémentez histogramme() avec la clause reduction
 *
 *  Classez chaque pixel en 3 catégories selon sa luminosité :
 *    - Sombres : valeur entre   0 et  84
 *    - Moyens  : valeur entre  85 et 169
 *    - Clairs  : valeur entre 170 et 255
 *
 *  Luminosité d'un pixel i :
 *    v = 0.299*R + 0.587*G + 0.114*B
 *
 *  IMPORTANT : sans reduction, vous aurez une race condition.
 *  Utilisez : reduction(+:s) reduction(+:m) reduction(+:c)
 *
 *  #pragma omp parallel for num_threads(nb_threads) schedule(static)
 *          reduction(+:s) reduction(+:m) reduction(+:c)
 * ---------------------------------------------------------------- */
void histogramme(Image src, int nb_threads,
                 long *sombres, long *moyens, long *clairs) {
    int n = src.width * src.height;

    long s = 0, m = 0, c = 0;

    #pragma omp parallel for num_threads(nb_threads) schedule(static) \
        reduction(+:s) reduction(+:m) reduction(+:c)
    for (int i = 0; i < n; i++) {

        unsigned char v = (unsigned char)(
            0.299 * src.data[i*3 + 0] +
            0.587 * src.data[i*3 + 1] +
            0.114 * src.data[i*3 + 2]);

        if      (v <  85) s++;
        else if (v < 170) m++;
        else              c++;
    }

    *sombres = s;
    *moyens  = m;
    *clairs  = c;
}

/* ----------------------------------------------------------------
 *  Visualisation ASCII de l'histogramme
 * ---------------------------------------------------------------- */
void afficher_barre(const char *label, long val, long total) {
    int largeur = 40;
    int nb = (int)((double)val / total * largeur);
    printf("  %-8s |", label);
    for (int i = 0; i < nb; i++) printf("#");
    for (int i = nb; i < largeur; i++) printf(" ");
    printf("| %6ld (%.1f%%)\n", val, 100.0*val/total);
}

int main(int argc, char *argv[]) {
    const char *chemin = (argc > 1) ? argv[1] : "image_test.jpg";
    printf("================================================\n");
    printf("  Exercice 5 — Histogramme avec reduction\n");
    printf("  Threads CPU : %d\n", omp_get_max_threads());
    printf("================================================\n\n");

    Image src = charger_image(chemin);
    long total = (long)src.width * src.height;
    long s, m, c;

    /* Test 1 : avec 1 thread */
    printf("--- Avec 1 thread ---\n");
    double d = omp_get_wtime();
    histogramme(src, 1, &s, &m, &c);
    printf("  Temps : %.2f ms\n\n", (omp_get_wtime()-d)*1000.0);
    afficher_barre("Sombres",  s, total);
    afficher_barre("Moyens",   m, total);
    afficher_barre("Clairs",   c, total);

    /* Test 2 : avec 8 threads */
    printf("\n--- Avec 8 threads ---\n");
    d = omp_get_wtime();
    histogramme(src, 8, &s, &m, &c);
    printf("  Temps : %.2f ms\n\n", (omp_get_wtime()-d)*1000.0);
    afficher_barre("Sombres",  s, total);
    afficher_barre("Moyens",   m, total);
    afficher_barre("Clairs",   c, total);

    printf("\n  Total pixels : %ld\n", total);

    /*
     * Question : essayez de supprimer reduction(+:s,m,c).
     * Que se passe-t-il ? Le résultat est-il toujours le même ?
     */

    liberer_image(&src);
    return 0;
}
