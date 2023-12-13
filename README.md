# Configuration de VSCode

L’utilisation de gdb depuis VSCode par simple clic suppose suppose que vous ayez installé l'extension dashboard, donc faites d'abord :

* Sur la machine virtuelle :

`$ make my-box-stylish`

* Sur votre compte école :

`$ make my-env-stylish`

Ne PAS modifier le Makefile, ni le répertoire .vscode, ni le répertoire test/env.gdb !


# Lancer les tests

Les tests (fournis) sont dans le répertoire test. 

Chaque test est associé à un module .c/.h.

La commande :

`$ make tests@check`

exécute tous les tests, jusqu'au premier test en échec.

Les tests sont exécutés dans l'ordre alphabétique pour suggérer un ordre dans lequel effectuer le boulot. 

Pour exécuter un test en particulier, par exemple test/lvl-1-byte_get :

`$ make test/lvl-1-byte_get@check`

Ou plus simplement encore : 
  
`$ test/lvl-1-byte_get`

# Utiliser le debugger

Pour lancer les tests directement dans gdb depuis le terminal (sinon, suffit de cliquer dans VScode !), c'est :

`$ make tests@debug`

Donc en l'état, le Makefile des Enfers se limite à recompiler le code et exécuter les tests avec un peu de maquillage. 


# Utiliser valgrind

Pour tester, par exemple, les erreurs d'accès mémoire et fuite mémoire du test  `test/lvl-1-byte_get`, exécuter : 

`$ valgrind test/lvl-1-byte_get`


# Commencer à coder le projet 

* Compiler et exécuter les tests avec :

`$ make tests@check`

* Repérérer le premier test en échec. Parcourir son code.

* Repérer la fonction qui met le test en échec. Lire son contrat dans le fichier d'en-tête `.h` correspodant. 

* Completer le code de cette fonction dans le fichier source `.c` correspondant.

* Re-exéuter les tests, et si nécessaire corriger la fonction, jusqu'à ce que le test passe.

* Quand le test passe, passer au test et à la fonction suivante
