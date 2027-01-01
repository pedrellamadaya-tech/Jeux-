# BEASTFRONT — stratégie Mobile First

## Décision produit — 1er janvier 2027

La cible prioritaire de BEASTFRONT est désormais **Android mobile**. La version PC devient une plateforme secondaire de développement et de validation, pas le produit de référence.

Cette décision ne signifie pas que le portage est terminé. Une structure Android et une première couche de commandes tactiles sont présentes ; la compilation Android et les essais sur appareil doivent encore être validés.

## Objectif de livraison

Livrer une application Android installable (APK) en mode paysage, jouable sur écran tactile, tout en conservant le moteur de jeu C++17 et Raylib.

## Exigences de portage

1. **Compilation Android**
   - Mettre en place une chaîne de compilation Android reproductible avec Android NDK, CMake et Raylib.
   - Créer la structure de projet Android, les métadonnées d'application et les ressources nécessaires.
   - Produire un APK de debug installable avant de préparer une version release.
2. **Contrôles tactiles**
   - Joystick virtuel gauche pour le déplacement.
   - Bouton de saut.
   - Zone de visée à droite, avec direction calculée en coordonnées monde.
   - Bouton de tir maintenu pour les armes automatiques et appui pour les armes à tir unique.
   - Bouton dédié au grappin avec appui/relâchement.
   - Sélecteur d'armes tactile.
3. **Interface mobile**
   - Orientation paysage.
   - HUD compact, lisible et adapté aux différentes densités/résolutions.
   - Zones tactiles suffisamment grandes et sans chevauchement avec les commandes de combat.
   - Menus, pause, victoire et défaite accessibles au toucher.
4. **Performance et robustesse**
   - Mesurer les performances sur téléphone Android réel.
   - Adapter la résolution de rendu et limiter les effets coûteux si nécessaire.
   - Vérifier les cycles pause/reprise, changement d'application, rotation et reprise après interruption.
5. **Validation**
   - Compilation Android réussie dans GitHub Actions.
   - Artefact APK récupérable.
   - Installation et test sur appareil Android réel avant de déclarer le jeu prêt.

## Ordre des missions

- **MOBILE-001 — Audit de portabilité :** identifier les dépendances, appels clavier/souris, tailles fixes et fonctions incompatibles avec Android.
- **MOBILE-002 — Cible Android :** intégrer le projet Android Raylib/NDK et compiler un APK minimal. (Structure Gradle/NativeActivity et CMake ajoutée ; validation CI en cours.)
- **MOBILE-003 — Couche d'entrées :** abstraire clavier/souris et commandes tactiles sans dupliquer les mécaniques. (Premier contrôle tactile intégré : joystick, saut, tir maintenu, grappin maintenu, visée et sélection des quatre armes ; validation en cours.)
- **MOBILE-004 — HUD et menus tactiles :** adapter toute l'interface au paysage mobile. (Première adaptation responsive intégrée : mise à l'échelle uniforme 16:9, centrage avec bandes de sécurité et conversion des coordonnées tactiles/souris.)
- **MOBILE-005 — Validation appareil :** tester installation, commandes, performances et stabilité sur téléphone.
- **MOBILE-006 — Publication :** préparer un APK de distribution et documenter l'installation.

## Avancement MOBILE-002 — 1er janvier 2027

- Structure Gradle Android créée dans `android/`.
- Application NativeActivity en paysage, package `com.beastfront.game`.
- Cible CMake native C++17, Raylib 5.5 et pont raymob épinglé sur un commit.
- ABI configurées : `arm64-v8a` et `armeabi-v7a`.
- Job GitHub Actions ajouté pour produire un APK debug et publier l'artefact.
- La compilation Android n'est pas encore confirmée ; attendre le résultat du workflow avant d'annoncer un APK.

## Avancement MOBILE-003 — 1er janvier 2027

- `Ver::MettreAJour` accepte désormais une direction tactile, une commande de saut et une position de visée tactile, tout en conservant les commandes clavier/souris.
- `Grappin::MettreAJour` accepte un appui/relâchement tactile en plus du clic droit PC.
- Première interface tactile dans `main.cpp` : joystick à gauche, saut, tir, grappin et sélecteur des quatre armes à droite/haut.
- Menus et boutons de fin de partie reconnaissent les contacts tactiles.
- Le HUD Android affiche des consignes tactiles. Une caméra d'interface applique une échelle uniforme basée sur la taille réelle de l'écran et centre la scène logique 1280×720 ; les coordonnées tactiles et souris sont converties dans ce repère. La validation sur plusieurs rapports d'écran et sur appareil reste à faire.
- Une première exécution Android CI a révélé que `setup-android@v3` demandait l'ancien paquet SDK `tools`, désormais retiré. Le workflow demande maintenant explicitement `platform-tools` seulement ; le nouveau run doit confirmer la correction.
- Le téléchargement de `raymob` est épinglé sur un commit précis et utilise un clone non superficiel afin de garantir que le commit épinglé soit disponible.
- Compilation CI et essai sur téléphone non confirmés.

## État actuel

- Code C++17/Raylib : présent.
- Projet Android Gradle/NDK : structure intégrée.
- Commandes tactiles : première implémentation intégrée, essais physiques non effectués.
- HUD et menus : première mise à l'échelle responsive intégrée, validation multi-écrans non effectuée.
- Build CI Linux/Windows : historiquement validé ; dernier pipeline en cours.
- APK : pas encore validé comme artefact installable.
- Test sur téléphone : non effectué.

Aucune fonctionnalité mobile ne doit être déclarée terminée avant compilation et test effectifs.
