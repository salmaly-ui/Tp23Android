# TP Anti-Debug Android - Security Demo

## Description
Application Android démontrant l'utilisation de contrôles de sécurité au niveau natif (C++) via JNI pour détecter les environnements de débogage et d'instrumentation.

## Objectifs Pédagogiques
- Intégrer des contrôles anti-debug dans une bibliothèque native
- Utiliser JNI pour communiquer entre Java et C++
- Détecter la présence d'un débogueur via ptrace
- Analyser /proc/self/maps pour trouver des bibliothèques suspectes
- Adapter le comportement de l'application selon l'état de sécurité


## demo 

https://github.com/user-attachments/assets/def9c646-4c26-46b3-882c-b02fdeb8a3ab



## Prérequis

### Logiciels
- Android Studio Hedgehog (2023.1.1) ou ultérieur
- JDK 11 ou 17
- Android SDK API 24+
- NDK r28+ 
- CMake 3.22+

