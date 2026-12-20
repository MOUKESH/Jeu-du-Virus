# Fiche projet — AN2-J05 : Le jeu du virus, en réseau

## 1. Identification
* **Code et titre du sujet :** AN2-J05 — *Le jeu du virus, en réseau*
* **Période du projet :** 30 nov. 2026 – 10 janv. 2027 (6 jalons)
* **Dépôt GitHub :** `https://github.com/MOUKESH/Jeu-du-Virus`
* **Équipe :**
  * **MOUKEKA SOFO CALEB NATHAN** (`@MOUKESH`)
  * **YOUMBI NONO CLAKY BOVAN** (`@BlackRaven237`)

## 2. Nom du jeu
* Le npm du jeu choisit par le groupe est **Outbreak chase** qui veut dire en français **traque d'epidemie**

## 3. But
* C’est un jeu de poursuite ou il y a une personne qui s’appelle le virus et qui poursuit les personnes saines. L’espace de jeu est dans une cour de récréation. Le but de ce jeu est :
    * -	Pour le *virus* poursuivre et contaminer le maximum de personne saines jusqu’à tout le monde soit contaminé dans les temps imparti.
    * - Pour une *personne saine*, survivre le plus longtemps possibles jusqu’à ce que la cloche sonne la fin de la manche et tout en évitant les obstacles.
    * -	Sur la durée accumuler le meilleur score au fil de manche tout en tenant compte du fait que le premier contaminé dans une manche devient virus dans la prochaine manche.

## 4. Règles 
* **Déroulement :** manches courtes ( 30 à 60 ) jusqu'à la sonnerie de la cloche ou contamination générale ; le premier touché démarre virus à la manche suivante. le nombre manche totales est de 5.

* 1. ***Rôles et contagion en chaîne**
   •**Départ d'une manche :** un joueur ou PNJ commence en tant que virus pour la première manche, ou selon la règle de la manche précédente : le premier touché de la manche d'avant devient le virus initial.
    •**Transmission :** quand un contaminé atteint un enfant sain (dans la zone de contact définie), ce dernier est contaminé, passe par une état de changement de camp, et devient à son tour chasseur.
    •**Fin de manche :** la manche s'arrête dès que la cloche sonne (fin du chronomètre) ou si tous les enfants de la cour ont été contaminés.
* 2. **Déplacement, obstacles, essoufflement et chutes**
   •**Cour et obstacles :** les joueurs et les IA se déplacent dans la cour en contournant les obstacles (murs, bancs, arbre,structure, etc.) qui servent à casser la ligne de vue, ralentir ou piéger.
   •**Essoufflement / endurance :** courir trop longtemps ou enchaîner les efforts fait monter l'essoufflement (le souffle devient plus fort à l'audio et le personnage peut ralentir ou avoir besoin de souffler).
   •**Chutes :** une chute (par exemple en heurtant un obstacle à pleine vitesse, en glissant ou en étant surpris) immobilise ou ralentit brièvement le personnage, créant une ouverture pour se faire toucher ou s'échapper.

3. **Joueurs en réseau local et PNJ (enfants tenus par l'ordinateur)**
   •**Salon avant la partie :** les deux joueurs humains se retrouvent dans un salon sur le réseau local pour vérifier la connexion, se préparer et lancer la partie ensemble.
   •**Deux humains parmi des PNJ :** les deux joueurs humains évoluent au milieu d'enfants contrôlés par l'ordinateur. Les PNJ ajoutent du mouvement, des cibles et de la confusion dans la cour (tout en ayant un comportement crédible, sans jouer au hasard complet).
4. **Scores et enchaînement des manches**
   •**Points / score persistant :** le score suit chaque joueur d'une partie à l'autre. Par exemple : des points pour chaque seconde de survie en tant que sain, des points par contamination réussie en tant que virus, ou un bonus si l'on reste parmi les derniers sains quand la cloche sonne (et des pénalités si l'on se fait toucher en premier).
   •**Rotation du rôle initial :** le premier touché d'une manche démarre virus la suivante, ce qui crée un effet revanche immédiat entre les deux joueurs.

## 5. Barème de référence
* **Barème indicatif :**
  * Survie en tant qu'enfant sain : **+10 pts** toutes les 5 s.
  * Contamination réussie en tant que virus : **+20 pts** par touche.
  * Survivant à la cloche : **+40 pts**.
  * Premier touché de la manche : **-15 pts** + début en tant que virus au tour suivant.
  * Chute (obstacle / fatigue) : immobilisation temporaire (~1,2 s).

## 6. Condition de victoire
Le jeu se déroule dans un temps imparti pour chaque manche. Le vainqueur est celui qui a le plus de point à la fin de tout les manches.

## 7. Point critique : synchronisation réseau (Hôte vs Invité)
* **Problème :** désaccord possible entre l'écran de l'invité et celui de l'hôte lorsqu'une main touche juste à la limite à cause du délai réseau.
* **Approche retenue :** hôte autoritaire avec courte marge de tolérance temporelle (~60 ms) et retour visuel/sonore de « frôlement » en cas de contact non validé, afin d'éviter la sensation d'injustice ou de bug silencieux.

## 8. Livrables documentaires prévus
* Racine du dépôt : `README.md`, `EQUIPE.md`, `DECISIONS.md`, `MESURES.md`, `CREDITS.md`, `RAPPORT.md`, `FORMAT.md`.
* Journaux individuels : `Journal/<matricule>.md`.
* Documentation technique : `docs/FICHE.md`, `docs/TESTS.md`.