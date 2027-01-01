# Beastfront Native — C++17 / Raylib

## Prototype actuel
- Terrain destructible de 2560 x 1440, affiché dans une fenêtre 1280 x 720.
- Caméra 2D qui suit le joueur et reste dans les limites de la carte ; le HUD reste fixe à l'écran.
- Système de particules avec dispersion, gravité et fondu alpha.
- Bazooka et grenades produisent des particules à l'explosion.
- Mitraillette : 8 dégâts par balle, portée 720 px.
- Fusil de précision : 55 dégâts, portée 1100 px, délai de 0,85 s.
- Grenade : lancer balistique, rebond simple, explosion après 2 secondes, 72 dégâts maximum dans un rayon de 76 px et excavation.
- Ennemi attaquant et grappin conservés.

## Commandes
- A/D ou flèches : déplacement.
- Espace : saut.
- 1 : bazooka.
- 2 : mitraillette.
- 3 : fusil de précision.
- 4 : grenade.
- Maintenir clic gauche : utiliser l'arme sélectionnée.
- Clic droit : grappin ; relâcher pour décrocher.

## Compilation Windows (MinGW-w64)
Adapter les chemins de Raylib si nécessaire.

```powershell
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -I"C:\raylib\include" -L"C:\raylib\lib" main.cpp src\Arme.cpp src\Bazooka.cpp src\CarteDestructible.cpp src\Combattant.cpp src\Ennemi.cpp src\FusilPrecision.cpp src\Grenade.cpp src\Grappin.cpp src\Mitraillette.cpp src\Projectile.cpp src\SystemeParticules.cpp src\Ver.cpp -o Beastfront.exe -lraylib -lopengl32 -lgdi32 -lwinmm
.\Beastfront.exe
```

## Limites connues
- Aucun fichier audio n'a été ajouté ; les sons sont reportés jusqu'à l'ajout de ressources audio libres et vérifiées.
- Les particules sont simples et attachées aux explosions du bazooka et des grenades ; pas encore de particules de fumée persistantes ni d'animation de personnage.
- Les grenades rebondissent avec une physique simplifiée.
- Compilation et exécution réelles restent à valider dans un environnement disposant de Raylib.

## Prochaines étapes
1. Compiler et tester sur Windows avec Raylib, puis corriger les erreurs éventuelles.
2. Ajouter des ressources audio libres et des effets sonores.
3. Améliorer les animations et les comportements ennemis.
4. Ajouter menus, modes de jeu et système de match.
