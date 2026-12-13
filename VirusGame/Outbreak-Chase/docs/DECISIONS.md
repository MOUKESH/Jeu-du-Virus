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
