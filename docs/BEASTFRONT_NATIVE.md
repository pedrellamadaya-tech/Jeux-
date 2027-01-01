# Beastfront Native — C++17 / Raylib

## Prototype actuel
- Terrain procédural destructible rendu par texture GPU.
- Ver : déplacement, gravité, saut, collisions et visée 360 degrés.
- Bazooka : projectile, impact et excavation.
- Grappin : accrochage au terrain dans la direction de visée, corde visuelle et traction vers le point d'ancrage.

## Commandes
- A/D ou flèches : déplacement.
- Espace : saut.
- Clic gauche : bazooka.
- Clic droit : lancer le grappin et s'accrocher au premier point de terrain rencontré.
- Relâcher le clic droit : décrocher.

## Compilation Windows (MinGW-w64)
Adapter les chemins si Raylib est installée ailleurs.

```powershell
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -I"C:\raylib\include" -L"C:\raylib\lib" main.cpp src\Arme.cpp src\Bazooka.cpp src\CarteDestructible.cpp src\Grappin.cpp src\Projectile.cpp src\Ver.cpp -o Beastfront.exe -lraylib -lopengl32 -lgdi32 -lwinmm
.\Beastfront.exe
```

## Limites connues
Le grappin utilise actuellement une traction élastique simple, pas encore une contrainte de corde rigide ni une simulation de balancement complète. Les dégâts, ennemis, caméra, effets audio, multijoueur et commandes Android restent à développer. SetTargetFPS(60) fixe une cible, sans garantir 60 FPS.

## Étapes suivantes
1. Valider la compilation et les sensations du grappin.
2. Ajouter santé, dégâts et effets d'explosion.
3. Introduire une classe de base de combattant et des ennemis.
4. Améliorer la physique de corde et ajouter le balancement.
5. Ajouter caméra et architecture multijoueur.
