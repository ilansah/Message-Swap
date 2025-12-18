# Projet Système et Réseau - Message Swap

Application client/serveur en C permettant l'échange de messages entre deux clients via un serveur multi-threadé.

## Description

Le serveur attend la connexion de deux clients et effectue un échange (swap) de leurs messages :
- **Alice** envoie "Bonjour" → reçoit "Hello"
- **Bob** envoie "Hello" → reçoit "Bonjour"

Le serveur utilise des **threads POSIX** pour gérer plusieurs clients simultanément et des **mutex/condition variables** pour synchroniser l'échange de messages de manière thread-safe.

## Structure du Projet

```
projet/
├── common.h          # Définitions et prototypes partagés
├── common.c          # Fonctions utilitaires (erreurs, sockets)
├── server.c          # Programme serveur multi-threadé
├── client.c          # Programme client
├── Makefile          # Système de compilation
└── README.md         # Ce fichier
```

## Compilation

### Prérequis
- Compilateur GCC avec support C99
- Bibliothèque pthread (POSIX Threads)
- Environnement Linux/UNIX (ou WSL sur Windows)

### Commandes

```bash
# Compiler tout le projet
make

# Nettoyer les fichiers compilés
make clean

# Recompiler depuis zéro
make clean && make
```

La compilation utilise les flags : `-Wall -Wextra -std=c99 -pthread`

## Utilisation

### 1. Démarrer le serveur

Dans un premier terminal :

```bash
./server
```

Le serveur écoute sur le port **8080** et affiche :
```
=== Message Swap Server ===
Listening on port 8080...

Server ready. Waiting for clients...
```

### 2. Connecter Alice (Client 1)

Dans un deuxième terminal :

```bash
./client 127.0.0.1 "Bonjour"
```

Alice envoie son message et attend le message de Bob.

### 3. Connecter Bob (Client 2)

Dans un troisième terminal :

```bash
./client 127.0.0.1 "Hello"
```

Bob envoie son message. Le serveur effectue alors l'échange :
- Alice reçoit : `"Hello"`
- Bob reçoit : `"Bonjour"`

### Résultat Attendu

**Terminal Alice :**
```
=== Message Swap Client ===
Connecting to server 127.0.0.1:8080...
Connected to server.
Sending message: "Bonjour"
Message sent. Waiting for swapped message...

>>> Received swapped message: "Hello"
Connection closed.
```

**Terminal Bob :**
```
=== Message Swap Client ===
Connecting to server 127.0.0.1:8080...
Connected to server.
Sending message: "Hello"
Message sent. Waiting for swapped message...

>>> Received swapped message: "Bonjour"
Connection closed.
```

**Terminal Serveur :**
```
New client connected from 127.0.0.1:xxxxx
Received message: "Bonjour"
First client waiting for partner...
New client connected from 127.0.0.1:xxxxx
Received message: "Hello"
Second client arrived - performing message swap...
Sent "Hello" to client 1
Sent "Bonjour" to client 2
Message swap completed. Ready for next pair.
```

## Fonctionnalités Techniques

### Serveur (`server.c`)
- ✅ Socket TCP avec `SO_REUSEADDR`
- ✅ Thread par client (via `pthread_create`)
- ✅ Synchronisation thread-safe avec mutex et condition variables
- ✅ Gestion d'erreur complète (perror + exit)
- ✅ Support de multiples paires de clients séquentiellement

### Client (`client.c`)
- ✅ Connexion au serveur via IP et port
- ✅ Envoi de message personnalisé
- ✅ Réception du message échangé
- ✅ Validation des arguments en ligne de commande

### Utilitaires (`common.c/h`)
- ✅ Fonctions réutilisables pour sockets
- ✅ Gestion d'erreur centralisée
- ✅ Configuration partagée (port, buffer)

## Tests

### Test 1 : Scénario Alice & Bob
Suivre les étapes d'utilisation ci-dessus.

### Test 2 : Paires multiples
Le serveur peut gérer plusieurs paires de clients successivement :
```bash
# Paire 1
./client 127.0.0.1 "Message1" &
./client 127.0.0.1 "Message2" &

# Paire 2 (après que la paire 1 soit terminée)
./client 127.0.0.1 "Message3" &
./client 127.0.0.1 "Message4" &
```

### Test 3 : Gestion d'erreur
```bash
# Serveur non démarré
./client 127.0.0.1 "Test"
# Résultat : ERROR: connection failed: Connection refused

# Adresse IP invalide
./client 999.999.999.999 "Test"
# Résultat : ERROR: invalid IP address
```

## Critères de Qualité Respectés

- ✅ **Compilation sans warning** avec `-Wall -Wextra -std=c99`
- ✅ **Modularité** : Code séparé en fichiers `.h` et `.c`
- ✅ **Encapsulation** : Fonctions utilitaires réutilisables
- ✅ **Gestion d'erreur** : Vérification de tous les appels système
- ✅ **Propreté** : Code indenté, commenté, noms explicites
- ✅ **Thread-safety** : Utilisation correcte de mutex et condition variables
- ✅ **Types** : Structures pour organiser les données

## Auteur

Projet universitaire - Système et Réseau (L3 SDN)
