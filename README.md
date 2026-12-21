Projet : Développement d'une solution à base de l’IOT et intelligence artificielle pour supervision des systèmes photovoltaïques

## Présentation
Ce projet consiste à développer une solution intelligente permettant de surveiller le fonctionnement des systèmes photovoltaïques grâce à l'Internet des objets (IoT) et à l'intelligence artificielle (IA).

## Technologies utilisées
- **ESP32** : collecte des données à partir des capteurs.
- **Capteurs** : DHT11, LDR, ACS712 et diviseur de tension.
- **Firebase** : stockage des données.
- **Python et TensorFlow** : analyse des données et détection des anomalies avec un modèle Conv1D.
- **Flutter** : développement de l'application mobile.

## Architecture
ESP32 → Firebase Realtime Database → Modèle IA (Conv1D) → Firestore → Application mobile Flutter.

## Structure du projet
- `IoT/` : code de collecte et de transmission des données avec ESP32.
- `AI/` : notebook Python pour l'analyse des données et la détection des anomalies.

## Objectif
Surveiller les paramètres d'un système photovoltaïque, analyser son fonctionnement et détecter automatiquement les éventuelles anomalies.
