# Prototype de combat 0.3 — mouvement et combat dynamique

## Référence
Champ de bataille ouvert inspiré de la composition générale de la capture de référence : terrain désertique vu de côté, forteresses opposées, combattants à différentes profondeurs, mini-carte et cartes d'invocation. Tous les graphismes restent originaux et provisoires.

## Améliorations de cette version
- Effets de poussière sous les créatures en déplacement.
- Animation de respiration/balancement du corps et mouvement de queue pour les animaux terrestres.
- Effet visuel distinct lorsqu'une créature est éliminée.
- Déplacement autonome des unités vers les combattants adverses.
- Recherche de la cible ennemie la plus proche, même si elle se trouve à une profondeur légèrement différente.
- Approche de la cible, arrêt à portée et attaques automatiques.
- Attaques de mêlée avec animation de charge, dégâts et recul de la cible.
- Attaques à distance avec projectiles visibles pour les unités de type serpent et dragon.
- Animation de marche des pattes, ondulation du serpent et battement des ailes de la wyverne.
- Flash visuel lorsqu'une créature reçoit un coup, barres de vie individuelles et effets d'impact.
- Les unités ennemies sont générées périodiquement et les deux armées progressent simultanément.
- Invocation tactile, énergie qui se recharge, pause et redémarrage conservés.

## Limites connues
- Rendu Canvas 2D avec silhouettes vectorielles provisoires : pas encore de modèles 3D ni de sprites d'animation dessinés image par image.
- Les règles de ciblage, dégâts, vitesse et équilibre sont des paramètres de prototype.
- Pas de campagne, sauvegarde, économie complète, boutique, compte ni multijoueur.
- Pas encore de test réel sur Android ni de test de navigateur automatisé dans cette mise à jour.

## Vérification
Le code a été enregistré sur GitHub. Cela ne prouve pas à lui seul que le jeu s'exécute sans défaut dans le navigateur. Étape de validation requise : ouvrir le jeu, vérifier le déplacement des deux camps, les attaques, les projectiles, la mort des unités, l'invocation tactile, la pause et le redémarrage sur ordinateur puis Android.
