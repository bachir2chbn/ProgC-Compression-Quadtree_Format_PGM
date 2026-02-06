# Compression / Decompression d'Images PGM par Quadtree

**Auteur** : CHIBANE Boualem ([bachir2chbn](https://github.com/bachir2chbn))
**Version** : 1.0
**Date** : 2024
**Langage** : C (standard C99)

---

## Description

Ce projet implemente un systeme de **compression** et **decompression** d'images en niveaux de gris au format **PGM** (Portable Gray Map, format P5 binaire). La compression repose sur une structure de donnees **Quadtree** qui decompose l'image en blocs carres et fusionne les blocs uniformes pour reduire la taille des donnees. Le resultat est stocke dans un format proprietaire appele **QTC**.

Le programme supporte :
- **Compression sans perte** (alpha = 0) : seuls les blocs strictement uniformes sont fusionnes.
- **Compression avec perte** (alpha > 0) : un filtrage par variance permet de fusionner des blocs quasi-uniformes selon un seuil ajustable, offrant un meilleur taux de compression au prix d'une legere perte de qualite.
- **Grille de segmentation** : visualisation des blocs uniformes detectes lors de la decompression.

---

## Architecture du Projet

```
L3-2024.ProgC_CHIBANE/
|
|-- include/                  # Fichiers d'en-tete (.h)
|   |-- pgm.h                # Structure PGMImage + fonctions PGM
|   |-- quadtree.h            # Structures Node/Quadtree + fonctions quadtree
|   |-- compression.h         # Prototype de la fonction d'encodage
|   |-- decompression.h       # Prototype de la fonction de decodage
|   |-- file_utile.h          # Fonctions utilitaires lecture/ecriture de bits
|
|-- src/                      # Fichiers source (.c)
|   |-- main.c                # Point d'entree, analyse des arguments CLI
|   |-- pgm.c                 # Lecture/ecriture PGM, calculs profondeur/noeuds
|   |-- quadtree.c            # Construction et reconstruction du quadtree
|   |-- compression.c         # Encodage PGM -> QTC (+ filtrage par variance)
|   |-- decompression.c       # Decodage QTC -> PGM (+ grille segmentation)
|   |-- file_utile.c          # Ecriture/lecture de bits dans les fichiers
|
|-- obj/                      # Fichiers objets (.o) generes a la compilation
|-- makefile                  # Regles de compilation
|-- README.md                 # Ce fichier
```

---

## Structures de Donnees

### `PGMImage` (pgm.h)

Represente une image PGM chargee en memoire.

| Champ       | Type             | Description                          |
|-------------|------------------|--------------------------------------|
| `width`     | `int`            | Largeur de l'image en pixels         |
| `height`    | `int`            | Hauteur de l'image en pixels         |
| `max_gray`  | `int`            | Niveau de gris maximal (255)         |
| `pixmap`    | `unsigned char*` | Tableau 1D des pixels de l'image     |

### `Node` (quadtree.h)

Represente un noeud du quadtree.

| Champ      | Type            | Description                                         |
|------------|-----------------|-----------------------------------------------------|
| `m`        | `unsigned char` | Moyenne des pixels du bloc                          |
| `e`        | `unsigned int`  | Erreur de quantification (reste modulo 4)           |
| `u`        | `unsigned int`  | Uniformite (1 = bloc uniforme, 0 = non uniforme)    |
| `feuille`  | `int`           | Indicateur de feuille (1 = feuille, 0 = noeud interne) |
| `variance` | `double`        | Variance du bloc (utilisee pour le filtrage)        |

### `Quadtree` (quadtree.h)

Represente l'arbre quaternaire complet.

| Champ   | Type    | Description                                   |
|---------|---------|-----------------------------------------------|
| `nodes` | `Node*` | Tableau de noeuds stockes en representation implicite |
| `size`  | `int`   | Nombre total de noeuds dans l'arbre           |
| `depth` | `int`   | Profondeur de l'arbre (= log2 de la taille de l'image) |

Le quadtree est stocke sous forme de **tableau implicite** : pour un noeud d'indice `i`, ses 4 fils sont aux indices `4*i+1`, `4*i+2`, `4*i+3` et `4*i+4`.

---

## Description des Modules et Fonctions

### Module `pgm` (pgm.h / pgm.c)

Gestion des fichiers image au format PGM (P5 binaire).

| Fonction                | Description                                                        |
|-------------------------|--------------------------------------------------------------------|
| `readPGM(filename)`     | Lit un fichier PGM et retourne un `PGMImage*` contenant les pixels |
| `write_pgm_binary(filename, pixmap, width, height)` | Ecrit un tableau de pixels dans un fichier PGM binaire |
| `calculate_depth(size)` | Calcule la profondeur du quadtree a partir de la taille de l'image (log2) |
| `calculate_total_nodes(image_size)` | Calcule le nombre total de noeuds : `(4^(depth+1) - 1) / 3` |

### Module `quadtree` (quadtree.h / quadtree.c)

Construction et manipulation de la structure Quadtree.

| Fonction                | Description                                                        |
|-------------------------|--------------------------------------------------------------------|
| `build_quadtree(image)` | Construit un quadtree complet a partir d'une `PGMImage` (appelle `build_quadtree_suffix`) |
| `build_quadtree_suffix(quadtree, pixmap, x, y, size, width, index)` | Construction recursive en parcours **suffixe** (postfixe) : traite les fils avant le parent |
| `reconstruct_pixmap(tree, pixmap, width, nodeIndex, startX, startY, size)` | Reconstruit l'image pixel par pixel a partir du quadtree |
| `get_parent_index(node_index)` | Retourne l'indice du parent : `(index - 1) / 4` |
| `is_fourth_child(index)` | Verifie si un noeud est le 4e fils (index % 4 == 0) |

**Parcours suffixe** : l'algorithme descend d'abord recursivement dans les 4 sous-blocs (Haut-Gauche, Haut-Droit, Bas-Gauche, Bas-Droit), puis calcule la moyenne et l'uniformite du noeud parent a partir des resultats de ses fils.

### Module `compression` (compression.h / compression.c)

Encodage d'une image PGM en fichier compresse QTC.

| Fonction                | Description                                                        |
|-------------------------|--------------------------------------------------------------------|
| `encode_pgm_to_qtc(input_file, output_file, alpha)` | **Fonction principale** : lit le PGM, construit le quadtree, applique le filtrage si alpha > 0, ecrit le QTC |
| `write_header(file, date_buffer)` | Ecrit l'en-tete du fichier QTC (identifiant Q1, date, taux de compression) |
| `update_compression_rate(file, date_buffer, rate)` | Met a jour le taux de compression dans l'en-tete apres l'ecriture |
| `write_quadtree_compressed(filename, quadtree, taille)` | Parcourt le quadtree et ecrit les donnees compressees en binaire (bits) |
| `calculate_variance(nodes, index)` | Calcule la variance d'un noeud a partir des variances et moyennes de ses fils |
| `calculate_medvar_maxvar(quadtree)` | Calcule sigma = medvar / maxvar sur tous les noeuds internes (seuil de filtrage) |
| `filtrage(nodes, index, sigma, alpha)` | Filtrage recursif : declare un noeud uniforme si tous ses fils sont uniformes et variance < sigma |
| `filtrage_quadtree(nodes, indice, sigma, alpha)` | Lance le filtrage depuis la racine (indice 0) |

**Algorithme de compression** :
1. Lecture de l'image PGM (`readPGM`)
2. Construction du quadtree (`build_quadtree`)
3. Si `alpha > 0` : calcul de sigma et filtrage par variance (`filtrage_quadtree`)
4. Ecriture binaire du quadtree dans le fichier QTC (`write_quadtree_compressed`)
5. Calcul et mise a jour du taux de compression dans l'en-tete

### Module `decompression` (decompression.h / decompression.c)

Decodage d'un fichier QTC en image PGM.

| Fonction                | Description                                                        |
|-------------------------|--------------------------------------------------------------------|
| `decode_qtc_to_pgm(input_file, output_file, display_grid)` | **Fonction principale** : lit le QTC, reconstruit le quadtree, genere le PGM et optionnellement la grille |
| `read_header(file, identifier, metadata)` | Lit l'en-tete du fichier QTC (identifiant, date, taux de compression) |
| `is_leaf(index, total_nodes, depth)` | Determine si un noeud est une feuille (dernier niveau de l'arbre) |
| `rebuild_quadtree(quadtree, file, bit_buffer, buffer_count)` | Reconstruit tous les noeuds du quadtree a partir des bits lus dans le fichier |
| `decode_qtc(filename)` | Lit un fichier QTC complet et retourne un `Quadtree*` reconstruit |
| `draw_segmentation_grid(quadtree, pixmap, width, nodeIndex, startX, startY, size)` | Dessine les contours (en noir) des blocs uniformes sur l'image |

**Algorithme de decompression** :
1. Lecture de l'en-tete QTC (`read_header`)
2. Lecture de la profondeur et allocation du quadtree
3. Reconstruction des noeuds a partir des bits (`rebuild_quadtree`)
4. Reconstruction de l'image pixel par pixel (`reconstruct_pixmap`)
5. (Optionnel) Generation de la grille de segmentation (`draw_segmentation_grid`)

### Module `file_utile` (file_utile.h / file_utile.c)

Fonctions utilitaires pour la lecture/ecriture de bits dans les fichiers binaires.

| Fonction                | Description                                                        |
|-------------------------|--------------------------------------------------------------------|
| `write_bits(file, bits, bit_count, bit_buffer, buffer_count)` | Ecrit `bit_count` bits dans le fichier via un buffer de 8 bits |
| `read_bits(file, bit_count, buffer, buffer_count)` | Lit `bit_count` bits depuis le fichier via un buffer de 8 bits |

Ces fonctions gerent l'alignement des bits sur les octets grace a un buffer intermediaire.

---

## Format du Fichier QTC

Le fichier compresse QTC est structure comme suit :

```
Q1                              <- Identifiant du format (texte)
# Mon Jan 01 12:00:00 2024      <- Date de creation (texte)
# compression rate 012.345%     <- Taux de compression (texte)
[profondeur sur 8 bits]         <- Debut des donnees binaires
[donnees du quadtree en bits]   <- Noeuds compresses
```

Pour chaque noeud non-feuille :
- **Moyenne** (`m`) : 8 bits (sauf pour le 4e fils, calcule par interpolation)
- **Erreur** (`e`) : 2 bits
- **Uniformite** (`u`) : 1 bit (ecrit seulement si `e == 0`)

Les noeuds dont le parent est uniforme sont omis (herites du parent).

---

## Compilation et Execution

### Prerequis

- Compilateur GCC
- Bibliothèque standard C (math.h avec `-lm`)

### Compilation

```bash
make
```

Les fichiers objets sont generes dans `obj/` et l'executable `prog` est cree a la racine.

### Nettoyage

```bash
make clean
```

### Options de la Ligne de Commande

```
Usage: prog [options]

Options:
  -c                Mode compression (encodeur PGM -> QTC)
  -u                Mode decompression (decodeur QTC -> PGM)
  -i <fichier>      Fichier d'entree (obligatoire)
  -o <fichier>      Fichier de sortie (par defaut: out.qtc ou out.pgm)
  -a <alpha>        Seuil de filtrage pour la compression avec perte (defaut: 0.0)
  -g                Generer la grille de segmentation (mode decompression)
  -h                Afficher l'aide
```

### Exemples d'Utilisation

**Compression sans perte :**
```bash
./prog -c -i PGM/boat.512.pgm -o QTC/boat.512.qtc
```

**Compression avec perte (alpha = 1.5) :**
```bash
./prog -c -a 1.5 -i PGM/boat.512.pgm -o QTC/boat.512.qtc
```

**Decompression :**
```bash
./prog -u -i QTC/boat.512.qtc -o PGM/boat_decompressed.pgm
```

**Decompression avec grille de segmentation :**
```bash
./prog -u -g -i QTC/boat.512.qtc -o PGM/boat_decompressed.pgm
```
Cette commande genere aussi un fichier `PGM/boat_decompressed_g.pgm` contenant la grille de segmentation.

---

## Contraintes

- Les images PGM doivent etre au format **P5** (binaire) avec un niveau de gris maximal de **255**.
- La taille de l'image (largeur et hauteur) doit etre une **puissance de 2** (ex: 64, 128, 256, 512, 1024, 2048).
- L'image doit etre **carree** (largeur = hauteur).

---

## Auteur

Ce projet a ete realise par **CHIBANE Boualem** dans le cadre du module de Programmation C en L3 Informatique.
