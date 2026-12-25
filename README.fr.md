# ft_printf

[English](README.md) | Français

Une bibliothèque statique en C qui fournit `ft_printf`, une réimplémentation d'une partie de `printf` qui écrit sur la sortie standard.

## Contexte

C'est un projet du cursus 42. La compilation produit `libftprintf.a`, à lier à d'autres programmes en C.

## Fonctionnement

`ft_printf` lit la chaîne de format caractère par caractère. Un caractère ordinaire est écrit tel quel. Après un `%`, le caractère suivant choisit la façon d'afficher l'argument variadique suivant, lu avec `va_arg`.

| Conversion | Sortie                                                 |
| ---------- | ------------------------------------------------------ |
| `%c`       | un caractère                                           |
| `%s`       | une chaîne, ou `(null)` pour un pointeur nul           |
| `%p`       | une adresse sous la forme `0x...`, ou `(nil)` si nulle |
| `%d`, `%i` | un entier décimal signé                                |
| `%u`       | un entier décimal non signé                            |
| `%x`, `%X` | de l'hexadécimal, en minuscules ou en majuscules       |
| `%%`       | un signe pourcent                                      |

Les drapeaux, la largeur de champ et la précision ne sont pas analysés.

Les nombres décimaux sont affichés par récursion : d'abord les premiers chiffres, puis le dernier. Les chiffres hexadécimaux sont obtenus par divisions successives par 16, rangés dans un tampon puis écrits dans l'ordre inverse.

Toute la sortie passe par `write`. Chaque fonction auxiliaire compte les caractères écrits, et `ft_printf` retourne le total, ou -1 si la chaîne de format est nulle.

## Dépendances

- Un compilateur C accessible sous le nom `cc`
- `make`
- `ar`

## Compilation et utilisation

```sh
make
```

`make clean` supprime les fichiers objets, `make fclean` supprime aussi la bibliothèque et `make re` recompile tout.

Pour utiliser la bibliothèque, enregistrer ce programme sous le nom `main.c` à la racine du dépôt :

```c
#include "ft_printf.h"

int	main(void)
{
	int	len;

	len = ft_printf("%s %c %d %i %u\n", "abc", 'z', -42, 42, 42);
	ft_printf("%x %X %%\n", 255, 255);
	ft_printf("%s %p\n", (char *)0, (void *)0);
	ft_printf("%d\n", len);
	return (0);
}
```

Le compiler avec la bibliothèque puis l'exécuter :

```sh
cc -Wall -Wextra -Werror main.c libftprintf.a -o demo
./demo
```

Il affiche chaque type de conversion, les deux cas nuls, puis la longueur retournée par le premier appel :

```text
abc z -42 42 42
ff FF %
(null) (nil)
16
```
