# BEASTFRONT — Android

Ce dossier contient la première cible Android native du jeu. Elle réutilise le code C++17 existant et Raylib 5.5, avec Android NDK, Gradle et le pont NativeActivity/JNI raymob.

## Prérequis locaux

- Android Studio ou Android SDK command-line tools
- JDK 17
- Android SDK Platform 34
- Android NDK 27.2.12479018 (ou version compatible)
- CMake 3.30.3
- Gradle 8.11.1

## Compiler l'APK debug

Depuis ce dossier :

```bash
gradle --no-daemon assembleDebug
```

L'APK attendu est généré dans :

```
app/build/outputs/apk/debug/app-debug.apk
```

Les dépendances Raylib et raymob sont récupérées par CMake depuis leurs dépôts publics et versions épinglées. Aucune API payante n'est utilisée.

## État réel

- Projet Gradle/NativeActivity : ajouté.
- Cible native C++17 : ajoutée.
- ABI ciblées : arm64-v8a et armeabi-v7a.
- Contrôles tactiles BEASTFRONT : à implémenter.
- HUD mobile : à adapter.
- APK : à confirmer par le build CI.
- Test sur téléphone réel : non effectué.

Le fait que l'application se compile ne signifie pas encore que les commandes sont jouables au toucher. Les missions suivantes ajoutent les contrôles et l'interface mobile.
