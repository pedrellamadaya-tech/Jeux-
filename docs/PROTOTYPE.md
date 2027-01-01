# Prototype jouable 0.1

## Objectif

Valider la boucle de combat locale avant d'investir dans un moteur 3D, des modèles détaillés ou des services en ligne.

## Lancement

Le prototype est une page web statique sans dépendance ni installation de paquet.

1. Ouvrir le dépôt dans un navigateur ou servir le dossier avec un serveur HTTP local.
2. Ouvrir `index.html`.
3. Choisir une créature dans les cartes en bas.
4. Toucher l'une des trois voies de l'arène pour invoquer la créature.
5. Détruire la forteresse adverse avant que la tienne ne tombe.
6. Utiliser « Recommencer » pour relancer une partie.

## Contenu implémenté dans le code

- Arène à trois voies dessinée avec Canvas 2D.
- Deux forteresses avec points de vie.
- Trois unités provisoires : Lion solaire, Tigre foudre et Vipère d'ambre.
- Énergie limitée qui se régénère.
- Invocation sur la voie choisie.
- Déplacement, détection de cible et attaques automatiques.
- Apparition périodique d'unités ennemies contrôlées par une IA très simple.
- Victoire/défaite et redémarrage.
- Interface responsive pour écran étroit.

## Limites connues

- Les formes et symboles actuels sont des placeholders de prototype, pas des illustrations ni des modèles finaux.
- Les statistiques et la difficulté sont provisoires et non équilibrées.
- L'IA est rudimentaire ; elle ne planifie pas de stratégie.
- Pas de sauvegarde, compte, campagne, boutique, cristaux, packs, progression persistante ni multijoueur.
- Pas encore de test d'exécution sur appareil Android réel.
- Canvas 2D est un choix temporaire pour valider rapidement les règles. Le choix d'un moteur de production et la stratégie 2D/2.5D/3D restent à confirmer.

## Validation

Les fichiers ont été ajoutés au dépôt GitHub. Cela confirme leur présence dans le dépôt, mais ne constitue pas une preuve que le jeu a été exécuté ou testé dans un navigateur. Les tests d'exécution restent à faire.
