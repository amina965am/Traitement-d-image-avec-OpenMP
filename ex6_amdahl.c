/*
 * ================================================================
 *  TP OpenMP — Exercice 6 : Loi d'Amdahl et analyse
 * ================================================================
 *  Compilation :
 *    gcc -fopenmp -O2 ex6_amdahl.c -o ex6 -lm && ./ex6 image_test.jpg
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
void liberer_image(Image *img){free(img->data);img->data=NULL;}

static const float NOYAU[5][5]={{1,4,6,4,1},{4,16,24,16,4},{6,24,36,24,6},{4,16,24,16,4},{1,4,6,4,1}};

/* Flou gaussien fourni — NE PAS MODIFIER */
void filtre_flou(Image src, Image dst, int nb_threads) {
    int W=src.width, H=src.height;
    #pragma omp parallel for num_threads(nb_threads) schedule(static)
    for(int y=0;y<H;y++) for(int x=0;x<W;x++){
        float r=0,g=0,b=0;
        for(int ky=-2;ky<=2;ky++) for(int kx=-2;kx<=2;kx++){
            int ny=y+ky,nx=x+kx;
            if(ny<0)ny=0;if(ny>=H)ny=H-1;if(nx<0)nx=0;if(nx>=W)nx=W-1;
            float w=NOYAU[ky+2][kx+2];int idx=(ny*W+nx)*3;
            r+=w*src.data[idx];g+=w*src.data[idx+1];b+=w*src.data[idx+2];
        }
        int o=(y*W+x)*3;
        dst.data[o]=(unsigned char)(r/256);dst.data[o+1]=(unsigned char)(g/256);dst.data[o+2]=(unsigned char)(b/256);
    }
}

/* ----------------------------------------------------------------
 *  TODO : Complétez mesurer_et_analyser()
 *
 *  1. Mesurez le temps du flou gaussien avec 1, 2, 4 et 8 threads
 *     (faites la moyenne sur 3 runs pour plus de fiabilité)
 *
 *  2. Calculez le speedup mesuré = t_1_thread / t_N_threads
 *
 *  3. Calculez le speedup théorique selon la loi d'Amdahl :
 *          S(N) = 1 / (s + (1-s)/N)
 *     Utilisez s = 0.10 (10% de partie séquentielle)
 *     Ajustez s pour coller à vos mesures réelles.
 *
 *  4. Comparez speedup mesuré vs théorique
 * ---------------------------------------------------------------- */
void mesurer_et_analyser(Image src) {
    printf("\n--- Mesures (moyenne 3 runs) ---\n");
    Image dst = creer_image(src.width, src.height);

    int threads[] = {1, 2, 4, 8};
    double temps[4];
    int NB_RUNS = 3;

    /* TODO : mesurez le temps moyen pour chaque nombre de threads */
    for (int i = 0; i < 4; i++) {
        double total = 0;
        for (int r = 0; r < NB_RUNS; r++) {
            double d = omp_get_wtime();
            filtre_flou(src, dst, threads[i]);
            total += (omp_get_wtime() - d) * 1000.0;
        }
        temps[i] = total / NB_RUNS;
    }

    printf("\n--- Speedup mesure vs Loi d'Amdahl ---\n");
    printf("  %-8s  %-12s  %-14s  %-14s  %-8s\n",
           "Threads", "Temps (ms)", "Speedup mesure", "Speedup Amdahl", "Ecart");
    printf("  %-8s  %-12s  %-14s  %-14s  %-8s\n",
           "-------", "----------", "--------------", "--------------", "-----");

    double s = 0.10; /* TODO : ajustez cette valeur */

    for (int i = 0; i < 4; i++) {
        double sp_mesure  = temps[0] / temps[i];
        double N          = threads[i];
        double sp_amdahl  = 1.0 / (s + (1.0 - s) / N); /* TODO : formule Amdahl */
        double ecart      = fabs(sp_mesure - sp_amdahl) / sp_amdahl * 100.0;

        printf("  %-8d  %-12.2f  %-14.2f  %-14.2f  %-8.1f%%\n",
               threads[i], temps[i], sp_mesure, sp_amdahl, ecart);
    }

    /* ----------------------------------------------------------------
     *  TODO : Questions à répondre dans votre rapport
     *
     *  Q6.1 : Quelle est la fraction séquentielle s de votre programme ?
     *         (ajustez s jusqu'à ce que Amdahl corresponde à vos mesures)
     *
     *  Q6.2 : Quel serait le speedup maximum théorique (N → infini) ?
     *         Formule : S_max = 1 / s
     *
     *  Q6.3 : Citez 2 raisons qui expliquent l'écart entre
     *         speedup mesuré et speedup théorique.
     * ---------------------------------------------------------------- */
    printf("\n  Speedup max theorique (N->inf) = 1/s = %.2f\n", 1.0/s);

    liberer_image(&dst);
}

int main(int argc, char *argv[]) {
    const char *chemin = (argc > 1) ? argv[1] : "image_test.jpg";
    printf("================================================\n");
    printf("  Exercice 6 — Loi d'Amdahl et analyse\n");
    printf("  Threads CPU : %d\n", omp_get_max_threads());
    printf("================================================\n");

    Image src = charger_image(chemin);
    mesurer_et_analyser(src);
    liberer_image(&src);
    return 0;
}

