# GameOfLife - CESI
Projet final bloc POO - CESI ROUEN

Implémentation orientée objet du jeu de la vie de John Conway en C++, avec un mode console, un mode graphique (SFML) et des tests unitaires.

**Auteurs :** Timothée GLAIROT, Pablo GILBERT-BRUNEL

## Énoncé
Le jeu de la vie désigne un automate cellulaire proposé par le mathématicien John Conway. Il décrit l’évolution d’une population de cellules sur un intervalle de temps discret. Les cellules placées dans une grille rectangulaire deux dimensionnelle sont caractérisées par deux états ; elles sont soit vivantes, soit mortes.

* Une cellule morte possédant exactement trois voisines vivantes devient vivante.
* Une cellule vivante possédant deux ou trois voisines vivantes reste vivante, sinon elle meurt.

## Évaluation
L’évaluation portera sur les éléments suivants :

* la réponse au besoin
* la qualité du code
* la robustesse du programme
* la mise en oeuvre des concepts de POO
* le niveau d’aboutissement
* la maîtrise du programme par le groupe

## Spécifications techniques
* Le jeu, la grille et les cellules seront implémentés sous forme de classes.
* L’état des cellules sera représenté à l’aide d’une hiérarchie de classes et exploitera le polymorphisme d’héritage.
* Les règles de calcul de l’état d’une cellule, dont le comportement pourra être redéfini à l’avenir, seront implémentées dans une hiérarchie de classes indépendante.
* Il faudra bien séparer les responsabilités : la partie visuelle (GUI) sera découplée de la partie logique métier (fonctionnement du jeu de la vie).
* S’appuyer sur la bibliothèque standard C++ STL.
* Utilisation de la bibliothèque graphique SFML pour le développement de votre interface graphique.

## Spécifications fonctionnelles
1. L’utilisateur lance le programme et fournit le chemin du fichier contenant l’état initial des cellules en paramètre.
2. Le programme consomme le fichier avec le format précédemment décrit et génère l’ensemble des objets du programme (grille, cellules).
3. À chaque itération les cellules changent d’état selon les règles énoncées plus haut.
4. L’exécution se termine lorsque l’automate n’évolue plus ou après un nombre d’itérations fixé arbitrairement.
5. Deux modes de fonctionnement seront implémentés :
    * Le premier, en mode console, fournira les états des n premières itérations du jeu de la vie. À chaque itération, le programme écrit l’état des cellules dans un fichier selon le format décrit précédemment. Ces résultats sont stockés dans des dossiers nommés `<nom_du_fichier_dentree>_out`.
    * Le second, en mode graphique, affiche la grille et l’état des cellules sur une interface graphique. La simulation démarre au lancement du programme. La durée entre deux itérations est contrôlable.
6. L’application contient une ou plusieurs fonctions de tests unitaires capables de vérifier l’état de la grille après un nombre arbitraire d’itérations, paramétrées par la grille attendue et un nombre d’itérations.

## Extensions réalisées
1. **Grille torique** : les cellules placées aux extrémités de la grille sont adjacentes (la colonne 0 est voisine de la colonne N−1, et de même pour les lignes).
2. **Cellules obstacles** : leur état (vivant ou mort) n’évolue pas au cours de l’exécution.
3. **Constructions pré-programmées** : les touches 1 à 5 placent un motif sur la grille pendant l’exécution.

La parallélisation de la génération des cellules n’est plus demandée et n’a pas été retenue.

## Prérequis
- Un compilateur C++17 (g++ ou clang++)
- SFML 2.6 : `sudo dnf install SFML-devel` (Fedora) ou `sudo apt install libsfml-dev` (Ubuntu/Debian)

## Compilation
```
make
```

ou, sans make :

```
g++ -std=c++17 -Wall -Wextra -O2 -Iinclude src/*.cpp -o jeu -lsfml-graphics -lsfml-window -lsfml-system
```

## Utilisation
Lancer le programme depuis la racine du dépôt, pour que le dossier `motifs/` soit trouvé.

| Commande | Effet |
|---|---|
| `./jeu --tests` | Lance les tests unitaires |
| `./jeu fichier.txt --console N` | Calcule N itérations, écrites dans `fichier_out/` |
| `./jeu fichier.txt --graphique` | Ouvre l’interface graphique |
| `--torique` | Option : les bords de la grille sont raccordés |

Exemple : `./jeu exemples/planeur.txt --console 10`

## Format des fichiers
La première ligne donne le nombre de lignes puis le nombre de colonnes ; viennent ensuite les valeurs des cellules : `0` morte, `1` vivante, `2` obstacle vivant, `3` obstacle mort.

```
5 10
0 0 1 0 0 0 0 0 0 0
0 0 0 1 0 0 0 0 0 0
0 1 1 1 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0
```

## Commandes de l’interface graphique
| Touche | Effet |
|---|---|
| Espace | Pause / reprise |
| ↑ / ↓ | Accélérer / ralentir |
| R | Changer de règle (B3/S23, B36/S23, B2/S, B3678/S34678) |
| T | Grille torique / bornée |
| 1 à 5 | Placer un motif sous la souris (planeur, clignotant, bloc, vaisseau, canon de Gosper) |
| Clic gauche / droit | Dessiner / effacer une cellule |
| S | Sauvegarder la grille dans `sauvegarde.txt` |

## Architecture
- **Modèle** : `Jeu` (deux grilles en double tampon), `Grille`, `Cellule`
- **États** (polymorphisme) : `EtatCellule` et ses sous-classes `EtatVivant`, `EtatMort`, `EtatObstacleVivant`, `EtatObstacleMort`
- **Règles** : `RegleEvolution`, `RegleConway`, `RegleBS`
- **Voisinage** : `Voisinage`, `VoisinageBorne`, `VoisinageTorique`
- **Motifs** : `Motif`, `BibliothequeMotifs`
- **Fichiers** : `LectureFichier`, `EcritureFichier`, `ErreurFichier`
- **Vues** : `Affichage`, `AffichageConsole`, `AffichageGraphique`
- **Tests** : `TestsUnitaires`

## Diagrammes UML
Les diagrammes (format Mermaid) sont dans [`docs/diagrammes/`](docs/diagrammes/) : diagramme de classes complet et ses trois étapes (sans bonus, grille torique, obstacles), diagrammes de séquence (démarrage, itération, actions dans l’interface) et diagrammes d’activité (programme, état d’une cellule). Ils s’affichent en collant leur contenu sur [mermaid.live](https://mermaid.live).

## Structure du dépôt
```
include/    en-têtes (.hpp)
src/        sources (.cpp), dont main.cpp
exemples/   grilles d'exemple
motifs/     motifs des touches 1 à 5
docs/       diagrammes UML
```
