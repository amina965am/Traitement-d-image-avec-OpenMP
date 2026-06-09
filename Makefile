# Makefile — TP OpenMP Traitement d'Image
CC      = gcc
FLAGS   = -fopenmp -O2 -lm
IMAGE   = image_test.jpg

all: ex1 ex2 ex3 ex4 ex5 ex6

ex1: ex1_hello_openmp.c
	$(CC) $(FLAGS) ex1_hello_openmp.c -o ex1

ex2: ex2_niveaux_de_gris.c
	$(CC) $(FLAGS) ex2_niveaux_de_gris.c -o ex2

ex3: ex3_flou_gaussien.c
	$(CC) $(FLAGS) ex3_flou_gaussien.c -o ex3

ex4: ex4_sobel.c
	$(CC) $(FLAGS) ex4_sobel.c -o ex4

ex5: ex5_histogramme.c
	$(CC) $(FLAGS) ex5_histogramme.c -o ex5

ex6: ex6_amdahl.c
	$(CC) $(FLAGS) ex6_amdahl.c -o ex6

run: all
	./ex1
	./ex2 $(IMAGE)
	./ex3 $(IMAGE)
	./ex4 $(IMAGE)
	./ex5 $(IMAGE)
	./ex6 $(IMAGE)

clean:
	rm -f ex1 ex2 ex3 ex4 ex5 ex6 *.png
