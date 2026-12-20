# Équipe et organisation — [Outbreak Chase]

**Cours :** ANI-2053 — Classe AN2 (Piste Jeu)  
**Sujet :** `AN2-J05` — *Le jeu du virus, en réseau*  
**Public cible :** Écoliers et collégiens en réseau local dans une même salle  
**Dépôt GitHub :** [https://github.com/MOUKESH/Jeu-du-Virus](https://github.com/MOUKESH/Jeu-du-Virus)

---

## 1. Membres de l'équipe

| Rôle / Membre | Nom et Prénom | Compte GitHub | Contact |
| :--- | :--- | :--- | :--- |
| **Membre 1** | [MOUKEKA SOFO CALEB NATHAN] | `@MOUKESH` | moukekasofo@gmail.com |
| **Membre 2** | YOUMBI NONO CLAKY BOVAN | `@BlackRaven237` | youmbincbovan@gmail.com |

---

## 2. Répartition des modules et responsabilités

> *Les deux membres relisent le code de l'autre et connaissent l'ensemble du projet. Chaque personne porte la responsabilité principale des modules ci-dessous.*

| Module | Référent principal | Binôme / Relecture | Périmètre `AN2-J05` et livrables |
| :--- | :--- | :--- | :--- |
| **Logique de récré & virus (`regles/`)** | [Membre 1] | [Membre 2] | Entités (élèves, virus/chasseurs, obstacles/zones de la cour), pas de temps fixe, endurance/essoufflement, chutes, propagation du virus, rotation du premier virus à la manche suivante, score, cloche de fin, sans `NKWindow`/`NKCanvas`/`NKAudio`/`NKNetwork` |
| **Tests console déterministes** | [Membre 1] | [Membre 2] | Script unique : scénario rejoué et vérifié, sauvegarde relue à l'identique, deux instances de `regles/` produisant le même état avec les mêmes entrées |
| **Réseau LAN, salon & arbitrage des touches** | [Membre 1] | [Membre 2] | `NKNetwork` : salon d'attente en réseau local, hôte/invité par adresse, tolérance aux paquets perdus, règle d'arbitrage quand l'invité voit un contact et l'hôte non, retour visuel équitable côté client/hôte |
| **Animations, cour & interface (`NKImage`/`NKFont`/`NKGui`)** | [Membre 2] | [Membre 1] | Planches d'animations `NKImage` (course, essoufflement, chute, changement de camp), textes accentués `NKFont` (scores, salon, cloche, messages), menus et réglages `NKGui` |
| **Ambiance sonore (`NKAudio`) & crédits** | [Membre 2] | [Membre 1] | Musique/ambiance, cris de la cour, cloche de fin, souffle dynamique selon l'essoufflement, volume et coupure du son persistés ; déclaration des licences dans `CREDITS.md` |
| **Fil de travail, sauvegarde & zip Release** | [Membre 2] | [Membre 1] | `NKThreading` (chargement assets, réseau ou IA sans bloquer l'affichage plus d'une trame), sauvegarde versionnée (`FORMAT.md`) résiliente aux coupures, build Jenga (`%{wks.location}`) et livraison `.zip` Release |

---

## 3. Machines de développement et mesures

*Utilisées pour les mesures obligatoires : temps d'image moyen et pire cas, temps de chargement, mémoire occupée, latence réseau et volume envoyé par seconde.*

### Machine 1 — [MOUKEKA SOFO CALEB NATHAN]
- **Système d'exploitation :** Windows 11 Professionnel 64 bits
- **Processeur (CPU) :** Intel® Core™ i7-8850H
- **Carte graphique (GPU) :** NVIDIA Quadro P2000
- **Mémoire vive (RAM) :** 32Go
- **Compilateur & moteur :**Clang, Jenga, NKCode, kit Nkentseu, vscode
- **Rôle dans les tests LAN :** Hôte de la partie et mesure des métriques côté hôte

### Machine 2 — [YOUMBI NONO CLAKY BOVAN]
- **Système d'exploitation :** Ubuntu 24.04 LTS
- **Processeur (CPU) :** Intel® Core™ m3-7Y30
- **Carte graphique (GPU) :** Intel® HD Graphics 615
- **Mémoire vive (RAM) :** 8Go
- **Compilateur & moteur :** Clang, kit Nkentseu
- **Rôle dans les tests LAN :** Invité rejoignant la partie et mesure des métriques côté invité

---

## 4. Point critique du sujet : arbitrage des touches en réseau

- **Problème :** L'invité peut voir sa main toucher un élève ou un joueur alors que l'hôte, autoritaire sur la simulation, n'enregistre pas le contact à cause de la latence ou d'un paquet perdu.
- **Règle d'arbitrage à documenter dans `DECISIONS.md`**