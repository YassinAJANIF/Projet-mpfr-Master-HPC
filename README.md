# Solveur du Gradient Conjugué – Projet d'optimisation de code

## Description

Ce projet a été réalisé dans le cadre d'un projet étudiant portant sur **l'analyse et l'optimisation des performances d'un code scientifique**.

Le programme implémente en langage C la méthode du **Gradient Conjugué (Conjugate Gradient, CG)** afin de résoudre un système linéaire :

\[
Ax = b
\]

où :

- `A` est une matrice carrée ;
- `b` est le vecteur du second membre ;
- `x` est le vecteur solution.

La méthode du gradient conjugué est une méthode itérative utilisée pour résoudre des systèmes linéaires, notamment lorsque la matrice est symétrique définie positive.

L'objectif principal de ce projet est d'étudier les performances de l'implémentation initiale et d'appliquer différentes techniques d'optimisation afin de réduire le temps d'exécution et d'améliorer les performances du code.

## Principales opérations

L'implémentation contient plusieurs opérations d'algèbre linéaire :

- produit scalaire entre deux vecteurs ;
- multiplication d'un vecteur par un scalaire ;
- addition de deux vecteurs ;
- soustraction de deux vecteurs ;
- produit matrice-vecteur ;
- copie et mise à jour des vecteurs.

Ces différentes opérations sont utilisées au cours des itérations de la méthode du gradient conjugué.

## Algorithme du Gradient Conjugué

Le programme commence avec une solution initiale :

\[
x_0 = 0
\]

Le résidu initial est alors :

\[
r_0 = b
\]

À chaque itération, le programme calcule successivement la direction de recherche, le produit matrice-vecteur, le pas de mise à jour de la solution et le nouveau résidu.

Les principales opérations sont :

\[
\beta_k =
\frac{r_{k-1}^T r_{k-1}}
     {r_{k-2}^T r_{k-2}}
\]

\[
p_k = r_{k-1} + \beta_k p_{k-1}
\]

\[
s_k = A p_k
\]

\[
\alpha_k =
\frac{r_{k-1}^T r_{k-1}}
     {p_k^T s_k}
\]

\[
x_k = x_{k-1} + \alpha_k p_k
\]

\[
r_k = r_{k-1} - \alpha_k s_k
\]

Les itérations s'arrêtent lorsque le critère de tolérance est satisfait ou lorsque le nombre maximal d'itérations est atteint.

## Compilation

Le programme peut être compilé avec GCC :

```bash
gcc -O2 -o conjugate_gradient conjugate_gradient.c -lm
```

Pour compiler sans optimisation :

```bash
gcc -O0 -o conjugate_gradient conjugate_gradient.c -lm
```

Il est également possible de comparer différents niveaux d'optimisation du compilateur :

```bash
-O0
-O1
-O2
-O3
```

afin d'étudier leur impact sur les performances du programme.

## Utilisation

Le programme s'exécute de la manière suivante :

```bash
./conjugate_gradient [ordre] [tolérance] [nombre_max_iterations]
```

Un argument optionnel `n` permet de ne pas afficher le vecteur solution :

```bash
./conjugate_gradient [ordre] [tolérance] [nombre_max_iterations] n
```

Par exemple :

```bash
./conjugate_gradient 1000 1e-10 10000 n
```

avec :

- `1000` : dimension de la matrice ;
- `1e-10` : tolérance utilisée pour le critère de convergence ;
- `10000` : nombre maximal d'itérations ;
- `n` : désactive l'affichage du vecteur solution.

## Données d'entrée

La matrice `A` et le vecteur `b` sont lus depuis l'entrée standard.

Les données doivent contenir :

1. les `N × N` éléments de la matrice `A` ;
2. les `N` éléments du vecteur `b`.

Il est par exemple possible d'utiliser un fichier d'entrée :

```bash
./conjugate_gradient 1000 1e-10 10000 n < input.txt
```

## Optimisation des performances

L'objectif du projet est d'étudier différentes techniques permettant d'améliorer les performances du code.

Plusieurs optimisations peuvent notamment être étudiées :

- réduction des accès inutiles à la mémoire ;
- réduction des copies de vecteurs ;
- rotation des variables ;
- optimisation des boucles ;
- amélioration de la localité des données ;
- optimisation par le compilateur ;
- vectorisation ;
- parallélisation ;
- optimisation du produit matrice-vecteur.

Le produit matrice-vecteur

\[
s = Ap
\]

constitue notamment une opération importante du programme et peut représenter une partie significative du coût de calcul.

## Analyse des performances

Les performances du programme peuvent être étudiées à l'aide d'outils de profiling et d'analyse de performance.

Plusieurs métriques peuvent être analysées :

- temps d'exécution ;
- utilisation du CPU ;
- accès mémoire ;
- défauts de cache ;
- instructions par cycle (IPC) ;
- opérations en virgule flottante ;
- bande passante mémoire ;
- efficacité de la vectorisation.

L'objectif est d'identifier les principales parties du programme qui limitent les performances avant d'appliquer les différentes optimisations.

## Étapes du projet

Le projet suit principalement les étapes suivantes :

1. Analyse de l'implémentation initiale.
2. Mesure des performances.
3. Identification des principales parties coûteuses du programme.
4. Application de différentes techniques d'optimisation.
5. Comparaison entre la version initiale et la version optimisée.
6. Évaluation du gain de performance obtenu.

## Technologies utilisées

- **Langage :** C
- **Méthode numérique :** Gradient Conjugué (CG)
- **Domaine :** Calcul scientifique
- **Algèbre linéaire numérique**
- **Calcul haute performance (HPC)**
- **Analyse et optimisation des performances**
