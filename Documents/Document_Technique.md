# Document Technique
## Architecture du projet
Ce projet est réalisé de manière modulaire, ce qui sépare la logique de gameplay, les systèmes d'interaction, la physique et la présentation.

La structure principale est : 
- **Le joueur** : Il contient les mouvements du joueur, gère les inputs et s'occupe des interactions spécifiques au joueur.
- **Environnement** : Il contient les objets interactifs et les éléments des niveaux.
- **Système d'interaction** : Donne une interface commune pour détecter et interagir avec les différents objets.
- **UI/Présentation** : Gère tout ce qui tient aux éléments de l'UI, aux prompts et aux éléments de feedback.

Cette séparation garde les systèmes réutilisables et fait que chaque composant individuel soit plus simple à tester et à maintenir.

## Les Blueprints Principaux
### Le BP_Player
Dans le Player, on y trouve les différentes actions de base telles que le déplacement et la caméra, mais aussi la gestion de l'inventaire et l'apparition d'objets en main en fonction de la hotbar, l'initialisation du gestionnaire d'interaction et la fonction pour lancer des objets.

<img width="619" height="580" alt="United_Harvest - Unreal Editor 18_09_2026 14_02_14" src="https://github.com/user-attachments/assets/f8c93bee-1480-4c03-84ee-4a4c39e76746" />
<img width="1806" height="379" alt="United_Harvest - Unreal Editor 18_09_2026 14_02_07" src="https://github.com/user-attachments/assets/efb018f8-6411-4133-a62c-5e6254087e2a" />
<img width="1348" height="590" alt="United_Harvest - Unreal Editor 18_09_2026 14_01_59" src="https://github.com/user-attachments/assets/4cd07b07-9a73-45f8-8dd6-2a7eb8315174" />

### Objet interactif
Il y a deux types d'objets interactifs : ceux qui peuvent être dans l'inventaire et ceux qui ne le peuvent pas. Que ce soit l'un ou l'autre, ils sont tous liés à l'interface d'interaction, BPI_Interact, mais ceux qui peuvent être dans l'inventaire sont tous des enfants du BP_BaseItem et ont une variable contenant les infos de l'item, créée avec la structure S_ItemInfo.

<img width="1155" height="371" alt="United_Harvest - Unreal Editor 18_09_2026 14_08_55" src="https://github.com/user-attachments/assets/de855aab-d9d2-4794-9b6d-6d207583bac5" />
<img width="1105" height="612" alt="United_Harvest - Unreal Editor 18_09_2026 14_10_42" src="https://github.com/user-attachments/assets/9ac074b6-e466-42a2-8753-ef69dff0215d" />
<img width="1627" height="365" alt="United_Harvest - Unreal Editor 18_09_2026 14_10_32" src="https://github.com/user-attachments/assets/d27c6a19-75df-4704-acb8-f72006b9a0ef" />

### Inventaire 
L'inventaire est un composant rattaché au joueur qui permet de vérifier le statut des objets quand on essaye d'en rajouter un. La gestion des objets s'effectue via une base de données qui contient les infos de tous les objets, et deux énumérateurs pour l'ID des objets et pour le type.

<img width="570" height="433" alt="United_Harvest - Unreal Editor 18_09_2026 14_20_41 (2)" src="https://github.com/user-attachments/assets/82c1d8ea-9290-4aa1-b29e-3a9bdcc735b1" />

### BP_InteractChecker 
Le gestionnaire d'interaction est une collision box qui suit une grille basée sur le joueur et vérifie si un objet doit réagir à un objet en main ou à une simple interaction. Cela permet d'avoir différents types d'interaction en fonction de la situation.

<img width="1289" height="542" alt="United_Harvest - Unreal Editor 18_09_2026 14_29_33" src="https://github.com/user-attachments/assets/17a11aad-e7ac-463a-801b-2b2f1d521a06" />

## Systeme d'interaction
```mermaid
graph TD;
Player-->Interaction;
Player-->Utilisation;
Interaction-->InteractChecker;
Utilisation-->InteractChecker;
InteractChecker-->ObjetInteractif;
ObjetInteractif-->ActionInteraction;
ObjetInteractif-->ActionUtilisation
```
## Système Physique
La seule fonction physique développée est le lancer d'objet, fait avec une impulsion.

## Choix Technique Principaux

**Utilisation d'une interface plutôt que d'un système de cast direct :**
Ce choix permet de séparer complètement le joueur des objets avec lesquels il interagit. Le joueur n'a pas besoin de connaître le type exact de l'objet en face de lui : il appelle uniquement l'interface, et chaque objet définit son propre comportement.

**Héritage via BP_BaseItem pour les objets ramassables :**
Tous les objets pouvant aller dans l'inventaire héritent d'une base commune contenant la structure S_ItemInfo. Cela évite la duplication de logique entre les différents items et centralise les informations à un seul endroit.

**Gestion de l'inventaire par Data Base + Enumérateurs :**
Plutôt que de stocker les informations des objets directement sur chaque instance, l'inventaire s'appuie sur une base de données centralisée couplée à deux enums (ID et type d'objet). Ce système facilite l'équilibrage, la correction de bugs et l'ajout de nouveaux objets, puisque toute l'information est regroupée à un seul endroit plutôt que dispersée entre plusieurs Blueprints.

**BP_InteractChecker basé sur une grille de collision :**
Le choix d'une collision box suivant une grille liée au joueur (plutôt qu'un simple raycast ou une sphère de détection) permet de gérer plusieurs cas d'interaction en fonction de la position relative des objets, et de différencier facilement une interaction simple d'une interaction avec un objet en main.

## Système de dialogue
### Pourquoi le système a été changé
Le premier système de dialogue était entièrement en Blueprint : `BP_TestInteractNPC` créait le widget `UI_Dialogue`, qui affichait un simple tableau de textes stocké dans le PNJ. Ce système avait plusieurs limites :
- **Les textes étaient dans le Blueprint du PNJ** : chaque nouveau dialogue demandait de modifier un Blueprint, et les textes étaient dispersés entre plusieurs PNJ.
- **Pas de choix ni de conditions** : le joueur ne pouvait que faire défiler les lignes, sans répondre, et le dialogue ne pouvait pas changer selon ce qui s'était déjà passé.
- **Aucun lien avec les autres systèmes** : impossible de lancer une quête depuis un dialogue ou de se souvenir d'une réponse dans la sauvegarde.
- **Pas de contrôle du joueur** : il pouvait continuer à bouger pendant la discussion.

Il a donc été remplacé par un système en C++ piloté par les données, qui existait déjà dans le projet mais n'était utilisé par aucun PNJ. Il a été terminé puis branché sur un nouveau PNJ, `BP_DialogueNPC`.

<img width="1080" height="560" alt="dialogue_pnj_vache" src="https://github.com/user-attachments/assets/378210cb-0608-42c9-953b-86c2b795a118" />

### Fonctionnement
- **Les données** sont dans 4 DataTables (`DT_Dialogues`, `DT_DialogueLines`, `DT_DialogueChoices`, `DT_DialogueSpeakers`), qui peuvent être générées depuis des fichiers JSON. Écrire un dialogue ne demande plus de toucher à un Blueprint.
- **`UDialogueSubsystem`** est le moteur : il lit les tables, gère les lignes, les choix, les flags (avec des conditions « requis » ou « interdit ») et les événements, ouvre et ferme le widget et bloque le joueur.
- **`UDialogueComponent`** se pose sur n'importe quel PNJ. Il suffit de renseigner son `DialogueID`. Le PNJ appelle `Interact` sur ce composant depuis l'interface `BPI_Interact`, comme les autres objets interactifs.
- **`UDialogueBoxWidget`** affiche le nom, le portrait, le texte et les boutons de choix.

<img width="1816" height="382" alt="dialogue_dt_dialoguelines" src="https://github.com/user-attachments/assets/917f7207-9bfb-48c5-9205-b56cdc4bed52" />
<img width="1980" height="1150" alt="dialogue_bp_dialoguenpc" src="https://github.com/user-attachments/assets/bd4323ae-180d-4239-8800-35e8edb6cb00" />
<img width="1522" height="580" alt="dialogue_boite_en_jeu" src="https://github.com/user-attachments/assets/e186a965-2087-4427-ad8f-bd077bee96ab" />

```mermaid
graph TD;
Player-->InteractChecker;
InteractChecker-->BP_DialogueNPC;
BP_DialogueNPC-->DialogueComponent;
DialogueComponent-->DialogueSubsystem;
DialogueSubsystem-->DataTables;
DialogueSubsystem-->DialogueBoxWidget;
DialogueSubsystem-->DialogueInputLock;
DialogueBoxWidget-->DialogueKeyBindings;
```

### Choix techniques
**Données séparées de la logique :** les textes, choix et personnages sont dans des DataTables. Ajouter ou corriger un dialogue ne touche jamais au code ni aux Blueprints, ce qui suit la même logique que la base de données des objets.

**Un composant plutôt qu'un PNJ spécifique :** n'importe quel acteur devient un personnage qui parle en ajoutant `UDialogueComponent`. Pour créer un nouveau PNJ, on duplique `BP_DialogueNPC` et on change son `DialogueID`.

**Une fonction par fichier :** les touches (`DialogueKeyBindings` : 1 à 9 pour choisir, E, Espace ou Entrée pour continuer) et le blocage du joueur (`DialogueInputLock`) sont chacun dans leur propre fichier. Changer les touches ou la façon de bloquer le joueur ne touche pas au reste du système.

**Flags et événements :** les réponses du joueur activent des flags qui conditionnent les dialogues suivants (par exemple, un nouveau choix apparaît après avoir accepté la quête), et des événements (`Event_QuestPotatoStart`) pourront être écoutés par le futur système de quêtes. Les flags sont pris en charge par le système de sauvegarde.

## Système de labour et de semis
### Fonctionnement
Avec la houe sélectionnée dans la hotbar, l'action Utiliser fait apparaître un champ labouré (`BP_TilledSoil`) sur la case visée par le `BP_InteractChecker`. Avec une graine sélectionnée, l'action Utiliser sème la plante dans ce champ, et la plante passe seule par ses stades de croissance (les 5 stades de la patate).

<img width="1760" height="460" alt="farming_champs_stades_patate" src="https://github.com/user-attachments/assets/c97e4742-5bb3-4d4d-a2a4-b13754b36bad" />

```mermaid
graph TD;
BP_Player-->FarmingComponent;
FarmingComponent-->FarmPlotSubsystem;
FarmingComponent-->TilledSoilActor;
FarmingComponent-->CropDataAsset;
TilledSoilActor-->FarmPlotSubsystem;
TilledSoilActor-->CropActor;
CropActor-->CropDataAsset;
```

| Classe | Rôle |
|---|---|
| `UFarmingComponent` | Sur le joueur : décide quoi faire selon l'objet sélectionné (houe : labourer, graine : semer). |
| `UFarmPlotSubsystem` | Registre des cases labourées, une par case de la grille. |
| `ATilledSoilActor` | Une case de champ labouré, qui accepte une plante. |
| `ACropActor` | Une plante qui change de stade avec le temps. |
| `UCropDataAsset` | Les données d'une culture : graine, stades, durées. |

<img width="2020" height="790" alt="farming_bp_player_farminguse" src="https://github.com/user-attachments/assets/971efe4e-2d93-4326-b80b-8e5fe38d0167" />

### Pourquoi le système a été fait ainsi
**Le labour part du joueur et non d'un objet du monde :** le `BP_InteractChecker` envoie `Use` seulement à un acteur déjà présent dans la case. Sur un sol vide, il n'y a aucun acteur à qui l'envoyer. Le labour est donc géré par un composant sur le joueur, `UFarmingComponent`.

**L'objet est lu dans la hotbar et non dans la main :** seuls les outils apparaissent en main. Une graine n'y est jamais. Le système se base donc sur la classe de l'objet sélectionné dans la hotbar, ce qui fonctionne pour la houe comme pour les graines.

**La même grille que le BP_InteractChecker :** le champ utilise la même grille de 100 cm, donc il apparaît exactement dans la case surlignée.

**Une responsabilité par classe :** chaque classe ne connaît que ce dont elle a besoin. L'inventaire n'est jamais touché par le C++ : le composant renvoie un résultat (`Planted`) et c'est `BP_Player` qui retire la graine, comme il le fait déjà ailleurs.

**Les cultures sont des données :** chaque culture est un Data Asset (`DA_Crop_Patate`) qui relie une graine à ses stades. Ajouter une nouvelle plante revient à créer un Data Asset, sans écrire de code.

<img width="1946" height="1292" alt="farming_da_crop_patate" src="https://github.com/user-attachments/assets/746fb229-04a2-4793-9927-da326a6b8f08" />

**Un registre plutôt que des collisions :** `UFarmPlotSubsystem` retrouve le champ d'une case directement, sans recherche dans le niveau. Il sert aussi au système de sauvegarde pour enregistrer les champs et leurs plantes.

**Des timers plutôt que le Tick :** chaque plante programme son prochain stade avec un timer, donc rien n'est calculé à chaque image.

### Évolution prévue : le temps de jeu
Pour l'instant, la croissance des plantes se fait en **temps réel** : chaque stade dure un nombre de secondes défini dans le Data Asset (10 secondes par stade pour les tests). Ce fonctionnement est **temporaire**.

Le système sera modifié pour fonctionner avec un **système de temps interne au jeu** (heures et jours du jeu). Les durées des stades seront alors exprimées en temps de jeu (par exemple en jours), et les plantes avanceront quand le temps du jeu avance, au lieu d'utiliser leur propre timer. Cela permettra :
- de faire pousser les plantes au rythme des journées, et de les faire avancer pendant le sommeil du joueur ;
- de garder une croissance cohérente après un chargement de sauvegarde (aujourd'hui, une plante reprend au début de son stade).

Ce changement restera limité : le passage au stade suivant est déjà isolé dans `ACropActor`, et les durées sont dans `UCropDataAsset`. Le reste du système (labour, semis, registre des champs) n'aura pas besoin d'être modifié.

### Évolution prévue : l'arrosage
Un **système d'arrosage** est prévu. Le joueur arrosera les champs labourés avec un outil (un arrosoir), et l'état « arrosé » sera porté par chaque case de champ (`ATilledSoilActor`). Les plantes avanceront seulement si leur champ a été arrosé.

Il s'appuiera sur l'architecture existante :
- l'arrosoir sera reconnu par `UFarmingComponent`, comme la houe, sans nouveau câblage dans `BP_Player` ;
- les champs sont déjà retrouvés par case grâce à `UFarmPlotSubsystem` ;
- l'état arrosé sera ajouté au module de sauvegarde du farming.

Il ira de pair avec le temps de jeu : un champ arrosé le restera jusqu'à la fin de la journée de jeu.

## Ennemis
### Fonctionnement actuel
Les ennemis héritent de `BP_BaseEnemy` (un Pawn). Il contient :
- un **`HealthComponent`** (C++) qui gère les PV en entiers. Il retire seul des PV quand l'ennemi reçoit un *Apply Damage*, et prévient le Blueprint avec `OnHealthChanged` et `OnHealthDepleted`. À 0 PV, l'ennemi est détruit ;
- une **`HitBox`** et la fonction **`AttackCheck`**, qui inflige `AttackDamage` au joueur s'il est à portée (`AttackRange`), avec un temps de recharge (`AttackCooldown`) ;
- les **statistiques** (`AttackDamage`, `AttackRange`, `AttackCooldown`, PV max) réglées directement dans le Blueprint ou sur le composant.

```mermaid
graph TD;
BP_BaseEnemy-->HealthComponent;
BP_BaseEnemy-->AttackCheck;
AttackCheck-->Player;
Player-->HealthComponent;
HealthComponent-->Mort;
```

Ce fonctionnement suffit pour un ennemi de test, mais chaque nouvel ennemi demande un Blueprint enfant avec ses valeurs réglées à la main. L'équilibrage est donc dispersé entre plusieurs Blueprints, et il n'existe ni drops, ni niveaux d'ennemi.

### Évolution prévue : passage sur une base de données
Les ennemis seront **revus** pour fonctionner comme les objets de l'inventaire : une **base de données** (DataTable) avec une ligne par type d'ennemi, identifiée par un énumérateur d'ID. `BP_BaseEnemy` lira sa ligne au moment de son apparition, au lieu de porter ses propres valeurs.

Chaque ligne contiendra notamment :
- **les statistiques de base** : PV, dégâts d'attaque, portée, temps de recharge, vitesse, distance de détection ;
- **un multiplicateur par niveau** : un même ennemi pourra apparaître à différents niveaux, et ses statistiques seront multipliées selon son niveau, sans créer un nouvel ennemi ;
- **les drops** : la liste des objets que l'ennemi peut lâcher à sa mort, avec pour chacun une chance et une quantité. Les objets lâchés viendront de la base de données des objets (`DT_ItemData`) ;
- **d'autres informations** : le mesh, et ce qui sera ajouté plus tard (sons, effets, expérience…).

Ce choix reprend la logique déjà utilisée pour les objets :
- tout l'équilibrage est **regroupé au même endroit**, et se modifie sans toucher aux Blueprints ;
- ajouter un ennemi revient à **ajouter une ligne** dans la base de données ;
- chaque rôle reste **séparé** : la base de données décrit les ennemis, le `HealthComponent` gère les PV, et le calcul des drops sera une fonction à part, appelée à la mort de l'ennemi.

La classe C++ `ABaseenemy`, qui n'est utilisée par aucun Blueprint, sera supprimée ou remplacée au moment de cette refonte.
