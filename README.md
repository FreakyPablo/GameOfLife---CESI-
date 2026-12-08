# GameOfLife - CESI 
Projet final bloc POO - CESI ROUEN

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
* la maitrîse du programme par le groupe

## Spécifications techniques 
* Le jeu, la grille et les cellules seront implémentés sous forme de classes.
* L’état des cellules sera représenté à l’aide d’une hiérarchie de classes et exploitera le polymorphisme d’héritage.
* Les règles de calcul de l’état d’une cellule, dont le comportement pourra être redéfini à l’avenir, seront implémentées dans une hiérarchie de classes indépendante.
* Il faudra bien séparer les responsabilités : la partie visuelle (GUI) sera découplée de la partie logique métier (fonctionnement du jeu de la vie).
* S’appuyer sur la bibliothèque standard C++ STL.
* Utilisation de la bibliothèque graphique SFML pour le développement de votre interface graphique.

## Spécifications fonctionnelles 

1. L’utilisateur lance le programme et fournit le chemin du fichier contenant l’état initial des cellules en paramètre.
2.  Le programme consomme le fichier avec le format précédemment décrit et génère l’ensemble des objets du programme (grille, cellules).
3.  À chaque itération les cellules changent d’état selon les règles énoncées plus haut.
4. L’exécution se termine lorsque l’automate n’évolue plus ou après un nombre d’itération fixé arbitrairement.
5. Deux modes de fonctionnement seront implémentés :
    * Le premier, en mode console, fournira les états des 
n
n premières itérations de votre jeu de la vie. À chaque itération le programme écrit l’état des cellules dans un fichier selon le format décrit précédemment. Ces résultats sont stockés dans des dossiers nommés <nom_du_fichier_dentree>_out et utilisés pour correction.
    * Le second, en mode graphique, affiche la grille et l’état des cellules sur une interface graphique. Pour aboutir, vous disposez d’un exemple de code capable d’afficher une fenêtre graphique et une grille de cellules. Celui-ci devra être adapté en une version orientée objet. La simulation démarre au lancement du programme. La durée entre deux itérations est contrôlable.
6. L’application contiendra impérativement une ou plusieurs fonctions de tests unitaires capables de vérifier l’état de la grille après un nombre arbitraire d’itérations. Elle sera ainsi paramétrée par la grille attendue et un nombre d’itérations.

## À faire 
1. Diagramme classe 
2. Diagrammes séquence et d'activité 
3. Programme via console 
4. Test unitaire 
5. Interface graphique 
### Ajouts supplémentaires 
1. **Gestion d’une grille torique**. Les cellules placées aux extrémités de la grille sont adjacentes ; en d’autres termes les cellules en colonne 
0
sont voisines des cellules en colonne Inline equation: $N−1$, avec Inline equation: $N$ le nombre de colonnes. Le principe est similaire en ligne.
2. **Introduction de cellules obstacles**. L’état des cellules obstacles n’évolue pas au cours de l’exécution. Ces dernières possèdent un état vivant ou mort.
3. **Placement de constructions pré-programmées sur la grille**. Utilisez les touches du clavier pour intégrer de nouveaux motifs sur la grille lors de l’exécution.
4. **Paralléliser la génération des cellules**. Modifiez votre algorithme pour paralléliser le traitement requis pour mettre à jour l’état des cellules sur la grille.

## Diagramme de classe
```mermaid 
classDiagram
    class Jeu {
        -grille: Grille
        -regle: RegleEvolution
        -affichage: Affichage
        -fichiers: GestionFichier
        -nbGenerations: int
        +lancer(chemin: String)
    }
    class Grille {
        -largeur: int
        -hauteur: int
        -cellules: Cellule[][]
        +initialiser(etatInitial: EtatCellule[][])
        +compterVoisines(x: int, y: int) int
        +appliquer(nouveauxEtats: EtatCellule[][])
    }
    class Cellule {
        -etat: EtatCellule
        +estVivante() bool
    }
    class EtatCellule {
        <<abstract>>
        +estVivante()* bool
    }
    class Vivant {
        +estVivante() bool
    }
    class Mort {
        +estVivante() bool
    }
    class RegleEvolution {
        <<abstract>>
        +calculerEtat(cellule: Cellule, nbVoisines: int)* EtatCellule
    }
    class RegleConway {
        +calculerEtat(cellule: Cellule, nbVoisines: int) EtatCellule
    }
    class Affichage {
        <<interface>>
        +afficher(grille: Grille)*
    }
    class AffichageConsole {
        +afficher(grille: Grille)
    }
    class AffichageGraphique {
        +afficher(grille: Grille)
    }
    class GestionFichier {
        +lire(chemin: String) EtatCellule[][]
        +ecrire(grille: Grille, chemin: String)
    }

    Jeu *-- Grille
    Jeu --> RegleEvolution
    Jeu --> Affichage
    Jeu --> GestionFichier
    Grille "1" *-- "N" Cellule
    Cellule --> EtatCellule
    EtatCellule <|-- Vivant
    EtatCellule <|-- Mort
    RegleEvolution <|-- RegleConway
    Affichage <|.. AffichageConsole
    Affichage <|.. AffichageGraphique
```
## Diagramme de séquence

```mermaid
sequenceDiagram
    actor Utilisateur
    participant Jeu
    participant GestionFichier
    participant Grille
    participant Cellule
    participant RegleConway
    participant AffichageConsole

    Utilisateur->>Jeu: lancer(chemin)
    Jeu->>GestionFichier: lire(chemin)
    GestionFichier-->>Jeu: état initial
    Jeu->>Grille: initialiser(état initial)

    loop Pour chaque génération
        loop Pour chaque cellule (x, y)
            Jeu->>Grille: compterVoisines(x, y)
            loop Pour chaque voisine
                Grille->>Cellule: estVivante()
                Cellule-->>Grille: vivante / morte
            end
            Grille-->>Jeu: nbVoisines
            Jeu->>RegleConway: calculerEtat(cellule, nbVoisines)
            RegleConway-->>Jeu: nouvel EtatCellule (VIVANT / MORT)
        end
        Jeu->>Grille: appliquer(nouveauxEtats)
        Jeu->>AffichageConsole: afficher(grille)
        Jeu->>GestionFichier: ecrire(grille, chemin)
    end

    Jeu-->>Utilisateur: fin de la simulation
```
