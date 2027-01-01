# Prototype de combat 0.3 — créatures animées et combat dynamique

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


## Animation des créatures — mise à jour 0.3
- Animation alternée des quatre membres des créatures terrestres pendant la marche.
- Balancement vertical du corps et attaque avec impulsion plus visible.
- Battement des ailes de la wyverne amplifié.
- Ondulation du corps de la vipère et effets de poussière conservés.
- Correction d'un caractère de nouvelle ligne littéral qui empêchait l'analyse JavaScript dans la fonction de dessin, et suppression du double décrément du minuteur de poussière.

## État des tests
- Les modifications sont enregistrées et relues depuis GitHub.
- Le workflow GitHub Actions de vérification de syntaxe existe, mais aucun résultat d'exécution n'est encore retourné pour les commits récents.
- Le lancement dans un navigateur et le test sur Android restent à effectuer.


## Interface de progression — mise à jour 0.4
- Ajout d'une navigation entre les écrans Troupes, Marché, Forteresse et Évolution.
- Écran Troupes : présentation des quatre créatures disponibles et de leurs statistiques de combat.
- Marché local de démonstration : achat de cartes contre des pièces, avec mise à jour du solde affiché.
- Forteresse : bouton d'amélioration avec coût en pièces et augmentation des points de vie maximum.
- Production d'énergie : bouton d'amélioration utilisant les cristaux et augmentant le taux de recharge.
- Évolution : action de démonstration qui renforce les statistiques du Lion solaire.
- Les écrans de gestion sont adaptés aux petits écrans par une mise en page responsive.

## Limites et validation de la version 0.4
- Les achats, améliorations et évolutions sont temporaires : aucune sauvegarde persistante n'est encore implémentée.
- Le marché n'est pas connecté à un serveur et les cartes ne sont pas synchronisées entre appareils.
- Les interfaces reprennent les grandes fonctions visibles dans les références fournies, avec une présentation et des éléments originaux.
- Le workflow GitHub Actions de syntaxe est configuré, mais aucun résultat d'exécution n'a été retourné lors de la vérification de ce commit.
- Test navigateur et test Android encore nécessaires.

- Écran de victoire/défaite ajouté avec éliminations, pourcentage de vie restante, récompense de pièces et commandes de continuation/stage suivant.
- La récompense de victoire est ajoutée une seule fois par combat. La progression du numéro de stage est visuelle et ne constitue pas encore une campagne complète.

## Hub et progression — mise à jour 0.5
- Ajout d'un écran d'accueil / quartier général avec raccourcis vers campagne, troupes, marché et collection.
- Ajout d'une carte de campagne de démonstration avec quatre territoires et un premier stage sélectionnable.
- Ajout d'une collection de créatures présentant les quatre unités du prototype.
- Ajout d'un écran Missions & récompenses avec trois objectifs illustratifs.
- Ajout d'un profil local de commandant et d'un panneau de paramètres visuels.
- Navigation entre les nouveaux écrans et raccourcis du quartier général reliés.
- Le bouton de campagne lance une nouvelle bataille du stage 1 et fait défiler vers le champ de bataille.

## Limites
- Les missions ne suivent pas encore automatiquement les actions.
- Les territoires après le premier stage sont des aperçus verrouillés, pas des niveaux jouables.
- Le profil, les paramètres, la collection et les ressources ne sont pas persistés entre sessions.
- Aucun compte, classement ou service multijoueur n'est connecté.
