Ce fichier est le rendu de THÉO LENGLART
==========================================================

Définir des structures de données MMU
-------------------------------------




Définir un plan d'adressage
---------------------------

## Q5 Adresse de compilation

Le code compilé est placé à l'adresse physique `0x00100000`.  
Les autres sections du programmes dans le *link script* sont placées après la section `.text`. Donc, je présume qu'elles se trouvent après le code compilé bien au-delà de l'adresse physique `0x00100000`.

## Q6 Mémoire virtuelle et noyau

Les valeurs de idx1 et idx2 de l'adresse du code my-kernel sont respectivement 0 et 0x100 (ou 256), pour l'adresse : `0x00100000`.

Les valeurs de idx1 et idx2 de l'adresse de la mémoire vidéo sont respectivement 0 et 0xb8 (ou 184), pour l'adresse : `0xb8000`.

## Q7 Espace mémoire

Puisqu'il n'y a qu'une entrée configurée dans la *Page Directory table* vers une *Page Table* dont toutes ses entrées sont configurées. Alors, 1024 pages seront configurées, ce qui vaut à 1024*4096 = 4 194 304 octets ou environ 4 Mo. 

## Q8 Plan d'adressage

Afin que les adresses physiques du binaire de my-kernel soient les mêmes que les adresses virtuelles configurées par la MMU, je vais placer dans l'entrée de la page dans la partie de l'adresse physique les 20 premiers bits correspondants à idx1 et idx2. Ainsi, si idx1 = 0x050 et idx2=  0x001. Alors, l'adresse physique enregistrée dans l'entrée de la page sera : 0x05001. Ensuite, il suffira d'ajouter l'offset à cette adresse pour obtenir l'adresse physique complète.


Un premier programme _user_
---------------------------

## Q12 Plan d'adressage _user_

Selon ma configuration, la plus petite adresse accessible en mode user est 0x400000 et la plus grande adresse est 0x7fffff. Le mode kernel lui utilise les adresses de 0 à 0x3fffff.

## Q16 activation _user land_

Je remarque que le programme affiche à l'écran `Error : page fault.` infiniment. Cela est dû au fait qu'il y a un changement de mode pour le CPU qui pase du mode kernel au mode user et qu'un appel à du code dans une zone mémoire kernel est effectué. Donc, une interruption 14 est réceptionnée et gérée par le *handler* qui affiche ce message.

Correction
----------

## Q18 chercher la faute

Lorsque l'erreur se produit, l'adresse de la tentative d'accès est `0x100e8e` et l'adresse de l'instruction fautive est `0x100e8e`. Ce qui correspond à l'instruction `pus %ebp` de la fonction *puts*. Pour retrouver l'instruction fautive, j'ai utilisé la commande suivante :
```bash
objdump -d -M intel iso/boot/mykernel.bin | grep 100e8e
```

Cette erreur ce produit, car le programme exécuté en mode user essaye d'exécuter une fonction kernel. 

Interposition
-------------

## Q22 Interposition d’appel

La mise en œuvre des *sys call* protège le noyau des comportements d’un programme utilisateur malveillant, car elle empêche un programme exécuté en mode utilisateur d'accéder à des zones mémoires du noyau. Le programme est obligé de demander à l'OS s'il peut exécuter telle ou telle fonction et l'OS peut empêcher le programme s'il estime qu'il y a un risque pour sa sécurité.

protection de pile
------------------

## Q29 Analyse

On pourrait détecter un débordement de pile sans avoir recours à cette utilisation de la mmu en vérifiant périodiquement l'adresse du sommet de la pile et ainsi envoyer une interruption si elle dépasse la zone allouée.

Les avantages de notre implémentation est qu'elle n'ajoute pas de complexité de calcul contrairement à la solution décrite précédemment puisque c'est le processeur qui s'occupe de vérifier si l'on fait un appel à une page invalide. De plus, l'interruption est lancée instantanément contrairement à l'autre solution où il faut attendre un certains temps avant que ce soit détecté. Ce qui signifie que dans notre implémentation nous ne pouvons presque pas modifier les données ou le codes en mémoire.

Les inconvénients sont qu'on est obligé d'alloué des zones de 4096 octets dans la mémoire même si on utilise que 100 octets. Puis, si on déclare un grand tableau qui dépasse de la pile et qui va au delà de la "stack guard" et qu'on accède au dernier élément de ce tableau, alors on saute au dessus de la protection sans que la mmu ne s'en rende compte. Nous pouvons donc modifier le code sans interruption liée au *page fault*. 

Extension dynamique de pile
---------------------------

## Q34 Pile d'appel virtuelle

Puisque la pile d'appel doit être à la dernière page de la mémoire virtuelle associée à *user_page_table* et que l'instruction `push` décrémente avant d'écrire la valeur, alors la pile doit être à la dernière adresse de la zone mémoire user + 1 octet (soit 0x7fffff + 1). Ainsi, une *page fault* sera lancée et permettra une allocation de page pour la pile. En effet, si l'on ajoute plus de 1 octet, alors l'instruction `push ebp` n'aura pas assez d'espace mémoire pour mettre ebp dans la stack puisqu'ebp prend 4 octets. Or, dans le cas où l'on ajoute 2 octets à la dernière adresse de la zone mémoire user, l'instruction écrira à l'adresse `0x7ffffd`. Donc, il n'y aura que 2 octets de libre et l'instruction devra écrire hors de la zone mémoire (aux adresses `0x800001` et `0x800002`).

La valeur de idx1 sera égale à `2` et idx2 = `0`. Donc, l'adresse de la pile pour que l'instruction écrive sur cette page est `0x800000`.  
Lors de la décrémentation, on arrivera sur la dernière adresse de la zone mémoire user ce qui déclenchera une *stack overflow fault*.

Processus lourd
---------------------------

## Q51 Sécurité

Il est matériellement impossible au processus fils d'accéder à une variable du père après la création du fils, car le père et le fils ne partagent pas le même espace mémoire. Le fils copie l'espace mémoire du père, donc il peut accéder aux variables définies avant sa création. Mais, après la création du fils, les deux processus ont chacun leur espace mémoire et ne peuvent écrire/lire dans l'espace mémoire d'autres processus auquel cas une faute est levée.

Voir exemple dans le fichier `user.c` en remplaçant l'appel à `user_main` dans la fonction `_entry_point` par la fonction `q51`.  
On peut ainsi observé que le fils a bien récupéré la valeur de la variable `a`, mais lorsque le père modifie cette variable, la modification ne prend pas effet pour le fils.