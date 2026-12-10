# 🗺️ Roadmap de Développement — United Harvest

Cette roadmap découpe la production en **4 itérations incrémentales**. Chaque itération aboutit à une version jouable et testable dans Unreal Engine 5, en partant de la boucle minimale (*Core Gameplay Loop*) sur l'île principale de **Val-Oubli** jusqu'au déploiement des **Ponts Célestes** et l'exploration des îles flottantes voisines.

---

## 🚀 Itération 1 — Prototype Core Loop (MVP)
**Objectif :** Boucler le cycle fondamental du jeu (`Explorer Val-Oubli -> Ramasser -> Parler à un PNJ -> Valider une demande`) sur l'île centrale (*Greybox* entourée de nuages).

* **1.1 Contrôleur, Caméra & Sécurité Chute (C++ / Enhanced Input)**
  * [ ] Implémentation du `Character` de base (déplacements, sprint, saut léger, rotation fluide orientée vers le mouvement).
  * [ ] Gestion des bords de falaise / vide céleste : système de détection de chute dans les nuages (*KillZ* / volume de courant ascendant ramenant automatiquement le joueur sur la terre ferme sans Game Over).
  * [ ] Configuration de la caméra (vue 3ème personne / angle légèrement plongeant offrant une vue dégagée sur le village et l'horizon de l'archipel).
  * [ ] Mise en place des contextes d'entrées (*Input Mapping Context*) : déplacement, interaction, ouverture d'inventaire.
* **1.2 Système d'Interaction Générique (C++)**
  * [ ] Création d'une interface C++ `IInteractable` (détection par sphère ou tracé devant le joueur).
  * [ ] Affichage d'un widget contextuel simple à l'écran (*"Appuyer sur [E] pour ramasser / parler"*).
* **1.3 Inventaire & Ressources (C++ / DataAssets)**
  * [ ] Création d'une classe `UItemDataAsset` (ID, nom, icône, catégorie, pile max).
  * [ ] Développement d'un composant d'inventaire (`UInventoryComponent`) attaché au joueur (ajout, retrait, vérification de quantité).
  * [ ] Création de l'acteur ramassable générique (`APickupItem`) et placement de ressources de test sur l'île centrale (ex: *Bois d'altitude*, *Pierre d'ancrage*).
* **1.4 PNJ & Validation de Demande (Blueprints)**
  * [ ] Création d'un acteur PNJ de test (*Gaston*, Maître des Ponts) implémentant `IInteractable`.
  * [ ] Système de demande simple : vérification de l'inventaire du joueur -> retrait des objets requis -> validation de l'état de la quête.
  * [ ] Interface UI minimale (UMG) pour afficher la demande et l'inventaire.

> **Critère de validation (Definition of Done) :** Le joueur peut parcourir l'île de Val-Oubli (et être remonté par les vents s'il tombe dans le vide), ramasser 10 bois d'altitude et 5 pierres d'ancrage, parler à Gaston, lui remettre les ressources et valider la demande.

---

## 🏡 Itération 2 — Évolution de Val-Oubli & Aménagement
**Objectif :** Donner vie à l'île centrale en connectant les demandes accomplies à la résonance du **Cristal Central**, à la transformation visuelle du port aérien et à la personnalisation de l'espace.

* **2.1 Gestionnaire de l'Archipel & Score de Vitalité (C++ Subsystem)**
  * [ ] Création d'un `UWorldSubsystem` (`UArchipelagoManagerSubsystem`) centralisant l'avancement global de Val-Oubli.
  * [ ] Calcul dynamique du **Score de Vitalité** (basé sur les quêtes validées et les objets placés) alimentant l'intensité visuelle du *Cristal Central* et gérant le passage entre les Paliers (0 à 3).
* **2.2 Transformation Progressive de l'Île & Ponts Célestes (Blueprints)**
  * [ ] Création d'acteurs évolutifs (`AVillageLandmark`) capables de changer d'état visuel (ex: *Scierie des Cimes en ruine* -> *Scierie réparée*, *Quai d'amarre brisé* -> *Quai fonctionnel*).
  * [ ] Création des acteurs **Ponts Célestes** (`ASkyBridge`) : ponts d'éther ou de bois suspendu qui se déploient physiquement entre Val-Oubli et les îles voisines lorsqu'un palier est atteint.
* **2.3 Mode Aménagement / Décoration (C++ / Blueprints)**
  * [ ] Création d'un mode construction activable dans les zones aménageables de l'île.
  * [ ] Système de prévisualisation (*Ghost Mesh* vert/rouge selon la validité du placement, alignement sur grille souple, rotation).
  * [ ] Fonctionnalités de pose, déplacement et rangement dans l'inventaire d'objets décoratifs (lanternes à éther, clôtures de falaise, bancs, jardins suspendus).
  * [ ] Ajout d'un bonus au *Score de Vitalité* lors de la pose d'aménagements.

> **Critère de validation (Definition of Done) :** Terminer la demande de Gaston répare sa scierie, ravive la lueur du Cristal Central et débloque le mode aménagement permettant de poser des lanternes à éther et des clôtures sur la place du Phare.

---

## ⚔️ Itération 3 — Traversée des Îles, Outils & Touche "Rune Factory"
**Objectif :** Étendre l'exploration vers les îles flottantes environnantes via les Ponts Célestes, introduire la récolte active avec outils et les créatures aériennes.

* **3.1 Système d'Outils & Récolte Active (C++ / Blueprints)**
  * [ ] Équipement d'outils en main (Hache, Pioche, Arrosoir céleste, Épée courte).
  * [ ] Création de nœuds de ressources destructibles/récoltables (arbres des cimes à abattre, filons de minerai d'éther à miner, buissons de nuages) remplaçant le simple ramassage au sol pour les ressources avancées.
  * [ ] Système d'endurance (Stamina) simple lié à l'utilisation des outils.
* **3.2 Nouvelles Îles Flottantes & Déblocage par Paliers (Level Design)**
  * [ ] Création de **l'Île de la Canopée** (accessible après déploiement du Pont Céleste Ouest au Palier 1) avec ressources de rang 2 (*Graines célestes*, *Champignons des nuages*).
  * [ ] Préparation de **l'Île des Carrières Souterraines** (îlot rocheux creux débloqué au Palier 2).
* **3.3 Combat Léger & Créatures Aériennes (AI / Blueprints)**
  * [ ] Implémentation d'un système de dégâts basique (`ApplyDamage`, points de vie du joueur et des créatures).
  * [ ] Création de 1 à 2 créatures sauvages simples (IA basique : patrouille sur l'îlot, détection, attaque simple) gardant les ressources rares sur l'Île de la Canopée.
  * [ ] Système de rapatriement à la Taverne du Phare en cas d'épuisement (perte de temps ou d'énergie, sans Game Over punitif).
  * **3.4 Apprivoisement & Compagnons de Combat (C++ / AI)**
  * [ ] Création d'un composant `UTameableComponent` sur les créatures sauvages (affinité, régime alimentaire, statistiques de combat).
  * [ ] Système d'apprivoisement par don d'objet (offrir une *Friandise d'éther* ou un ingrédient favori pendant une rencontre pour recruter la créature).
  * [ ] IA de compagnon suiveur (`ACompanionAIController`) : suit le joueur à travers les Ponts Célestes et attaque automatiquement les ennemis proches.

> **Critère de validation (Definition of Done) :** Le joueur traverse le Pont Céleste Ouest, explore l'Île de la Canopée, récolte des ressources avec ses outils, apprivoise une créature sauvage avec une friandise et combat à ses côtés.

---

## 🧑‍🤝‍🧑 Itération 4 — Vie Sociale, Grange Céleste & Polissage
**Objectif :** Intégrer les 7 habitants clés (incluant Bram), automatiser l'agriculture grâce aux monstres apprivoisés et consolider la boucle complète avec sauvegarde.

* **4.1 Intégration des 7 Habitants Piliers (DataTables)**
  * [ ] Mise en place des DataTables pour les 7 PNJ (*Gaston, Éléonore, Marcus, Mireille, Soren, Lina, Bram*) avec leurs demandes simultanées et récompenses associées (plans de construction, améliorations d'outils, ouverture de la Taverne, carte des îles, Grange Céleste).
  * [ ] Routine quotidienne basique des PNJ (déplacement entre leur atelier et la place du Phare selon l'heure ou le palier du village) et apparition du dirigeable marchand au Palier 2.
* **4.2 Grange Céleste & Automatisation Agricole (C++ / Blueprints)**
  * [ ] Construction/réparation de la **Grange Céleste** avec **Bram** (hébergement des créatures apprivoisées, gestion de leur moral/faim).
  * [ ] Système d'assignation de tâches : assigner un monstre à une parcelle agricole (arrosage quotidien, désherbage, récolte automatique déposée dans un coffre communal).
* **4.3 Système d'Affinité & Sauvegarde de l'Archipel**
  * [ ] Jauge d'amitié par habitant (augmente en accomplissant leurs demandes ou en leur offrant leurs objets favoris).
  * [ ] Système de sauvegarde complet (`USaveGame`) enregistrant l'inventaire, l'avancement des demandes, l'état des Ponts Célestes, le Palier du Cristal Central, les meubles posés ainsi que les monstres apprivoisés et leurs assignations agricoles.
* **4.4 Polish UI/UX & Ambiance Aérienne**
  * [ ] Carnet de suivi (Quêtes actives, liste des habitants, registre des monstres de la Grange, carte céleste de Soren).
  * [ ] Intégration sonore et atmosphérique (vent d'altitude, résonance cristalline évolutive selon le palier, musiques d'ambiance, bruitages d'outils et de construction).

> **Critère de validation (Definition of Done) :** Une session complète peut être sauvegardée et rechargée ; le joueur peut accomplir les demandes des 7 habitants, gérer ses monstres à la Grange Céleste pour entretenir ses champs et ouvrir le passage vers le **Sanctuaire Céleste** (Palier 3).