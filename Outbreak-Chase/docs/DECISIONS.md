# Décisions

- **Date :** 13 décembre 2026

## Utiliser `NkCanvasGuiApp`

### Problème

Outbreak Chase doit avant tout montrer le jeu du virus en réseau : les joueurs,
les déplacements, la contagion et le déroulement d’une partie. Pour y parvenir,
il nous faut une fenêtre, une boucle de jeu et une interface, mais ces éléments
ne constituent pas le cœur du projet. Les développer nous-mêmes prendrait du
temps et nous obligerait à maintenir le même socle pour Windows et Linux.

### Options envisagées

1. **Utiliser `NkCanvasGuiApp`**, la base d’application fournie par NKCanvas.
   Elle fournit déjà le cycle de vie de l’application et le rendu de l’interface.
   Le jeu peut se concentrer sur ses propres traitements, notamment la mise à
   jour (`OnTick`) et le dessin (`OnDraw`).
2. **Écrire notre propre socle**, en prenant en charge la fenêtre, la boucle
   d’application et l’interface, avec les adaptations nécessaires à chaque
   système.

### Décision et raisons

Nous retenons `NkCanvasGuiApp`. C’est un choix de conception, pas une obligation.
L’API a déjà été essayée sous Windows et sous Linux, les deux systèmes utilisés
par l’équipe. La réutiliser évite de refaire et de déboguer deux fois des
éléments d’infrastructure qui ne différencient pas notre jeu.

Ce choix nous permet de consacrer davantage de temps à la logique de la partie
et à sa synchronisation réseau. Il ne remplace pas le travail spécifique au jeu :
les règles, les joueurs, la contagion et les échanges réseau restent à notre
charge.

## Utiliser `NkCanvasSplash.h` pour l'écran d'ouverture

### Problème

Outbreak Chase doit présenter un écran d'ouverture au lancement. Cet écran
doit respecter la charte Rihen et conserver une mise en page lisible sur
différentes tailles de fenêtre. Il ne doit pas introduire de dépendance
supplémentaire ni obliger chaque application à recopier ses propres animations
et dessins.

### Options envisagées

1. **Utiliser `NkCanvasSplash.h`**, fourni par NKCanvas. Il expose déjà les
   deux volets, les durées, les fonds, les logos, la progression et la possibilité
   de passer l'ouverture.
2. **Écrire un écran d'ouverture spécifique à Outbreak Chase** avec ses propres
   dessins, son propre cycle d'animation et ses propres assets.

### Décision et raisons

Nous retenons `NkCanvasSplash.h`. Ce composant appartient à la couche NKCanvas
et garantit que l'ouverture reste identique à celle des autres applications
Rihen : RIHEN apparaît dans le premier volet, puis NKENTSEU et les modules
utilisés apparaissent dans le second. Seul le nom du jeu varie, grâce à
`PoserJeu("Outbreak Chase")`.

Le choix évite de dupliquer une animation déjà disponible et maintenue pour
plusieurs jeux. L'en-tête reste dépendant de NKGui et des primitives de dessin
NKCanvas, sans ajouter de fichier d'assets à livrer : les logos sont embarqués
et le reste de l'écran est dessiné avec des primitives. La classe gère aussi
l'échelle selon la taille de l'écran, les fondus, le plafonnement du delta
temps et l'action permettant de sauter l'écran au toucher.

Dans Outbreak Chase, l'écran est intégré à `OnGuiInit`, `OnTick`, `OnDraw` et
`OnPointer`. Tant que `m_splash.Termine()` est faux, les mises à jour du jeu
restent en pause, l'ouverture est dessinée et un toucher peut appeler
`m_splash.Sauter()`. Ce choix de réutilisation conserve le cœur de la partie
sous le contrôle du jeu tout en partageant une présentation commune.
