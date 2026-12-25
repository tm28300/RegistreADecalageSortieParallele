# Librairie RegistreADecalageSortieParallele pour Arduino

RegistreADecalageSortieParallele est une librairie Arduino qui permet de gérer l'utilisation d'un circuit intégré (CI) de type "registre à décalage entrée série sortie parallèle". Il s'agit de CI comme 74HC595, 74HCS594 ou 74HC164N (ce dernier ayant l'incovénient de ne pas avoir de mémoire).

## Description

Cette librairie fourni plusieurs fonctions qui permettent :


## Résumé

La librairie peut être installée en récupérant une copie du projet git ou en téléchargeant le [fichier zip](http://www.martin-thierry.nom.fr/public/rad.zip) puis en le dézippant dans le répertoire Arduino/librairie de votre IDE.

Après avoir installé cette librairie dans votre IDE Arduino, vous pouvez l'utiliser de façon simple, dans votre programme, en commençant par les étapes suivantes :

1. Importer la librairie dans le code du programme :

```
#include <RegistreADecalageSortieParallele.h>
```

2. Déclarer l'objet rad de classe RegistreADecalageSortieParallele qui permet d'effectuer les tâches principales, par exemple :

```
RegistreADecalageSortieParallele rad (PIN_OE, PIN_SER, PIN_SRCLK, PIN_SRCLR, PIN_RCLK, longueur);
```

Les bornes de l'Arduino à déclarer sont :

- OE : Activation du CI. Lorsqu'il est à l'état haut, les sorties sont désactivées.
- SER : Données en série.
- SRCLK : Horloge d'envoi en série. Lors du passage de bas à haut la donnée présente sur SER est prise en compte.
- SRCLR : Effacement à 0 de toutes les sorties.
- RCLK : Prise en compte des données. Lors du passage en bas à haut transfert les données dans le registre afin de mettre à jour les bornes de sortie du CI.

Si le CI dispose pas de l'entrée OE ou CLR ou ne dispose pas de registre de sortie, les valeurs, respectivement, du PIN_OE, PIN_CLR et PIN_RCLK doivent être UINT8_MAX.

Le paramètre longueur indique combien de sorties sont utilisées. Si le CI n'est pas utilisé entièrement, il faut utiliser les bornes de sortie en commençant par QA jusqu'à QH, mais ne pas laisser de trou au milieu. Si on souhaite utiliser uniquement 3 sorties (QA, QB et QC) alors la longueur est de 3. Si plusieurs CI sont chaînés, la longueur est égale à la somme des sorties de tous les CI, les premiers étant totalement utilisés, seul le dernier peut être utilisé partièllement.

3. Initialiser les bornes de l'Arduino, de toutes les sorties à LOW et activation du CI (si disponible), typiquement dans la fonction `setup()` avec le bloc de code suivant :

```
  rad.begin ();
```

4. Mise à jour d'une seule sortie :

```
  rad.write(num_sortie, etat);
```

Permet de mettre à jour l'état (LOW/HIGH) d'une sortie du CI suivant son numéro (typiquement pour un 74HC595 de de 0 à 7). Après mise à jour de l'état de la sortie dans la mémoire interne de l'Arduino, le flux série est envoyé au CI pour mettre à jour son registre de sortie.

5. Mise à jour de plusieurs sorties :

```
  rad.batchWriteStart();
  rad.write(num_sortie1, etat1);
  rad.write(num_sortie2, etat2);
  rad.write...
  rad.batchWriteApply();
```

En utilisant l'écriture en lot (batch), il est possible de mettre à jour la mémoire interne de l'Arduino et d'envoyer le flux série une seule fois à la fin (batchWriteApply). Cela permet d'effectuer la mise à jour de plusieurs sorties en même temps avec un temps d'exécution plus court qu'en réalisant l'envoi du flux série après chaque mise à jour. batchWriteStart bloque l'envoi normalement réalisé par write et batchWriteApply réalise un envoi et débloque l'envoi qui sera réalisé par le prochain appel de write.

## Auteur et licence

Cette librairie est distribuée gratuitement et sans aucune garantie, sous licence LGPL version 2.1 ou supérieure.

Cette librairie a été écrite par Thierry MARTIN, e-mail [librairie_rad@martin-thierry.nom.fr](mailto:librairie_rad@martin-thierry.nom.fr).

Si vous distribuez ou adaptez la librairie, vous devez laisser mon nom et conserver cette licence.

## Branchement du CI

Pour les 74HC595 et 74HCS594, il faut relier le CI à l'Arduino, à l'alimentation et prévoir une résistance de pullup :
- OE/SER/SRCLK/RKCK doivent être connectées aux sorties Arduino définies à lors de la création de l'objet `rad`.
- OE doit être connecté via une résistance de 10 kΩ au VCC.
- GND au GND de l'Arduino.
- VCC au +5V de l'Arduino.
- Les sorties QA à QH au composants à commander.
- SRCLR à une sortie de l'Arduino si on souhaite l'utiliser, sinon il doit être relié au VCC.
- QH' permet de chaîner plusieurs CI. Dans ce cas il est connecté à SER du CI suivant.

## Explications détaillées

### Création de l'objet rad

La création (instentation) de l'objet `rad` nécessite 5 paramètres. Ces 5 paramètres sont détaillée dans l'exemple précédent.

Pour un 74HC164N, qui n'a pas de registre ni d'activation ni de réinitialisation, les paramètres sont `RegistreADecalageSortieParallele rad (UINT8_MAX, PIN_SER, PIN_SRCLK, UINT8_MAX, UINT8_MAX, 8);`.

### Démarrage de l'objet rad

La ligne `rad.begin()` permet d'initialiser l'objet et les CI. Cette initialisation comprend :
- L'initialisation des bornes de l'Arduino en sortie.
- L'initialisation de la mémoire de l'Arduino contenant l'état des sorties (état bas - LOW).
- La réinitialisation du CI pour initialiser toutes les sorties à l'état bas avec un seul signal (SRCLR passe à l'état bas, puis à l'état haut). Ou à défaut l'envoi de l'état des sorties, suite à l'initialisation précédente.
- L'activation des sorties (OE passe à l'état bas).

Astuce pour laisser les sorties désactivées jusqu'à la fin de l'initialisation : une résistance pullup externe permet de maintenir OE à l'état haut, tant que l'Arduino ne va pas la passer explicitement à l'état bas ; lors du démarrage de l'Arduino la borne est en sortie, OE reste à l'état haut ; dans le code d'initialisation d'un AVR on écrit d'abord l'état à haut, ce qui active la pullup interne, donc ne change rien, puis on initialise la borne en sortie, ce qui fixe immédiatement l'état à haut. On peut ainsi continuer l'initialisation et ne passer la borne reliée à OE à bas après la réinitialisation. Si on a connecté des LED ou relais en sortie du registre à décalage, il n'y aura pas d'état de sortie aléatoire tant que le programme Arduino ne sera pas initialisé.

### Boucle de traitement

La fonction write permet de mettre à jour l'état d'une sortie. La valeur du premier paramètre doit être comprise entre 0 et longueur - 1. Si l'on doit mettre à jour l'état de plusieurs sorties en une fois, il est préférable d'utiliser le mode lot, c'est à dire la séquence batchWriteStart, write plusieurs fois puis batchWriteApply.

## Branchement des LED

Chaque LED doit être reliée à une sortie du CI à travers une résistance. Le registre à décalage peut alimenter chaque sortie jusqu'à une certaine intensité, mais l'intensité totale de toutes les sorties ne doit pas dépasser une autre valeur. La valeur totale est souvent inférieure au produit de l'intensité maximum d'une sortie multiplié par le nombre de sorties. Il est donc nécessaire d'utiliser une valeur de résistance assez élevée pour ne pas endomager le CI. Par exemple pour 8 LED rouges connectées à un 74HC595 j'ai utilisé des résistances de 470 Ω.

## Limites

Cette librairie a été testée avec un 74HC164 et quatre 74HC595 chaînés. Elle devrait fonctionner avec des 74HCS594, mais non testé. Pour d'autres CI il faudra tester et si besoin adapter le code.

Pour toute question ou retour d'expérience vous pouvez me contacter à [librairie_rad@martin-thierry.nom.fr](mailto:librairie_rad@martin-thierry.nom.fr).
