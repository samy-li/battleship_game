# Bataille Navale

## Description du jeu

Le jeu de la bataille navale est un jeu classique ou un joueur choisit des cases sur un plateau qui abritent des navires.

## Fonctionnalités du jeu

- **Initialisation du jeu** : Le joueur dispose d'un plateau de jeu où placer leurs navires. Le nombre et la taille des navires sont prédéfinis. Les navires peuvent être placés horizontalement ou verticalement, mais ne peuvent pas se chevaucher.
  
- **Déroulement du jeu** : Le joueur effectue des tirs en choisissant les coordonnées (ligne et colonne) . Si un navire est touché ou si c'est simplement de l'eau. Lorsque toutes les cases d'un navire sont touchées celui-c coule, Le jeu se poursuit jusqu'à ce que tous les navires d'un joueur soient coulés.

- **Fin du jeu** : Le jeu se termine lorsque tous les navires ont été coulés.

## Compilation du jeu

Pour compiler le jeu, ouvrez un terminal et rendez vous au répertoire du jeu et exécutez la commande suivante : 
```make ```
ou:
 ```gcc main.c jeu.c stats.c -o bataille```



## Options de jeu

- Vous pouvez également lancer le jeu avec l'option `-S` et spécifier un fichier de sortie pour activer la collecte de statistiques sur les données du jeu. Par exemple :
```bataille -S stats.txt```

## Auteur

Ce jeu a été développé par Samy Limani.
Code Permanent : LIMS85270101

