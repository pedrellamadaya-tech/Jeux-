# Systèmes de jeu — première spécification

Ce document décrit les systèmes à concevoir. Il ne signifie pas qu'ils sont déjà programmés.

## 1. Combat

### Boucle de base proposée
1. Le joueur entre dans une arène.
2. Il choisit une équipe ou un ensemble de créatures disponibles.
3. Les ressources de combat se régénèrent selon des règles à définir.
4. Le joueur invoque des créatures sur des voies autorisées.
5. Les unités avancent et utilisent leurs comportements de combat.
6. Chaque camp défend sa forteresse et tente de détruire celle de l'adversaire.
7. Le résultat attribue progression et récompenses selon le mode.

### À spécifier et tester
- Nombre de voies.
- Durée moyenne d'un match.
- Coût d'invocation et régénération des ressources.
- Portée, vitesse, dégâts, défense et temps de recharge.
- Conditions de victoire, égalité et abandon.
- Comportement de l'IA et priorité des cibles.

## 2. Créatures

Chaque créature devra posséder :
- identifiant stable ;
- nom et famille ;
- rareté ;
- rôle (tank, dégâts, soutien, contrôle, mobilité) ;
- statistiques de base ;
- capacité principale et éventuelle capacité passive ;
- coût d'invocation ;
- conditions d'obtention ;
- paliers d'évolution ;
- ressources nécessaires à l'amélioration ;
- animations et ressources artistiques originales.

Les évolutions doivent être lisibles et apporter une progression équilibrée, sans rendre une créature payante automatiquement supérieure.

## 3. Progression et niveaux

La progression pourra comprendre :
- carte de campagne originale ;
- niveaux avec objectifs et récompenses ;
- adversaires et boss ;
- difficulté croissante ;
- conditions de déblocage ;
- étoiles ou évaluations de performance ;
- défis quotidiens et hebdomadaires.

Les cartes, noms, dialogues et configurations de niveaux seront originaux.

## 4. Économie

### Monnaies à étudier
- **Cristaux :** monnaie premium ou rare, avec sources gratuites clairement définies.
- **Pièces :** monnaie régulière pour les améliorations courantes.
- **Matériaux :** ressources d'évolution spécifiques.

### Sources possibles de cristaux
- objectifs de campagne ;
- succès et jalons ;
- défis quotidiens/hebdomadaires ;
- récompenses d'événements ;
- récompenses de classement, si elles sont équilibrées.

Les quantités, plafonds, prix et taux de récompense ne seront fixés qu'après simulation de l'économie.

## 5. Boutique, marché et packs

Systèmes envisagés :
- boutique de ressources ;
- marché de créatures ou fragments ;
- packs thématiques ;
- offres d'événement ;
- récompenses gratuites ;
- historique des achats et protections contre les doubles débits.

Les probabilités doivent être affichées avant tout tirage aléatoire payant, si un tel système est retenu. Pas de mécanisme trompeur ni d'achat requis pour progresser.

## 6. Modes de jeu

Ordre de réalisation envisagé :
1. combat local contre IA ;
2. campagne et progression ;
3. défis et événements simulés localement ;
4. multijoueur en ligne asynchrone ou temps réel après étude ;
5. classement, matchmaking, anti-triche et tournois.

## 7. Services en ligne

Un nouveau service réseau ne réactive pas automatiquement les anciens serveurs de Fort Conquer. Il faudrait disposer d'un accès autorisé à l'infrastructure d'origine ou développer une infrastructure indépendante.

Avant le multijoueur, il faudra concevoir : comptes, sauvegardes, matchmaking, validation serveur des résultats, sécurité, modération, gestion des versions, observabilité et coûts d'exploitation.
