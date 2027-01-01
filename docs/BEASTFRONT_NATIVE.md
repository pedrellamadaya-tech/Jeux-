# Beastfront Native — C++17 / Raylib

## Prototype actuel
- Terrain destructible, combattants, ennemi attaquant, grappin.
- Bazooka : projectile avec gravité, excavation et dégâts de zone.
- Mitraillette : tir rapide, 8 dégâts par balle, portée 720 px.
- Fusil de précision : tir rapide et rectiligne, 55 dégâts, portée 1100 px, délai de 0,85 s.
- Grenade : lancer balistique, rebond simple, explosion après 2 secondes, 72 dégâts maximum dans un rayon de 76 px et excavation.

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
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -I"C:\raylib\include" -L"C:\raylib\lib" main.cpp src\Arme.cpp src\Bazooka.cpp src\CarteDestructible.cpp src\Combattant.cpp src\Ennemi.cpp src\FusilPrecision.cpp src\Grenade.cpp src\Grappin.cpp src\Mitraillette.cpp src\Projectile.cpp src\Ver.cpp -o Beastfront.exe -lraylib -lopengl32 -lgdi32 -lwinmm
.\Beastfront.exe
```

## Limites connues
Les effets d'explosion de grenade sont des anneaux visuels temporaires ; pas encore de particules ni de son. Le fusil de précision n'a pas encore de lunette ni de zoom. Les grenades rebondissent sur le terrain mais leur physique reste simple. Compilation et exécution réelles encore à valider avec Raylib.

## Prochaines étapes
1. Compiler et tester sur Windows avec Raylib.
2. Ajouter particules, sons, animations et retours visuels.
3. Améliorer les comportements et la navigation des ennemis.
4. Ajouter caméra, menus et modes de jeu.
