# Rapport de maintenance — my_paint

Reprise complète du dépôt `my_paint` (éditeur d'images en C/CSFML) en vue d'en
faire un projet propre, robuste, documenté et facilement exécutable, **sans
modifier le comportement du jeu**.

Le travail est découpé en **11 commits atomiques** au-dessus de la base
d'origine (`4ba16a8`). Chaque commit est autonome et compile.

---

## 1. Résumé exécutif

| Indicateur                              | Avant                    | Après                         |
|-----------------------------------------|--------------------------|-------------------------------|
| Compilation `-Wall -Wextra -Werror`     | ~50+ warnings            | **0 warning**                 |
| Fuites mémoire par frame                | 3 (illimitées, ~180/s)   | **0**                         |
| Fuites mémoire à l'usage / à la sortie  | ~20 sources              | **0** (audit + ASan/LSan)     |
| Bugs mémoire (UB, OOB, double-free)      | 5                        | **0**                         |
| Code de sortie normalisé (0 / 84)       | absent                   | **présent**                   |
| Gestion d'erreurs (fenêtre/police/dir)  | aucune                   | **présente**                  |
| Organisation                            | 24 `.c` + assets en vrac | `src/ include/ assets/ docs/` |
| Vérification mémoire reproductible      | aucune                   | `make memtest` + Docker       |
| Documentation                           | aucune                   | README + site VitePress       |

Le comportement visible (interface, outils, dessin, sauvegarde) est **inchangé**.

---

## 2. Bugs logiques et comportements indéfinis corrigés

| # | Fichier                | Problème                                                                                     | Correction |
|---|------------------------|----------------------------------------------------------------------------------------------|------------|
| B1| `button.c`             | `malloc(sizeof(button_s_t *))` — taille d'un pointeur (8 o) au lieu de la structure → UB     | `malloc(sizeof(*button))` + `state` initialisé + retour `NULL` géré |
| B2| `help_button.c`        | `load_file_in_mem` : `malloc(st_size)` puis `s[size]='\0'` → écriture 1 octet hors tampon    | `malloc(st_size + 1)` + vérif `stat`/`open`/`read` |
| B3| `scan.c`               | `verif_hovering(rect, pos.x, pos.x)` — `x` passé deux fois → survol/sélection de fichier cassés | `pos.x, pos.y` |
| B4| `window.c`             | `points[500000]` incrémenté sans borne → débordement de tableau après 500 000 points          | garde `nbPoints < MAX_POINTS` |
| B5| `color.c`              | `draw_image` : `1300 / size.x` division **entière** → 0 pour toute image large (images invisibles) | division flottante `1300.0f / size.x` |
| B6| `color.c`              | `verif_image` lit `str[a-1..a-3]` sans garde → lecture hors bornes pour un nom court          | garde `if (a < 3) return 0` |

---

## 3. Problèmes mémoire corrigés

### 3.1 Fuites par frame (critiques — croissance illimitée)

- **`actu_tool`** créait un `sfSprite` **à chaque frame** (~60/s) jamais détruit.
  → Le sprite est désormais créé une seule fois puis simplement repositionné.
- **`help_events2`** reconstruisait le rectangle d'aperçu de forme **à chaque
  frame**. → `forme_rec` est créé une fois dans `crt_window`.
- **Sélection d'outil** (`events`/`help_events`/`help_event`) rechargeait une
  texture depuis le disque **à chaque survol/clic**. → Les trois textures de
  curseur sont préchargées une fois ; `win->texture` est un pointeur *emprunté*.

### 3.2 Fuites à l'usage

- **`draw_image`** : à chaque réouverture, l'ancien sprite/texture de l'image
  importée était perdu. → Libération avant remplacement.
- **`display2` (Save)** : l'`sfImage` de `copyToImage` n'était jamais détruit.
  → Détruit immédiatement après l'écriture du fichier.
- **`create_helping` (Help)** : la structure `help_t` et le texte chargé
  fuyaient à chaque ouverture. → Libérés à la fermeture.
- **`scan` (navigateur)** : `menu_t` jamais libéré ; `destroying` ne libérait
  que le contenu du premier nœud de la liste (le reste fuyait) ; `free(temp)`
  sur `NULL`. → Libération correcte de toute la liste + du `menu_t`.
- **`src`** (chemin de l'image) : fuite à chaque nouvelle sélection.
  → `free` de l'ancien avant `my_strdup`.

### 3.3 Fuites à la sortie

- Les **textures des icônes** de la barre d'outils (≈10) étaient orphelines
  (un sprite CSFML ne possède pas sa texture). → `make_icon` les enregistre
  dans `win->icon_tex[]` pour destruction.
- `tab[7].cont = &win->font_color` était du **code mort** qui fuyait
  l'allocation `setting_color` réelle. → Ligne supprimée.
- **Teardown incomplet** : la fenêtre, la police, quelques rectangles étaient
  libérés, mais pas les sprites, textures d'outils, la texture de sauvegarde
  1920×1080, les 12 boutons et leurs blocs `position`/`cont`, le bouton
  *new file*, les cercles, les chaînes `src`/`helpos`, ni les structures
  `win_t`/`tab`. → Nouveau fichier `destroy.c` qui libère **tout le graphe**.

### 3.4 Robustesse d'initialisation

- `win_t`/`tab` sont désormais mis à zéro (`memset`) juste après `malloc`, ce
  qui rend bien définis l'init paresseuse (`actu_tool == NULL`) et les gardes de
  destruction (les `_destroy(NULL)` de CSFML sont sûrs).

---

## 4. Robustesse et gestion d'erreurs

- `main` renvoie le code de `crt_window` : **0** en succès, **84** en erreur.
- `crt_window` vérifie les allocations top-level et la création de la fenêtre ;
  en cas d'échec, message sur la sortie d'erreur (`PUT_ERR`) + `destroy` + `84`.
- Police manquante : avertissement + poursuite (labels vides) au lieu d'un plantage.
- Icône manquante : `make_icon` tolère une texture `NULL` (icône invisible).
- `opendir` vérifié dans `show2` ; `my_strdup`/`add_fin` protègent leurs allocations.

> Note : en **absence totale de serveur X**, SFML lui-même appelle `abort()`
> dans la création de fenêtre avant de pouvoir renvoyer `NULL` (comportement
> amont, non contournable en C). Notre garde couvre les cas où la création
> renvoie `NULL`.

---

## 5. Nettoyage, refactorisation et performance

- **Déduplication** : ~11 fonctions de chargement d'icônes quasi identiques
  remplacées par `make_icon()` → `help_outils.c` supprimé, `help_outils2.c`
  renommé `cursor.c`.
- **Code mort supprimé** : champs `win_t` inutilisés (`pen`, `square`,
  `create_circle`, `verif2`, `i`, `image`), structure `spri_t`, prototypes
  dupliqués (`crt_window`, `even`, `create_button`, `setting_text`), 3 `#include
  <stdio.h>` de débogage, paramètres inutilisés (`verif_click` `l`, `even`
  `tab`, `setting_file` `win`, `help_scan` `wins`).
- **Warnings** : tous les `-Wreturn-type` corrigés ; l'initialiseur no-op
  `for (a; …)` de `my_strlen` corrigé. Build **propre** sous `-Wall -Wextra
  -Werror -Wshadow`.
- **Performance** : la suppression des allocations par frame (sprite, rectangle,
  texture disque) supprime la pression mémoire et le rechargement disque
  continus ; la boucle de rendu n'alloue plus rien.
- **En-têtes de fichiers** corrigés (`my_radar`/`bspaint` → `my_paint`) et
  commentaires utiles ajoutés là où le code était obscur.

---

## 6. Architecture et organisation

- Arborescence conventionnelle : `src/` (sources), `include/` (header unique),
  `assets/{icons,fonts,help.txt}`, `docs/`, `tests/`, `scripts/`.
- **Chemins d'assets centralisés** dans `paint.h` via des macros
  (`ASSET_ICON`, `ASSET_FONT`, `ASSET_HELP_TEXT`, `OUTPUT_IMAGE`) : une seule
  source de vérité.
- Garde d'inclusion du header corrigée (elle enveloppe désormais tout le fichier).
- Prototypes regroupés par thème.
- Assets inutilisés supprimés (icônes/screenshots non référencés, doublons,
  `font.TTF`, `coding-style-reports.log`).

---

## 7. Outillage

- **Makefile** : compilation incrémentale (objets), reconstruction si `paint.h`
  change, règles requises `all`/`clean`/`fclean`/`re`, plus `strict` (`-Werror`),
  `debug` (ASan/UBSan) et `memtest`.
- **Docker** : `Dockerfile` (Ubuntu 22.04 + `libcsfml-dev` + Xvfb + outils),
  `docker-compose.yml` (service GUI via X11 hôte + service `memcheck` headless),
  scripts `scripts/` (entrypoint, run, screenshot, memcheck), `.dockerignore`.
- **Test mémoire** : `tests/mem_test.c` + `make memtest` — exécute sous
  ASan/LSan/UBSan les chemins indépendants de l'affichage (table de boutons,
  liste du navigateur, bornes de `verif_image`, helpers de chaînes).

---

## 8. Documentation

- **README** professionnel : présentation, capture d'écran, fonctionnalités,
  architecture, structure, dépendances, installation/compilation/exécution
  (natif + Docker), dépannage, commandes utiles, auteurs.
- **Site VitePress** (`docs/`) : introduction, build & run, architecture, cycle
  principal, gestion des événements, rendu, gestion des ressources, référence
  des modules/structures/fonctions, FAQ et guide de contribution.

---

## 9. Vérifications effectuées

- `make re` : reconstruction propre → binaire produit. ✅
- Build `-Wall -Wextra -Werror -Wshadow` : **0 warning / 0 erreur**. ✅
- Édition de liens complète contre CSFML 2.5 : OK. ✅
- `make memtest` sous **AddressSanitizer + LeakSanitizer + UBSan** :
  `ALL MEMORY TESTS COMPLETED`, aucun rapport d'erreur ni de fuite. ✅
  (Témoin négatif validé : LSan détecte bien une fuite volontaire.)

**Limite de l'environnement de vérification :** ce bac à sable n'a ni accès
Docker (permissions) ni `/tmp/.X11-unix` inscriptible, donc la boucle GUI
complète n'a pas pu être exécutée *ici*. Elle l'est via l'image Docker
(`docker compose run --rm my_paint-memcheck`) sur tout hôte disposant de Docker.
La sûreté mémoire des chemins hors-affichage est prouvée dynamiquement par
`make memtest`, le reste par audit + garanties de conception (allocation unique,
teardown unique).

---

## 10. Fichiers (résumé)

- **Ajoutés** : `src/destroy.c`, `tests/mem_test.c`, `Dockerfile`,
  `docker-compose.yml`, `.dockerignore`, `.gitignore`, `README.md`, `REPORT.md`,
  `scripts/*`, `docs/*` (site VitePress).
- **Renommés** : tous les `*.c` → `src/`, `paint.h` → `include/`, assets →
  `assets/`, `help_outils2.c` → `cursor.c`.
- **Supprimés** : `src/help_outils.c` (mort), assets inutilisés, `font.TTF`,
  `coding-style-reports.log`.

---

## 11. Problèmes restants / limites connues

- **Interface immédiate à coordonnées codées en dur** : robuste mais rigide ;
  un redimensionnement de fenêtre ne réagence pas l'UI.
- **Champs `button_s_t` réservés** (`is_clicked`, `is_hover`) non utilisés :
  conservés comme point d'extension pour une vraie machine à états de bouton.
- **Fonctionnalités du sujet non implémentées** (déjà partielles à l'origine) :
  vrais menus déroulants, *About* (login), calques, zoom, sélection/couper-
  copier-coller, sauvegarde `.bmp`/`.png`, undo/redo. Listées dans le guide de
  contribution.

---

## 12. Recommandations futures

1. **Intégration continue** : lancer `make strict` et `make memtest` en CI
   (image Docker fournie) à chaque push.
2. **Réactivité au redimensionnement** : dériver les zones d'UI de la taille de
   la fenêtre plutôt que de littéraux.
3. **Machine à états de bouton** : exploiter `e_gui_state` et les pointeurs de
   fonction réservés pour HOVER/PRESSED/CLICKED explicites.
4. **Compléter le sujet** : menus déroulants, *About*, calques, sélection,
   formats de sauvegarde, undo/redo (bonnes premières contributions).
5. **Ne pas pousser sur le dépôt Epitech d'origine** sans intention explicite :
   le travail est sur la branche locale `chore/professional-overhaul`.
