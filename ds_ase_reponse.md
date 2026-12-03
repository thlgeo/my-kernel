# Réponse DS ASE

## 1 - Préambule

### Ex 1

La deuxième tâche affiche toujours 0, qu'importe que ce soit la tâche 0 ou 1. La première tâche affiche un nombre aléatoire entre 0 et 20 millions. Cela est dû au fait qu'il n'y a pas de synchronisation entre les deux tâches. Donc dans le cas où la première tâche incrémente le compteur, avant l'affichage de ce dernier, la deuxième tâche a modifié le compteur en le décrémentant. C'est pourquoi la première tâche n'affiche jamais une même valeur (qui devrait être 20 millions). 

## Exclusion mutuelle par l'algorithme de Peterson

### Ex 6

1. Si le premier contexte demande une ressource qui est tout de suite disponible (ce n'est pas son tour, mais le flag du contexte a qui s'est son tour n'est pas levé), alors il ne céde pas la priorité à l'autre contexte.  
Si l'autre contexte a besoin de la ressource. Il demande l'accès et cèdera donc la ressource au premier contexte puisque son flag est levé. Tant que le flag du premier contexte sera levé, le deuxième contexte ne pourra pas accèder à la ressource.

2. Si deux contextes veulent accéder simultanément à la ressource, alors c'est le premier contexte à mettre son flag à 1 qui accède à la ressource.  
Dans le cas où les deux contextes arrivent à mettre leur flag à 1 en même temps, alors le premier contexte cèdera la place au deuxième qui  cèdera sa place au premier. Ensuite, le deuxième contexte attendra que ça soit son tour pour s'exécuter (si son flag est à 1).

3. Si un contexte demande une ressource déjà utilisée, alors il attend jusqu'à ce que la ressource soit libérée (le flag de l'autre contexte passe à 0). Puisque l'algorithme force les contextes à céder la priorité à l'autre contexte, tant que le flag du contexte utilisant la ressource sera levé, le deuxième contexte voulant accéder à cette dernière ne pourra pas y accèder.

### Ex 7

Trace d'exécution :
```bash
flag = [0, 0]
turn = 0

task0           |   task1
                |
turn = 1        |   
                |   turn = 0
                |   flag = [0, 1]
                |   test_peterson (accède à la ressource)
flag = [1, 1]   |
test_peterson   |
(accède à la    |
ressource)      |
```

L'algorithme de cet étudiant peut donner dans certains cas l'accès à la section critique aux deux contextes dans le cas montré par la trace d'exécution ci-dessus. En effet, la première tâche peut donner la priorité à la seconde et avant que la première tâche n'est pu activer son flag, la seconde donne la priorité à la première, modifie son flag et test si elle peut accéder à la ressource. Puisque le flag de la première tâche est toujours à 0, la seconde tâche accède à la ressource.  
Ensuite, la première tâche modifie son flag et test si elle peut accèder à la ressource. Puisque la priorité lui est donnée, elle accède à la ressource. Les deux tâches ont donc accès à la ressource en même temps.  
Si l'étudiant avait codé les actions dans le bon sens, cela n'aurait pas pu être possible. (voir trace d'exécution ci-dessous)

Trace d'exécution corrigée :
```bash
flag = [0, 0]
turn = 0

task0           |   task1
                |
flag = [1, 0]   |   
                |   flag = [1, 1]
                |   turn = 0
                |   test_peterson (n'accède pas à la ressource)
turn = 1        |
test_peterson   |
(n'accède pas   |
à la ressource) |
                |   test_peterson (accède à la ressource)
```