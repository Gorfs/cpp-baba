# 🎮 Baba Is You - C++ Implementation

Une implémentation en C++ du jeu puzzle **Baba Is You** créé par [Arvi Teikari (Hempuli)](https://hempuli.com/baba/).

![C++](https://img.shields.io/badge/C++-17-blue.svg)
![SFML](https://img.shields.io/badge/SFML-2.5+-green.svg)
![License](https://img.shields.io/badge/license-Educational-orange.svg)

## 📖 Description

Baba Is You est un jeu de puzzle innovant où les règles du jeu sont représentées par des blocs de texte manipulables sur le plateau. En poussant ces blocs, le joueur peut modifier les règles en cours de partie.

### Exemple de règles

- `BABA IS YOU` → Vous contrôlez Baba
- `WALL IS STOP` → Les murs bloquent le passage
- `FLAG IS WIN` → Toucher le drapeau fait gagner
- `ROCK IS PUSH` → Les rochers peuvent être poussés

## 🎯 Fonctionnalités

### Mécaniques de jeu

- ✅ Mouvement des entités contrôlées (YOU)
- ✅ Push : pousser les entités PUSH
- ✅ Pull : tirer les entités (mode Ctrl)
- ✅ Détection dynamique des règles
- ✅ Transformations (ex: ROCK IS WALL)
- ✅ Interactions : SINK, HOT/MELT, DEFEAT, WIN, STOP
- ✅ Undo : annulation des mouvements

### Interface

- ✅ Menu principal
- ✅ Vue de jeu avec sprites
- ✅ Écran de victoire
- ✅ Gestion pause
- ✅ Chargement de niveaux JSON

## 🏗️ Architecture

Le projet utilise une architecture **MVC** (Model-View-Controller) avec plusieurs design patterns :

| Pattern | Utilisation |
|---------|-------------|
| **Observer** | Notification View ↔ Model |
| **Strategy** | Comportements des propriétés |
| **Registry** | Mapping types ↔ identifiants |
| **DTO** | Transfert données pour rendu |

### Structure du projet

```
cpp-baba/
├── include/
│   ├── Controller/          # Gestion des entrées
│   ├── Model/
│   │   ├── manager/         # GameManager, EntityManager, etc.
│   │   ├── rules/           # RuleEngine, PropertyBehavior
│   │   ├── store/           # Entity, Board, Position
│   │   └── systems/         # RuleDetector, PushSystem, etc.
│   ├── UI/
│   │   ├── Assets/          # Chargement ressources
│   │   ├── Input/           # Mapping clavier
│   │   └── View/            # Vues (Game, Menu, Victory)
│   └── Utils/               # Helpers, Constants, Logger
├── src/                     # Implémentations
├── levels/                  # Fichiers de niveaux JSON
├── assets/                  # Sprites, sons, polices
└── tests/                   # Tests unitaires
```

## 🔧 Prérequis

- **Compilateur C++11**
- **SFML 2+** : Simple and Fast Multimedia Library
- **Make** : Pour la compilation

### Installation des dépendances

#### Ubuntu/Debian

```bash
sudo apt-get install libsfml-dev build-essential
```

#### Fedora

```bash
sudo dnf install SFML-devel gcc-c++ make
```

#### macOS (Homebrew)

```bash
brew install sfml
```

#### Windows

Télécharger SFML depuis [sfml-dev.org](https://www.sfml-dev.org/download.php)

## 🚀 Compilation et exécution

### Compilation

```bash
# Compilation standard
make

# Nettoyage
make clean
```

### Exécution

```bash
make run
```
### Tests unitaires

```bash
make test
```

## 🎮 Contrôles

| Touche | Action |
|--------|--------|
| ↑ ↓ ← → | Déplacement |
| MajGauche + Direction | Mode Pull (tirer) |
| Z | Undo (annuler) |
| R | Restart niveau |
| P / Échap | Pause |
| Entrée | Sélectionner (menu) |

## 📁 Format des niveaux

Les niveaux sont définis en JSON :

```json
{
  "levels": [
    {
      "name": "Level 1",
      "width": 20,
      "height": 15,
      "entities": [
        {"type": "BABA", "x": 2, "y": 7},
        {"type": "TEXT_BABA", "x": 1, "y": 1},
        {"type": "TEXT_IS", "x": 2, "y": 1},
        {"type": "TEXT_YOU", "x": 3, "y": 1},
        {"type": "FLAG", "x": 18, "y": 7},
        {"type": "TEXT_FLAG", "x": 16, "y": 1},
        {"type": "TEXT_IS", "x": 17, "y": 1},
        {"type": "TEXT_WIN", "x": 18, "y": 1}
      ]
    }
  ]
}
```

## 📚 Bibliothèques utilisées

- **[SFML](https://www.sfml-dev.org/)** - Simple and Fast Multimedia Library
  - Licence : zlib/png
  - Utilisé pour : rendu graphique, gestion événements, audio

- **[Catch2](https://github.com/catchorg/Catch2)** - Unit testing framework
  - Licence : Boost Software License
  - Utilisé pour : tests unitaires

- **[nlohmann/json](https://github.com/nlohmann/json)** - JSON for Modern C++
  - Licence : MIT
  - Utilisé pour : parsing des fichiers de niveaux

- **Ressources graphiques**
  - Sprites et assets : [The Spriters Resource — Baba Is You](https://www.spriters-resource.com/pc_computer/babaisyou/)

Ce projet a été réalisé dans le cadre du cours de **Programmation Orientée Objet Avancée (POA)** en Master 1 Informatique.

### Objectifs pédagogiques

- Application des principes SOLID
- Utilisation de design patterns
- Architecture logicielle modulaire
- Gestion de la mémoire en C++

## 🙏 Crédits

- **Jeu original** : [Arvi Teikari (Hempuli)](https://hempuli.com/)
- **Inspiration sprites** : Communauté Baba Is You
- **Cours POA** : Université - M1 Informatique

---

*Projet réalisé en 2025-2026*
