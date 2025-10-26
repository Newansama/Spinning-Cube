# 🧊 Cube 3D en ASCII - Animation en C

## 🎯 Présentation du projet

Ce projet est une **animation 3D ASCII** écrite en **C**.  
Il affiche dans le terminal un **cube en rotation**, entièrement généré à partir de calculs trigonométriques et d’une gestion manuelle du **z-buffer** pour simuler la profondeur.

Le rendu donne l’illusion d’un cube tournant en 3D, sans utiliser de bibliothèque graphique externe — uniquement du texte et des formules mathématiques.

---

## ⚙️ Fonctionnalités principales

- Animation d’un cube ASCII en 3D.  
- Rotation fluide sur les axes X, Y et Z.  
- Rendu avec gestion du **z-buffer**.  
- Compatible **Windows**, **Linux** et **macOS**.  
- Build et exécution facilités grâce à un **Makefile**.

---

## 🧠 Concepts utilisés

- **Mathématiques 3D** : trigonométrie, projection perspective.  
- **Structures de données** : `Vector3D`, `CubeFace`.  
- **Gestion du terminal** : effacement d’écran et rafraîchissement du buffer.  
- **Optimisation légère** avec les options `-O2` et `usleep()` pour ~60 FPS.

---

## 💻 Utilisation

### 🔨 Compilation et exécution avec Makefile

#### Compiler :
```bash
make
```

#### Lancer le programme :
```bash
make run
```

#### Nettoyer les fichiers compilés :
```bash
make clean
```

#### Recompiler depuis zéro :
```bash
make rebuild
```

---

## 🔩 Structure du code

- `Vector3D` : représente un point dans l’espace.  
- `CubeFace` : définit chaque face du cube et son caractère ASCII.  
- `renderCube()` : génère les points projetés.  
- `displayBuffer()` : affiche le cube dans le terminal.  
- `main()` : boucle d’animation continue.

---

## 🎨 Exemple de rendu (dans le terminal)

```
......................@@@@@@@...................
..............@@@@@@@@@@@@@@@@@@@...............
.........@@@@@@@@@@@@@@@@@@@@@@@@@@@............
......@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@..........
....@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@........
......@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@..........
.........@@@@@@@@@@@@@@@@@@@@@@@@@@@............
..............@@@@@@@@@@@@@@@@@@@...............
......................@@@@@@@...................
```

---

## 🧰 Compatibilité

✅ Windows  
✅ Linux  
✅ macOS  

---

## 👨‍💻 Auteur

Projet développé par **Florent Chiappelloni**  
Langage : **C**  
Année : **2025**
