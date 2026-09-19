# Gradient conjugué avec MPFR

Ce programme implémente en langage C la méthode du **gradient conjugué** pour résoudre un système linéaire :

\[
Ax = b
\]

Le code utilise la bibliothèque **MPFR (Multiple Precision Floating-Point Reliable Library)** pour effectuer les opérations arithmétiques en virgule flottante.

MPFR permet de contrôler la précision des calculs ainsi que leur mode d'arrondi. Dans ce programme, la précision par défaut est fixée à **53 bits**, ce qui correspond à la précision de la mantisse d'un nombre en double précision IEEE 754.

Le programme implémente avec MPFR les principales opérations nécessaires au gradient conjugué :

- produit scalaire ;
- multiplication d'un vecteur par un scalaire ;
- addition et soustraction de vecteurs ;
- produit matrice-vecteur ;
- mise à jour des vecteurs.

Le programme résout ici un système de taille 3 × 3 et affiche la solution obtenue ainsi que le nombre d'itérations effectuées.

## Compilation

La bibliothèque MPFR doit être installée sur le système.

Le programme peut être compilé avec :

```bash
gcc gradient_mpfr.c -o gradient_mpfr -lmpfr -lgmp -lm
