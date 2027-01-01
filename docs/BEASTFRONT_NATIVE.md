# Beastfront Native — C++17 / Raylib

## Prototype actuel
- Terrain procédural destructible rendu par texture GPU.
- Classe abstraite `Combattant` : position, rayon, points de vie, dégâts et impulsion d'explosion.
- Joueur `Ver` : déplacement, gravité, saut, collisions et visée 360 degrés.
- `Ennemi` : poursuite et tirs automatiques à distance.
- Bazooka : projectile, excavation et dégâts de zone.
- Mitraillette : tir automatique à cadence rapide, projectiles directs, dégâts individuels et collision avec le terrain.
- Grappin : accrochage au terrain et traction vers le point d'ancrage.

## Commandes
- A/D ou flèches : déplacement.
- Espace : saut.
- 1 : sélectionner le bazooka.
- 2 : sélectionner la mitraillette.
- Maintenir clic gauche : tirer avec l'arme sélectionnée.
- Clic droit : lancer le grappin et s'accrocher au terrain.
- Relâcher le clic droit : décrocher.

## Arsenal actuel
| Arme | Dégâts | Portée | Fonctionnement |
|---|---:|---:|---|
| Bazooka | 100 maximum | 900 px | Projectile avec gravité, explosion et excavation |
| Mitraillette | 8 par balle | 720 px | Tir rapide en ligne droite |

La mitraillette utilise une cadence de 0,105 seconde entre deux tirs. Les projectiles s'arrêtent au contact du terrain ou après leur portée maximale. Les dégâts sont appliqués aux combattants touchés.

## Compilation Windows (MinGW-w64)
Adapter les chemins si Raylib est installée ailleurs.

```powershell
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -I"C:\raylib\include" -L"C:\raylib\lib" main.cpp src\Arme.cpp src\Bazooka.cpp src\CarteDestructible.cpp src\Combattant.cpp src\Ennemi.cpp src\Grappin.cpp src\Mitraillette.cpp src\Projectile.cpp src\Ver.cpp -o Beastfront.exe -lraylib -lopengl32 -lgdi32 -lwinmm
.\Beastfront.exe
```

## Limites connues
La mitraillette n'a pas encore de recul, dispersion, rechargement ou animation dédiée. La physique du grappin reste une traction élastique simple. La compilation et l'exécution doivent être validées dans un environnement disposant de Raylib.

## Étapes suivantes
1. Compiler et tester le prototype sur Windows avec Raylib.
2. Ajouter fusil de précision, grenades et effets visuels.
3. Améliorer la navigation et les comportements des ennemis.
4. Améliorer la physique du grappin.
5. Ajouter caméra et architecture multijoueur.
