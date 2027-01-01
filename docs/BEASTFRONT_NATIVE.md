# Beastfront Native — C++17 / Raylib

## Prototype actuel
- Terrain procédural destructible rendu par texture GPU.
- Classe abstraite `Combattant` : position, rayon, points de vie, dégâts et impulsion d'explosion.
- Joueur `Ver` dérivé de `Combattant` : déplacement, gravité, saut, collisions et visée 360 degrés.
- `Ennemi` dérivé de `Combattant` : poursuite du joueur et tirs automatiques à distance, avec projectiles soumis à la gravité et arrêtés par le terrain.
- Bazooka : projectile, impact, excavation et dégâts de zone proportionnels à la proximité du centre d'explosion.
- Grappin : accrochage au terrain, corde visuelle et traction vers le point d'ancrage.

## Commandes
- A/D ou flèches : déplacement.
- Espace : saut.
- Clic gauche : bazooka.
- Clic droit : lancer le grappin et s'accrocher au premier point de terrain rencontré.
- Relâcher le clic droit : décrocher.

## Compilation Windows (MinGW-w64)
Adapter les chemins si Raylib est installée ailleurs.

```powershell
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -I"C:\raylib\include" -L"C:\raylib\lib" main.cpp src\Arme.cpp src\Bazooka.cpp src\CarteDestructible.cpp src\Combattant.cpp src\Ennemi.cpp src\Grappin.cpp src\Projectile.cpp src\Ver.cpp -o Beastfront.exe -lraylib -lopengl32 -lgdi32 -lwinmm
.\Beastfront.exe
```

## Limites connues
L'ennemi possède une attaque à distance rudimentaire : tir automatique avec délai, dégâts de 12 PV et projectiles bloqués par le terrain. Il ne dispose pas encore d'une navigation avancée ni de stratégie de couverture. Les dégâts de zone sont appliqués aux combattants dans le rayon de l'explosion ; le joueur peut donc subir ses propres explosions. La physique du grappin reste une traction élastique simple. La compilation et l'exécution doivent encore être validées dans un environnement disposant de Raylib.

## Étapes suivantes
1. Compiler et tester le prototype sur Windows avec Raylib.
2. Améliorer la navigation, les attaques et les comportements des ennemis.
3. Ajouter plusieurs armes et effets visuels/audio.
4. Améliorer la physique de corde et ajouter le balancement.
5. Ajouter caméra et architecture multijoueur.
