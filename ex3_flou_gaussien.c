/*
 * ================================================================
 *  TP OpenMP — Exercice 3 : Flou gaussien + comparaison schedules
 * ================================================================
 *  Compilation :
 *    gcc -fopenmp -O2 ex3_flou_gaussien.c -o ex3 -lm && ./ex3 image_test.jpg
 * ================================================================
 */
#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image.h"
#include "stb_image_write.h"
#include <string.h>


#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

typedef struct { unsigned char *data; int width, height, channels; } Image;
Image charger_image(const char *c) {
    Image img; img.data=stbi_load(c,&img.width,&img.height,&img.channels,3); img.channels=3;
    if(!img.data){printf("ERREUR\n");exit(1);} printf("Image : %dx%d\n",img.width,img.height); return img;
}
Image creer_image(int w,int h){Image img;img.width=w;img.height=h;img.channels=3;img.data=(unsigned char*)calloc(w*h*3,1);return img;}
void sauvegarder_image(const char *c,Image img){stbi_write_png(c,img.width,img.height,3,img.data,img.width*3);printf("  -> %s\n",c);}
void liberer_image(Image *img){free(img->data);img->data=NULL;}

static const float NOYAU[5][5] = {
    { 1,  4,  6,  4, 1},
    { 4, 16, 24, 16, 4},
    { 6, 24, 36, 24, 6},
    { 4, 16, 24, 16, 4},
    { 1,  4,  6,  4, 1}
};

/* ----------------------------------------------------------------
 *  TODO : Implémentez filtre_flou() avec schedule(dynamic)
 *
 *  Pour chaque pixel (x, y) :
 *  - Parcourir les voisins de -2 à +2 dans chaque direction
 *  - Multiplier par le coefficient NOYAU[ky+2][kx+2]
 *  - Diviser par 256
 *  - IMPORTANT : clamper les bords (si ny < 0 → ny = 0, etc.)
 *
 *  #pragma omp parallel for num_threads(nb_threads) schedule(dynamic)
 * ---------------------------------------------------------------- */
void filtre_flou_static(Image src, Image dst, int nb_threads) {
    int W = src.width, H = src.height;

    #pragma omp parallel for num_threads(nb_threads) schedule(static)
    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {

            float r = 0, g = 0, b = 0;

            for (int ky = -2; ky <= 2; ky++)
            for (int kx = -2; kx <= 2; kx++) {

                int ny = y + ky, nx = x + kx;

                if (ny < 0) ny = 0;
                if (ny >= H) ny = H - 1;
                if (nx < 0) nx = 0;
                if (nx >= W) nx = W - 1;

                float w = NOYAU[ky + 2][kx + 2];
                int idx = (ny * W + nx) * 3;

                r += w * src.data[idx];
                g += w * src.data[idx + 1];
                b += w * src.data[idx + 2];
            }

            int o = (y * W + x) * 3;
            dst.data[o] = r / 256.0f;
            dst.data[o+1] = g / 256.0f;
            dst.data[o+2] = b / 256.0f;
        }
    }
}
void filtre_flou_dynamic(Image src, Image dst, int nb_threads) {
    int W = src.width, H = src.height;

    #pragma omp parallel for num_threads(nb_threads) schedule(dynamic)
    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {

            float r = 0, g = 0, b = 0;

            for (int ky = -2; ky <= 2; ky++)
            for (int kx = -2; kx <= 2; kx++) {

                int ny = y + ky, nx = x + kx;

                if (ny < 0) ny = 0;
                if (ny >= H) ny = H - 1;
                if (nx < 0) nx = 0;
                if (nx >= W) nx = W - 1;

                float w = NOYAU[ky + 2][kx + 2];
                int idx = (ny * W + nx) * 3;

                r += w * src.data[idx];
                g += w * src.data[idx + 1];
                b += w * src.data[idx + 2];
            }

            int o = (y * W + x) * 3;
            dst.data[o] = r / 256.0f;
            dst.data[o+1] = g / 256.0f;
            dst.data[o+2] = b / 256.0f;
        }
    }
}
void filtre_flou_guided(Image src, Image dst, int nb_threads) {
    int W = src.width, H = src.height;

    #pragma omp parallel for num_threads(nb_threads) schedule(guided)
    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {

            float r = 0, g = 0, b = 0;

            for (int ky = -2; ky <= 2; ky++)
            for (int kx = -2; kx <= 2; kx++) {

                int ny = y + ky, nx = x + kx;

                if (ny < 0) ny = 0;
                if (ny >= H) ny = H - 1;
                if (nx < 0) nx = 0;
                if (nx >= W) nx = W - 1;

                float w = NOYAU[ky + 2][kx + 2];
                int idx = (ny * W + nx) * 3;

                r += w * src.data[idx];
                g += w * src.data[idx + 1];
                b += w * src.data[idx + 2];
            }

            int o = (y * W + x) * 3;
            dst.data[o] = r / 256.0f;
            dst.data[o+1] = g / 256.0f;
            dst.data[o+2] = b / 256.0f;
        }
    }
}

/* ----------------------------------------------------------------
 *  TODO : Complétez comparer_schedules()
 *  Mesurez le temps du flou avec static, dynamic et guided
 *  sur 8 threads. Vous devrez créer 3 versions du pragma.
 * ---------------------------------------------------------------- */
void comparer_schedules(Image src) {
    printf("\n--- Comparaison scheduling (8 threads) ---\n");

    double d, t;

    Image dst1 = creer_image(src.width, src.height);
    Image dst2 = creer_image(src.width, src.height);
    Image dst3 = creer_image(src.width, src.height);

    d = omp_get_wtime();
    filtre_flou_static(src, dst1, 8);
    t = (omp_get_wtime() - d) * 1000.0;
    printf("static   %.2f ms\n", t);

    d = omp_get_wtime();
    filtre_flou_dynamic(src, dst2, 8);
    t = (omp_get_wtime() - d) * 1000.0;
    printf("dynamic  %.2f ms\n", t);

    d = omp_get_wtime();
    filtre_flou_guided(src, dst3, 8);
    t = (omp_get_wtime() - d) * 1000.0;
    printf("guided   %.2f ms\n", t);

    liberer_image(&dst1);
    liberer_image(&dst2);
    liberer_image(&dst3);
}
int main(int argc, char *argv[]) {
    const char *chemin = (argc > 1) ? argv[1] : "image_test.jpg";
    printf("================================================\n");
    printf("  Exercice 3 — Flou gaussien\n");
    printf("  Threads CPU : %d\n", omp_get_max_threads());
    printf("================================================\n\n");

    Image src = charger_image(chemin);

   printf("Application du flou (8 threads)...\n");
   double d = omp_get_wtime();

   Image dst = creer_image(src.width, src.height);
   filtre_flou_static(src, dst, 8);

   printf("Temps : %.2f ms\n", (omp_get_wtime()-d)*1000.0);
   sauvegarder_image("ex3_output_flou.png", dst);

   liberer_image(&dst);

   comparer_schedules(src);
   return 0;
}
