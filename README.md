# Jeu du Serpent (Snake) — Projet PP2

Jeu du serpent jouable dans le terminal, écrit en C, conforme au cahier des charges PP2.
Version simple et robuste : la priorité est la propreté du code et la gestion de la mémoire.

## Compilation et lancement

Le projet utilise un `Makefile`.

```bash
make        # compile et crée l'exécutable "snake"
./snake     # lance le jeu
make clean  # supprime les fichiers objets (.o) et l'exécutable
```

La compilation se fait avec `-Wall -Wextra` et ne produit **aucun warning**.

> Note : sous Windows, compiler avec MinGW (`mingw32-make`). Le code est portable
> (clavier géré via `conio.h` sous Windows, `termios` sous Linux/Mac).

## Règles du jeu

- Vous dirigez un serpent qui se déplace en continu dans le terrain.
- Mangez les pommes (`*`) : chaque pomme rapporte 10 points et allonge le serpent.
- **Défaite** : si le serpent touche un mur (`#`) ou son propre corps.
- **Victoire** : si le serpent atteint la longueur cible (30 segments).
- À la fin, si vous faites un bon score, vous entrez dans le tableau des records.

### Commandes

| Touche | Action |
|--------|--------|
| Flèches directionnelles ou `Z` `Q` `S` `D` | Déplacer le serpent |
| `p` | Sauvegarder la partie et quitter |
| `Échap` | Quitter la partie (sans sauvegarder) |

Légende de l'affichage : `O` = tête, `o` = corps, `*` = pomme, `#` = mur.

## Menu principal

1. **Jouer** : démarre une nouvelle partie.
2. **Charger une partie** : reprend la dernière partie sauvegardée (`p` en jeu).
3. **Meilleurs scores** : affiche le top 5 des scores.
4. **Quitter**.

## Architecture

Le code est découpé en modules (`src/*.c` + `include/*.h`), compilés séparément.

| Module | Rôle |
|--------|------|
| `main.c` | Point d'entrée, gère le menu principal |
| `menu.c` / `menu.h` | Affichage du menu et des scores |
| `game.c` / `game.h` | Boucle de jeu, collisions, victoire/défaite |
| `snake.c` / `snake.h` | **Liste doublement chaînée** du corps du serpent |
| `queue.c` / `queue.h` | **File (FIFO)** des touches clavier |
| `files.c` / `files.h` | Sauvegarde/chargement + meilleurs scores |
| `input.c` / `input.h` | Couche clavier/affichage portable (Linux/Windows) |

### Choix des structures de données

**Liste doublement chaînée** pour le corps du serpent.
À chaque déplacement, on ajoute une nouvelle tête en début de liste et on retire la
queue en fin de liste. Grâce au double chaînage (pointeurs `precedent` et `suivant`)
et aux pointeurs `tete`/`queue` mémorisés, ces deux opérations se font en temps
constant **O(1)**. Le serpent peut grandir indéfiniment sans limite de tableau, car
chaque segment est alloué dynamiquement sur le **tas (heap)** avec `malloc`.

**File (FIFO)** pour les entrées clavier.
Si le joueur appuie sur plusieurs touches très vite pendant un même tour de jeu,
les directions sont mises dans une file et traitées **dans l'ordre d'arrivée**,
ce qui évite de perdre des appuis et donne des contrôles fluides.

### Gestion de la mémoire

- Les segments du serpent et les maillons de la file sont alloués sur le **tas**
  (`malloc`) et systématiquement libérés (`free`) : `serpent_liberer`, `file_vider`.
- L'état du jeu (`Jeu`), les variables locales et le plateau d'affichage sont sur la
  **pile (stack)**.
- Le projet a été testé avec **AddressSanitizer / LeakSanitizer** : aucune fuite
  de mémoire, aucun accès invalide.

### Gestion des fichiers

- `sauvegarde.txt` : sauvegarde et chargement d'une partie en cours.
- `scores.txt` : tableau des 5 meilleurs scores (lecture, tri, écriture).

## Auteur

Projet réalisé dans le cadre du module PP2.
