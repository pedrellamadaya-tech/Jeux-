# Beastfront Native — C++17 / Raylib

## Prototype actuel
- Écran d'accueil BEASTFRONT avec lancement de partie.
- Menu pause accessible avec Échap ; Échap reprend la partie.
- États de match : menu, partie, pause, victoire et défaite.
- Écran de fin avec possibilité de rejouer ou de revenir au menu.
- Nouvelle partie recréant le monde, les combattants, les armes et le terrain destructible.
- Terrain destructible de 2560 x 1440, affiché dans une fenêtre 1280 x 720.
- Caméra 2D qui suit le joueur et reste dans les limites de la carte ; HUD fixe à l'écran.
- Système de particules avec dispersion, gravité et fondu alpha.
- Bazooka et grenades produisent des particules à l'explosion.
- Animations procédurales des combattants : segments ondulants, pulsation visuelle de l'ennemi et effets de halo.
- Barres de vie contrastées avec fond, contour et couleur qui évolue selon les points de vie.
- Bazooka : 100 dégâts maximum, portée de 900 px et cadence de 0,72 seconde.
- Mitraillette : 8 dégâts par balle, portée 720 px.
- Fusil de précision : 55 dégâts, portée 1100 px, délai de 0,85 s.
- Grenade : lancer balistique, rebond simple, explosion après 2 secondes, 72 dégâts maximum dans un rayon de 76 px et excavation.
- Ennemi : déplacement horizontal, gravité persistante, collisions avec le terrain et tirs à intervalle régulier.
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
- Échap : mettre en pause / reprendre.
- Entrée : lancer une partie depuis l'écran d'accueil.

## Compilation Windows (MinGW-w64)
Adapter les chemins de Raylib si nécessaire.

```powershell
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -I"C:\raylib\include" -L"C:\raylib\lib" main.cpp src\Arme.cpp src\Bazooka.cpp src\CarteDestructible.cpp src\Combattant.cpp src\Ennemi.cpp src\FusilPrecision.cpp src\Grenade.cpp src\Grappin.cpp src\Mitraillette.cpp src\Projectile.cpp src\SystemeParticules.cpp src\Ver.cpp -o Beastfront.exe -lraylib -lopengl32 -lgdi32 -lwinmm
.\Beastfront.exe
```

## Limites connues
- Aucun fichier audio n'a été ajouté ; les sons sont reportés jusqu'à l'ajout de ressources audio libres et vérifiées.
- Les explosions du bazooka et des grenades produisent des particules ; les impacts de dégâts produisent aussi des gerbes colorées pour les deux combattants.
- Les grenades rebondissent avec une physique simplifiée.
- Le match actuel oppose un joueur à un seul ennemi ; pas encore de multijoueur, de sélection de carte ni de système de manches.
- Compilation et exécution réelles restent à valider dans un environnement disposant de Raylib.

## Prochaines étapes
1. Compiler et tester sur Windows avec Raylib, puis corriger les erreurs éventuelles.
2. Ajouter des ressources audio libres et des effets sonores.
3. Améliorer les comportements ennemis et les effets de combat.
4. Ajouter plusieurs cartes, adversaires et modes de jeu.


## Intégration continue GitHub Actions
- Le workflow `.github/workflows/native-cpp.yml` compile la cible C++17 sous Ubuntu 24.04 et Windows avec MinGW-w64 ; Raylib est récupéré et compilé par CMake FetchContent si aucun package système n'est présent.
- CMake cherche d'abord une installation Raylib compatible ; si elle est absente, il récupère Raylib 5.5 via FetchContent.
- Les dépendances système Linux nécessaires à la compilation Raylib sont installées dans le workflow.
- Le workflow se déclenche sur les push et pull requests de la branche `native-cpp-raylib`, ainsi que manuellement depuis GitHub Actions.
- Le job Windows publie l'exécutable `BeastfrontNative.exe` comme artefact GitHub Actions (conservé 7 jours).\n- Un build réussi prouve la compilation, pas le bon rendu graphique ni l'équilibrage du gameplay ; une session réelle sous Windows reste obligatoire.


## Direction artistique et critères de qualité

BEASTFRONT doit devenir un jeu d'action 2D vivant, lisible et soigné, pas une scène statique. Les prochaines évolutions visuelles et de gameplay doivent respecter ces critères :
- Animation continue des vers et des ennemis : locomotion, orientation, recul, dégâts, mort et réactions.
- Terrain avec relief et identité visuelle, destruction visible et débris/particules réactifs.
- Combats lisibles : projectiles différenciés, impacts, explosions, effets de dégâts et feedback sonore.
- Caméra réactive mais stable, avec suivi, anticipation légère et secousse contrôlée lors des explosions.
- Interface cohérente : transitions, boutons avec états survolé/pressé, barres de vie animées et retours visuels.
- Les effets doivent accompagner des mécaniques fonctionnelles ; aucun écran décoratif ne doit être présenté comme une fonctionnalité jouable.
- Priorité à la fluidité et à la lisibilité à 60 FPS, avec limitation du nombre de particules et des calculs coûteux.


## NATIVE-013 — Feedback visuel et dynamisme

- Le menu anime subtilement les points lumineux et fait respirer le titre.
- Le HUD affiche des jauges de vie graphiques pour les deux combattants.
- Le curseur de visée est remplacé en partie par un réticule animé.
- Lorsqu'un combattant reçoit des dégâts, un flash bref souligne l'impact sans masquer durablement son animation.
- La caméra applique une secousse brève et amortie lorsqu'un combattant perd des points de vie.
- Ces effets sont pilotés par le temps et les événements de dégâts ; ils ne remplacent pas les mécaniques de jeu.

- Le package Raylib n'est pas installé depuis pacman sur le runner Windows : CMake utilise le mécanisme FetchContent déjà défini dans le projet pour récupérer Raylib, évitant une dépendance à un nom de paquet indisponible.


## NATIVE-014 — Réaction visuelle aux dégâts

- La classe `Combattant` expose un état de flash temporaire déclenché à chaque dégât reçu.
- Le joueur et l'ennemi affichent une surbrillance brève à l'impact ; la durée est pilotée par `GetTime()` et ne nécessite pas de boucle de mise à jour supplémentaire.
- Les dégâts, le recul physique et les barres de vie restent les mécaniques existantes ; ce changement ajoute uniquement un feedback visuel.


## NATIVE-015 — Traînées de projectiles

- Les projectiles du bazooka, de la mitraillette, du fusil de précision et les tirs ennemis affichent une traînée orientée selon leur vitesse.
- Les traînées sont dessinées en temps réel à partir de la position et de la vitesse de chaque projectile ; elles ne sont pas des images statiques.
- Les collisions, dégâts, vitesses et cadences de tir ne sont pas modifiés par cette amélioration visuelle.


## NATIVE-016 — Impacts de combat et correction de compilation

- Correction de l'inclusion de `<cmath>` dans `src/Projectile.cpp` : la directive était mal formée et empêchait la compilation Linux.
- Ajout d'un système de particules d'impact dans le monde : gerbe bleu clair lorsque le joueur est touché, rouge-orangé lorsque l'ennemi est touché.
- Les particules sont mises à jour avec le delta temps et dessinées dans l'espace du monde, derrière les combattants ; elles accompagnent les dégâts de toutes les armes, sans modifier les dégâts ni les collisions.


## NATIVE-017 — Décor souterrain vivant

- Ajout d'un fond de caverne dessiné dans l'espace du monde, derrière le terrain destructible.
- Dégradé profond, reliefs rocheux lointains, lueurs et cristaux animés par le temps.
- Les positions décoratives sont déterministes ; seuls les niveaux lumineux pulsent, sans aléatoire coûteux à chaque image.
- Le décor ne modifie ni les collisions, ni la texture destructible, ni les règles de combat.


## NATIVE-018 — Package Windows portable

- Le workflow Windows prépare désormais un dossier `dist/` contenant `BeastfrontNative.exe` et les bibliothèques d'exécution MinGW nécessaires (`libgcc_s_seh-1.dll`, `libstdc++-6.dll`, `libwinpthread-1.dll`).
- L'artefact `Beastfront-Windows-x64` doit contenir l'exécutable et ces DLL côte à côte afin d'éviter les erreurs de démarrage dues aux runtimes MinGW absents.
- La validation réelle de l'ouverture de la fenêtre et du gameplay reste à effectuer sur un PC Windows.


## Priorité Android — décision du 1er janvier 2027

La feuille de route de référence est désormais `docs/MOBILE_FIRST.md`. Android est la cible de livraison prioritaire ; PC est secondaire. Le projet actuel ne doit pas être décrit comme mobile-ready : les entrées sont encore clavier/souris, la configuration Android n'est pas encore présente et aucun APK n'a été produit. Les étapes de portage et les critères de validation sont consignés dans `docs/MOBILE_FIRST.md`.
