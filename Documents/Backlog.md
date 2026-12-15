# 📊 Partie 3 — Backlog & Score de Productivité (Effort)

Ce backlog recense l'ensemble des **User Stories (US)** techniques et gameplay découlant de la roadmap de **United Harvest** (Unreal Engine 5 — Architecture hybride C++ / Blueprints).

### 📏 Échelle d'Estimation (Score de Productivité / Effort)
L'estimation suit une suite de Fibonacci adaptée au développement solo/petite équipe sous UE5 :
* **1 pt — Très rapide :** Quelques heures (configuration simple, UI basique, Asset).
* **2 pts — Simple :** 1 à 2 jours (logique isolée, interface C++, volume de détection).
* **3 pts — Moyen :** 3 à 4 jours (système complet avec interactions multiples, IA simple).
* **5 pts — Complexe :** ~1 semaine (système central persisté, gestion d'états multiples, IA compagnon/travail).
* **8 pts — Très complexe :** ~2 semaines (système dynamique avec prévisualisation, collisions et sauvegarde spatiale).

---

## 📋 Tableau Complet du Backlog

| ID | Itération | User Story / Feature | Catégorie | Stack UE5 | Score (Effort) | Priorité | Dépendances |
| :--- | :---: | :--- | :--- | :--- | :---: | :---: | :--- |
| **US-01** | It. 1 | **Contrôleur & Caméra Céleste :** Déplacements du personnage, saut, sprint, caméra plongeante et entrées via *Enhanced Input*. | Core | C++ / BP | **2** | Critique | — |
| **US-02** | It. 1 | **Sécurité Chute & Courants Ascendants :** Volume sous les îles remontant automatiquement le joueur sur la terre ferme s'il tombe dans les nuages. | Core | C++ / BP | **1** | Haute | US-01 |
| **US-03** | It. 1 | **Interface d'Interaction Générique :** Interface C++ `IInteractable` avec détection de proximité et widget contextuel (*"[E] Interagir"*). | Core | C++ / UMG | **2** | Critique | US-01 |
| **US-04** | It. 1 | **Système d'Inventaire & DataAssets :** Classe `UItemDataAsset`, composant `UInventoryComponent` (empilement, ajout/retrait) et UI d'inventaire. | Gameplay | C++ / UMG | **5** | Critique | — |
| **US-05** | It. 1 | **Ressources Ramassables au Sol :** Acteur `APickupItem` générique pour les ressources de base (*Bois d'altitude*, *Pierre d'ancrage*). | Gameplay | C++ / BP | **1** | Critique | US-03, US-04 |
| **US-06** | It. 1 | **PNJ & Système de Demandes Libres :** Acteur PNJ, structure de quête libre (vérification inventaire -> remise d'objets -> validation) et UI de dialogue. | Gameplay | C++ / BP | **5** | Critique | US-03, US-04 |
| **US-07** | It. 2 | **Gestionnaire de l'Archipel & Score de Vitalité :** `UArchipelagoManagerSubsystem` calculant la vitalité de Val-Oubli, l'état du Cristal Central et les Paliers (0 à 3). | Core | C++ | **3** | Haute | US-06 |
| **US-08** | It. 2 | **Bâtiments Évolutifs & Ponts Célestes :** Acteurs `AVillageLandmark` (ruine -> réparé) et `ASkyBridge` (déploiement physique reliant les îles au changement de palier). | Environnement | BP | **5** | Haute | US-07 |
| **US-09** | It. 2 | **Mode Aménagement / Décoration :** Placement libre sur grille souple avec *Ghost Mesh* (vert/rouge), rotation, retrait et bonus au Score de Vitalité. | Environnement | C++ / BP | **8** | Haute | US-04, US-07 |
| **US-10** | It. 3 | **Système d'Outils & Stamina :** Équipement en main (Hache, Pioche, Arrosoir, Épée) et gestion d'endurance liée aux actions. | Gameplay | C++ / BP | **3** | Moyenne | US-01, US-04 |
| **US-11** | It. 3 | **Nœuds de Récolte Active :** Ressources destructibles/récoltables sur les îles (arbres des cimes, filons d'éther) nécessitant le bon outil. | Gameplay | BP | **3** | Moyenne | US-05, US-10 |
| **US-12** | It. 3 | **Système de Combat & Créatures Aériennes :** Gestion des dégâts/PV (`ApplyDamage`), IA basique (patrouille/attaque) et rapatriement à la Taverne en cas de KO. | Gameplay / IA | C++ / BP | **5** | Moyenne | US-10 |
| **US-13** | It. 3 | **Level Design des Îles Périphériques :** Création de *l'Île de la Canopée* (Palier 1) et *l'Île des Carrières Souterraines* (Palier 2) avec spawns dédiés. | Level Design | UE5 Editor | **5** | Moyenne | US-08, US-11 |
| **US-18** | It. 3 | **Apprivoisement & IA Compagnon de Combat :** `UTameableComponent`, don de friandises pour recruter un monstre, suivi du joueur sur les îles et attaque automatique des ennemis. | Gameplay / IA | C++ / BP | **5** | Haute | US-12 |
| **US-14** | It. 4 | **Intégration des 7 Habitants Piliers :** Implémentation via DataTables de Gaston, Éléonore, Marcus, Mireille, Soren, Lina et Bram avec récompenses uniques (plans, outils, carte, grange). | Narrative / BP | BP / DT | **3** | Haute | US-06, US-08 |
| **US-19** | It. 4 | **Grange Céleste & Travail des Champs :** Bâtiment d'accueil des monstres, UI d'assignation aux parcelles agricoles (arrosage/récolte auto) et intégration de Bram. | Gameplay / IA | C++ / BP | **5** | Haute | US-14, US-18 |
| **US-15** | It. 4 | **Routine PNJ, Affinité & Dirigeable Marchand :** Déplacements quotidiens des habitants, jauge d'amitié (cadeaux) et arrivée du marchand volant au Palier 2. | Gameplay / IA | BP | **3** | Basse | US-07, US-14 |
| **US-16** | It. 4 | **Système de Sauvegarde Complet (`USaveGame`) :** Sérialisation de l'inventaire, des demandes, de l'état des Ponts Célestes, du Cristal, des meubles posés et des monstres apprivoisés. | Core | C++ | **5** | Haute | US-07, US-09, US-19 |
| **US-17** | It. 4 | **Carnet de Suivi, Carte Céleste & Polish Audio :** UI du carnet (quêtes, affinités, registre des monstres, carte de Soren) et ambiance sonore évolutive selon le palier. | UI / Audio | UMG / BP | **3** | Basse | US-14, US-19 |

---

## 📈 Synthèse de la Charge par Itération

| Itération | Nombre de US | Charge Totale (Points) | Objectif Principal |
| :--- | :---: | :---: | :--- |
| **Itération 1 — Prototype MVP** | 6 US | **16 pts** | Boucle minimale jouable sur l'île centrale |
| **Itération 2 — Évolution & Aménagement** | 3 US | **16 pts** | Cristal Central, Ponts Célestes et Housing |
| **Itération 3 — Exploration, Combat & Dressage** | 5 US | **21 pts** | Outils actifs, îles flottantes, combat et compagnons apprivoisés |
| **Itération 4 — Vie Sociale, Grange & Finition** | 5 US | **19 pts** | 7 PNJ complets, agriculture automatisée par monstres, sauvegarde et polish |
| **TOTAL PROJET** | **19 US** | **72 pts** | **Version Alpha complète jouable** |