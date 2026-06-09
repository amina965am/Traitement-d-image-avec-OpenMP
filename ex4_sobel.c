/*
 * ================================================================
 *  TP OpenMP — Exercice 4 : Détection de contours (Sobel)
 * ================================================================
 *  Compilation :
 *    gcc -fopenmp -O2 ex4_sobel.c -o ex4 -lm && ./ex4 image_test.jpg
 * ================================================================
 */
#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image.h"
#include "stb_image_write.h"

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <omp.h>

typedef struct { unsigned char *data; int width, height, channels; } Image;
Image charger_image(const char *c){Image img;img.data=stbi_load(c,&img.width,&img.height,&img.channels,3);img.channels=3;if(!img.data){printf("ERREUR\n");exit(1);}printf("Image : %dx%d\n",img.width,img.height);return img;}
Image creer_image(int w,int h){Image img;img.width=w;img.height=h;img.channels=3;img.data=(unsigned char*)calloc(w*h*3,1);return img;}
void sauvegarder_image(const char *c,Image img){stbi_write_png(c,img.width,img.height,3,img.data,img.width*3);printf("  -> %s\n",c);}
void liberer_image(Image *img){free(img->data);img->data=NULL;}

/* Fonction gris fournie — NE PAS MODIFIER */
void filtre_gris(Image src, Image dst, int nb_threads) {
    int n = src.width * src.height;
    #pragma omp parallel for num_threads(nb_threads) schedule(static)
    for (int i = 0; i < n; i++) {
        unsigned char v = (unsigned char)(
            0.299*src.data[i*3] + 0.587*src.data[i*3+1] + 0.114*src.data[i*3+2]);
        dst.data[i*3]=dst.data[i*3+1]=dst.data[i*3+2]=v;
    }
}

/* ----------------------------------------------------------------
 *  TODO : Implémentez filtre_sobel()
 *
 *  Étape 1 : convertir src en niveaux de gris → image gray
 *            (utilisez filtre_gris() déjà fournie)
 *
 *  Étape 2 : pour chaque pixel (x, y) intérieur (évitez les bords)
 *            calculez Gx et Gy avec les noyaux :
 *
 *    Gx :  -1  0  +1       Gy :  -1  -2  -1
 *          -2  0  +2              0   0   0
 *          -1  0  +1             +1  +2  +1
 *
 *  Étape 3 : magnitude = sqrt(Gx*Gx + Gy*Gy), clampée à 255
 *
 *  Étape 4 : parallélisez avec #pragma omp parallel for schedule(static)
 * ---------------------------------------------------------------- */
void filtre_sobel(Image src, Image dst, int nb_threads) {
    Image gray = creer_image(src.width, src.height);
    filtre_gris(src, gray, nb_threads);

    int W = src.width, H = src.height;

    #pragma omp parallel for num_threads(nb_threads) schedule(static)
    for (int y = 1; y < H - 1; y++) {
        for (int x = 1; x < W - 1; x++) {

            int idx = (y * W + x) * 3;

            // Sobel Gx
            int gx =
                -1 * gray.data[((y-1)*W + (x-1))*3] + 0 * gray.data[((y-1)*W + x)*3] + 1 * gray.data[((y-1)*W + (x+1))*3]
              + -2 * gray.data[((y)*W   + (x-1))*3] + 0 * gray.data[((y)*W   + x)*3] + 2 * gray.data[((y)*W   + (x+1))*3]
              + -1 * gray.data[((y+1)*W + (x-1))*3] + 0 * gray.data[((y+1)*W + x)*3] + 1 * gray.data[((y+1)*W + (x+1))*3];

            // Sobel Gy
            int gy =
                -1 * gray.data[((y-1)*W + (x-1))*3] + -2 * gray.data[((y-1)*W + x)*3] + -1 * gray.data[((y-1)*W + (x+1))*3]
              +  0 * gray.data[((y)*W   + (x-1))*3] +  0 * gray.data[((y)*W   + x)*3] +  0 * gray.data[((y)*W   + (x+1))*3]
              +  1 * gray.data[((y+1)*W + (x-1))*3] +  2 * gray.data[((y+1)*W + x)*3] +  1 * gray.data[((y+1)*W + (x+1))*3];

            // magnitude
            int mag = (int)sqrt(gx * gx + gy * gy);

            // clamp
            if (mag > 255) mag = 255;

            dst.data[idx + 0] = (unsigned char)mag;
            dst.data[idx + 1] = (unsigned char)mag;
            dst.data[idx + 2] = (unsigned char)mag;
        }
    }

    liberer_image(&gray);
}
int main(int argc, char *argv[]) {
    const char *chemin = (argc > 1) ? argv[1] : "image_test.jpg";
    printf("================================================\n");
    printf("  Exercice 4 — Filtre Sobel (contours)\n");
    printf("  Threads CPU : %d\n", omp_get_max_threads());
    printf("================================================\n\n");

    Image src = charger_image(chemin);
    Image dst = creer_image(src.width, src.height);

    printf("Application du filtre Sobel (8 threads)...\n");
    double d = omp_get_wtime();
    filtre_sobel(src, dst, 8);
    printf("Temps : %.2f ms\n", (omp_get_wtime()-d)*1000.0);
    sauvegarder_image("ex4_output_sobel.png", dst);

    printf("\nOuvrez ex4_output_sobel.png et observez les contours detectes.\n");

    liberer_image(&src); liberer_image(&dst);
    return 0;
}
