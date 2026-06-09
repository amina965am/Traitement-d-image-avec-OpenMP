/*
 * ================================================================
 *  TP OpenMP — Exercice 2 : Filtre niveaux de gris
 * ================================================================
 *  Compilation :
 *    gcc -fopenmp -O2 ex2_niveaux_de_gris.c -o ex2 -lm && ./ex2 image_test.jpg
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

Image charger_image(const char *c) {
    Image img;
    img.data = stbi_load(c, &img.width, &img.height, &img.channels, 3);
    img.channels = 3;
    if (!img.data) { printf("ERREUR : impossible de charger '%s'\n", c); exit(1); }
    printf("Image chargee : %dx%d pixels\n", img.width, img.height);
    return img;
}
Image creer_image(int w, int h) {
    Image img; img.width=w; img.height=h; img.channels=3;
    img.data = (unsigned char*)calloc(w*h*3, 1); return img;
}
void sauvegarder_image(const char *c, Image img) {
    stbi_write_png(c, img.width, img.height, 3, img.data, img.width*3);
    printf("  -> Sauvegarde : %s\n", c);
}
void liberer_image(Image *img) { free(img->data); img->data=NULL; }

/* ----------------------------------------------------------------
 *  TODO : Implémentez la fonction filtre_gris()
 *
 *  Formule perceptuelle :
 *    V = 0.299 × R  +  0.587 × G  +  0.114 × B
 *
 *  Chaque pixel i se trouve à :
 *    src.data[i*3+0] = Rouge
 *    src.data[i*3+1] = Vert
 *    src.data[i*3+2] = Bleu
 *
 *  Étapes :
 *  1. Ajoutez #pragma omp parallel for num_threads(nb_threads) schedule(static)
 *  2. Calculez v avec la formule ci-dessus
 *  3. Écrivez v dans les 3 canaux de dst
 * ---------------------------------------------------------------- */
void filtre_gris(Image src, Image dst, int nb_threads) {
    int n = src.width * src.height;

    /* TODO : pragma OpenMP ici */

    for (int i = 0; i < n; i++) {
        unsigned char r = src.data[i*3 + 0];
        unsigned char g = src.data[i*3 + 1];
        unsigned char b = src.data[i*3 + 2];

        unsigned char v = 0; /* TODO : remplacez 0 par la formule */

        dst.data[i*3 + 0] = v;
        dst.data[i*3 + 1] = v;
        dst.data[i*3 + 2] = v;
    }
}

/* ----------------------------------------------------------------
 *  TODO : Complétez mesurer_speedup()
 *  Mesurez le temps avec 1, 2, 4 et 8 threads.
 *  Calculez le speedup = t_sequentiel / t_parallele
 * ---------------------------------------------------------------- */
void mesurer_speedup(Image src) {
    printf("\n--- Mesure du speedup ---\n");
    Image dst = creer_image(src.width, src.height);

    int threads[] = {1, 2, 4, 8};
    double t_seq  = 0;

    printf("  %-8s  %-12s  %-10s  %-8s\n",
           "Threads", "Temps (ms)", "Speedup", "Gain %%");
    printf("  %-8s  %-12s  %-10s  %-8s\n",
           "-------", "----------", "-------", "------");

    for (int i = 0; i < 4; i++) {
        double debut = omp_get_wtime();

        /* TODO : appelez filtre_gris(src, dst, threads[i]) */

        double t = (omp_get_wtime() - debut) * 1000.0;
        if (i == 0) t_seq = t;

        double speedup = t_seq / t;
        double gain    = (1.0 - t / t_seq) * 100.0;

        printf("  %-8d  %-12.2f  %-10.2f  %-8.1f\n",
               threads[i], t, speedup, gain);
    }

    liberer_image(&dst);
}

int main(int argc, char *argv[]) {
    const char *chemin = (argc > 1) ? argv[1] : "image_test.jpg";

    printf("================================================\n");
    printf("  Exercice 2 — Filtre niveaux de gris\n");
    printf("  Threads CPU : %d\n", omp_get_max_threads());
    printf("================================================\n\n");

    Image src = charger_image(chemin);
    Image dst = creer_image(src.width, src.height);

    /* Appliquer et sauvegarder */
    filtre_gris(src, dst, 8);
    sauvegarder_image("ex2_output_gris.png", dst);

    /* Mesurer le speedup */
    mesurer_speedup(src);

    liberer_image(&src);
    liberer_image(&dst);
    return 0;
}
