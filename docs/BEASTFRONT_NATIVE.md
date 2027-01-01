# Beastfront Native — C++17 / Raylib

## Périmètre
Fondation native desktop en C++17 et Raylib uniquement. Aucun moteur de jeu ni runtime navigateur.

## Prototype actuel
- Terrain souterrain procédural.
- Masque de collision et texture RGBA du terrain.
- Rendu du terrain via une texture GPU, actualisée après excavation.
- Déplacement, gravité, saut, collisions et visée à 360 degrés.
- Bazooka, projectiles et détection d'impact avec sous-échantillonnage anti-tunneling.
- Boucle principale avec cible de 60 FPS.

## Commandes
- A/D ou flèches : déplacement.
- Espace : saut.
- Clic gauche : tirer.

## Compilation Windows (MinGW-w64)
Adapter les chemins si Raylib est installée ailleurs.

```powershell
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -I"C:\raylib\include" -L"C:\raylib\lib" main.cpp src\Arme.cpp src\Bazooka.cpp src\CarteDestructible.cpp src\Projectile.cpp src\Ver.cpp -o Beastfront.exe -lraylib -lopengl32 -lgdi32 -lwinmm
.\Beastfront.exe
```

## Limites connues
Ce code est une première base jouable, pas une version de production. Il manque notamment les dégâts et points de vie, les ennemis, le grappin, la caméra, les effets audio et l'adaptation des commandes à Android. SetTargetFPS(60) fixe une cible, sans garantir 60 FPS sur toutes les machines.

## Étapes suivantes
1. Tests automatisés du terrain et de la physique.
2. Santé, dégâts, explosions visuelles et états de partie.
3. Grappin et simulation de corde.
4. Hiérarchie d'armes et d'ennemis.
5. Caméra et architecture multijoueur.
6. Profilage des collisions et mises à jour du terrain.
