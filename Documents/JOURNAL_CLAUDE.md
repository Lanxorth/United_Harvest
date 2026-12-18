# Journal des aides de Claude — United Harvest

Ce journal garde une trace de chaque aide ou changement fait par Claude dans le projet.
Chaque entrée indique : ce qui a été fait, les fichiers et assets touchés, les sauvegardes d'origine, et ce qui reste à faire.
Les entrées les plus récentes sont en bas.

---

## Labour à la houe et semis (système Farming)

**Ce qui a été fait**
- Écrit un système de labour et de semis en C++ (dossier `Farming/`) : avec la houe sélectionnée dans la hotbar, Use crée un champ labouré sur la case visée (grille de 100 cm) ; avec une graine, Use la sème dans un champ libre, et la plante passe seule ses 5 stades.
- Guide détaillé de chaque fichier et de l'intégration : `GUIDE_Labour_Semis.md` (fichiers du projet Claude, dossier `farming/`).
- BN a compilé (OK). Création des nouveaux assets, puis branchement dans `BP_Player` avec l'accord de BN. Testé en simulation : labour, semis et croissance OK.
- Correctif : `FarmingUse` lisait `HotbarSelected` de `BP_Player` (toujours 0) au lieu de celui de `PlayerHUD`.

**Fichiers C++ ajoutés** (`Source/United_Harvest/{Public,Private}/Farming/`)
- `FarmingTypes.h`, `FarmingComponent.h/.cpp`, `FarmPlotSubsystem.h/.cpp`, `TilledSoilActor.h/.cpp`, `CropActor.h/.cpp`, `CropDataAsset.h`

**Assets créés**
- `World/Farming/M_TilledSoil`, `World/Farming/BP_TilledSoil`, `World/Farming/DA_Crop_Patate` (5 stades, 10 s par stade pour tester)
- `Items/Seeds/BP_PotatoSeed` (ID `PotatoSeed`, type `Seed`)

**Assets existants modifiés**
- `BP_Player` : composant `Farming` + fonction `FarmingUse`, appelée au début de `IA_Use` (la chaîne existante n'a pas changé).
- `E_ItemID` : entrée `PotatoSeed` (ajoutée par BN à la main). `E_ItemType` avait déjà `Seed`.
- `DT_ItemData` : nouvelle ligne `PotatoSeed`.

**Sauvegardes d'origine**
- `Saved/DT_ItemData_backup_before_seed.json`

**Reste à faire**
- Tester en jeu après le correctif de `FarmingUse` : ramasser la houe, la sélectionner, Use sur une case.
- Sur l'instance `BP_PotatoSeed` du niveau : mettre un mesh sur le composant `StaticMesh` et supprimer le composant `Cube`, sinon la graine ne peut pas être ramassée.
- Régler la durée des stades dans `DA_Crop_Patate` (10 s = valeur de test).

---

## Finir le système de dialogue

**Ce qui a été fait**
- Audit : le moteur C++ (`UDialogueSubsystem`, `UDialogueComponent`, widgets, `UDialogueSettings`) et les DataTables (dialogue de test `NPC_Test_Intro`) existaient et compilaient, mais aucun PNJ ne les utilisait.
- Avec l'accord de BN (plan complet) : clavier (1–9 pour choisir, E/Espace/Entrée pour continuer), portrait dans la boîte de dialogue, blocage du mouvement et de la caméra pendant un dialogue, nouveau PNJ de test.

**Fichiers C++ ajoutés** (`Source/United_Harvest/{Public,Private}/Dialogue/`)
- `DialogueKeyBindings.h/.cpp` : traduit une touche en action de dialogue (seul endroit à changer pour les touches).
- `DialogueInputLock.h/.cpp` : `Lock(PC)` / `Unlock()` du mouvement et de la caméra.

**Fichiers C++ modifiés**
- `DialogueWidgetBase` : `NativeOnKeyDown`, widget focusable, option `bHandleKeyboard`.
- `DialogueBoxWidget` : portrait (`PortraitSize`), fonctions `RebuildChoices` et `UpdatePortrait`, texte d'aide contextuel.
- `DialogueSettings` : case `bLockPlayerMovement` (Project Settings > Game > Dialogue).
- `DialogueSubsystem` : appelle le verrou au début et à la fin, `Deinitialize()`, `GetLocalPlayerController()`.

**Assets créés / modifiés**
- Créé `World/NPC/BP_DialogueNPC` (vache, collision Interact, `DialogueID = NPC_Test_Intro`).
- `Lvl_OverworldMap` : instance `DialogueNPC_Test` placée en (400, 0, 50).

**Sauvegardes d'origine**
- `Saved/DialogueBackup_20261218/` (fichiers d'origine) et `Saved/dialogue_changes.diff` (diff complet).

**Reste à faire**
- Compiler (éditeur fermé).
- Dans `BP_DialogueNPC` : ajouter l'interface `BPI_Interact`, créer l'événement Interact et le relier à `Dialogue → Interact` (impossible par script).
- Tester en jeu (vache à 4 m devant le PlayerStart, touche E).
- Plus tard : brancher les événements de dialogue (`Event_QuestPotatoStart`) sur un système de quêtes. Le verrou ne bloque pas les autres actions (lancer, etc.).

---

## Système de sauvegarde

**Ce qui a été fait**
- Proposition validée par BN, puis écriture d'un système de sauvegarde modulaire : un subsystem orchestre des « modules », un par système de jeu. Les systèmes de jeu ne savent pas que la sauvegarde existe.
- Sauvegardé en v1 : infos de partie (date, temps de jeu, niveau, version), position/rotation du joueur, inventaire (`C_Inventory.Inventory`), champs labourés et leur culture/stade, flags de dialogue.

**Fichiers C++ ajoutés** (18 fichiers, `Source/United_Harvest/{Public,Private}/Save/`)
- `SaveTypes.h`, `UHSaveGame.h`, `SaveSerializer.h/.cpp`, `SaveModule.h/.cpp`, `SaveSettings.h/.cpp`, `SaveSubsystem.h/.cpp`
- `Modules/PlayerSaveModule.h/.cpp`, `Modules/InventorySaveModule.h/.cpp`, `Modules/FarmingSaveModule.h/.cpp`, `Modules/DialogueSaveModule.h/.cpp`

**Fichiers ou assets existants modifiés**
- Aucun (`Build.cs` compris).

**Reste à faire**
- Compiler, puis tester sauvegarder > modifier > recharger dans l'éditeur.
- Rafraîchir l'UI d'inventaire après un chargement (brancher `OnLoadFinished` dans le HUD, avec l'accord de BN).
- Aucune touche ni aucun menu n'appelle encore la sauvegarde.
- Limite : une plante reprend au début de son stade après un chargement.

---

## Sauvegarde des volumes du son

**Ce qui a été fait**
- Diagnostic : dans `WBP_SettingMenu`, les sliders faisaient un cast vers `BP_GameInstance_Steam` (qui n'existe plus) et les nœuds `SetSoundMixClassOverride` étaient vides et non reliés. Le volume ne changeait donc rien.
- Nouveau système de volumes séparé des parties (fichier `Settings.sav`) : canaux Master / Music / SFX, appliqué tout de suite et réappliqué à chaque niveau.

**Fichiers C++ ajoutés** (`Source/United_Harvest/{Public,Private}/Settings/`)
- `AudioVolumeTypes.h`, `UHSettingsSaveGame.h`, `AudioVolumeSettings.h/.cpp`, `AudioVolumeSubsystem.h/.cpp`, `AudioVolumeWorldSubsystem.h/.cpp`

**Assets créés** (`/Game/UnitedHarvest/Audio/`)
- `SC_Master`, `SC_Music` et `SC_SFX` (enfants de Master), Sound Mix `SCM_PlayerVolume`

**Reste à faire**
- Compiler.
- Rebrancher les 3 sliders de `WBP_SettingMenu` sur `AudioVolumeSubsystem` (accord de BN reçu : seulement le menu, pas de Sound Class par défaut).
- Assigner les Sound Classes aux futurs sons (le projet n'a encore aucun son).

---

## Réparer le menu pause

**Ce qui a été fait**
- Diagnostic : une fois ouvert, le menu ne se refermait pas (Échap ignoré en pause, mode UI Only, bouton Fermer relié à rien).
- Corrections Blueprint minimales (choix de BN). Testé en PIE : Échap et le bouton Fermer ouvrent et ferment le menu, le jeu reprend.

**Assets existants modifiés**
- `IA_Pause` : *Trigger When Paused* activé.
- `BP_Player` : *Set Input Mode UI Only* remplacé par *Game And UI* ; entrées *Player Controller* des nœuds d'input mode branchées ; nouveau Custom Event `ClosePauseMenu` relié à la branche « reprendre » existante.
- `WBP_SettingMenu` : `Button_Close` → *Get Player Character* → *Cast To BP_Player* → `ClosePauseMenu`.

**Sauvegardes d'origine**
- `Saved/PauseMenuBackup_20261218/`

**Reste à faire**
- En PIE, Échap arrête la partie par défaut : tester en *Standalone*.

---

## Réparer le rebind des touches

**Ce qui a été fait**
- Diagnostic : les User Settings d'Enhanced Input étaient désactivées, aucune touche n'était déclarée réassignable, et `IMC_Default` n'était pas enregistré auprès des User Settings.
- Correctif pour toutes les touches, ZQSD compris (choix de BN).

**Fichiers et assets existants modifiés**
- `Config/DefaultInput.ini` : `bEnableUserSettings=True`.
- `IMC_Default` : *Override Settings* + noms par touche (`MoveForward`, `MoveBackward`, `MoveLeft`, `MoveRight`, `Use`, `Jump`, `Throw`, `Interact`, `Pause`, noms affichés en français). Sticks manette en *Ignore Settings*.
- `BP_ThirdPersonPlayerController` : *AddMappingContext(IMC_Default)* avec *bNotifyUserSettings* coché.
- `WBP_SettingMenu` : *Clear Children* sur `ScrollBox_KeyRemap` au début de `Event_ConstructControlTab`.

**Sauvegardes d'origine**
- `Saved/KeyRebindBackup_20261218/`

**Reste à faire**
- Redémarrer l'éditeur (le `.ini` n'est lu qu'au démarrage), puis tester l'onglet Contrôles.
- La liste des résolutions de l'onglet Vidéo a le même problème de doublons (non corrigé).

---

## Création de ce journal

**Ce qui a été fait**
- Création de `Documents/JOURNAL_CLAUDE.md`, rempli avec les aides du jour à partir des fils du projet.

**Fichiers touchés**
- Ajouté : `Documents/JOURNAL_CLAUDE.md`, à côté des autres documents du projet. Rien d'autre.

**Reste à faire**
- Ajouter une entrée datée ici après chaque nouvelle aide ou changement.


---

## Brancher les sliders de volume du menu

**Ce qui a été fait**
- Les 3 sliders (Master, Music, SFX) de `WBP_SettingMenu` passent maintenant par `AudioVolumeSubsystem` à la place de l'ancien cast vers `BP_GameInstance_Steam`, qui n'existe plus. Le Blueprint compile sans erreur.

**Asset existant modifié**
- `WBP_SettingMenu` (EventGraph) :
  - Supprimés : les 4 *Cast To BP_GameInstance_Steam* cassés, les *Get/Set SettingsSave* et *Get/Set XVolume*, les 3 *SaveGameToSlot "Settings"*, les 3 *SetSoundMixClassOverride* non reliés et les 2 *GetGameInstance* qui alimentaient les casts.
  - Ajouté sur chaque *On Value Changed (Slider_X)* : *Get AudioVolumeSubsystem* → *SetVolume(Channel = X, Volume = Value)*.
  - `Event_ConstructAudioSliders` (qui ne faisait rien) → les 3 *Set Value* existants des sliders, chacun alimenté par *GetVolume(Channel)*.

**Sauvegarde d'origine**
- `Saved/SaveSystemBackup_20261218/WBP_SettingMenu.uasset`

**Reste à faire**
- Tester en jeu (volumes et sauvegarde de partie).
- Assigner `SC_Music` / `SC_SFX` aux futurs sons.


---

## Tester la sauvegarde et les volumes

**Ce qui a été fait**
- Test en PIE sur `Lvl_OverworldMap`, piloté par Python. J'ai d'abord labouré une case et planté une patate (stade 3), ajouté un flag de dialogue et déplacé le joueur, puis sauvegardé (`SaveToSlot`). J'ai ensuite tout modifié et rechargé (`LoadFromSlot`). La position, le champ, la plante au stade 3 et le flag sont revenus. `GetSlotInfo` renvoie bien le niveau, le temps de jeu et la version.
- Volumes : `SetVolume(Music, 0.4)` écrit `Saved/SaveGames/Settings.sav`. La valeur a été remise à 1.0 après le test.
- La sauvegarde de test a été supprimée. Aucun asset modifié.

**Reste à faire**
- L'inventaire était vide au démarrage, donc sa sauvegarde n'a été testée qu'avec un tableau vide. À revérifier avec des objets.
- Brancher `SaveToSlot` / `LoadFromSlot` sur un bouton ou une touche, et rafraîchir le HUD d'inventaire sur `OnLoadFinished`.

---

## Test du rebind des touches (après redémarrage)

**Ce qui a été fait**
- Test en PIE après le redémarrage de l'éditeur : l'onglet Contrôles affiche les 9 lignes (Avancer, Reculer, Gauche, Droite, Utiliser, Sauter, Lancer, Interagir, Pause) avec leur touche actuelle.
- Sauter réassigné sur J : le profil et Enhanced Input utilisent bien J. Le bouton de réinitialisation remet bien Espace.
- Menu fermé puis rouvert : toujours 9 lignes, sans doublons. Échap ouvre et ferme toujours la pause.

**Fichiers et assets touchés**
- Aucun (test seulement). `Clear Children` vérifié intact après les modifications du fil sauvegarde sur `WBP_SettingMenu`.

**Reste à faire**
- Tester à la main en *Standalone* (en PIE, Échap arrête la partie).
- Doublons possibles dans la liste des résolutions de l'onglet Vidéo (non corrigé).

---

## Résolutions en double dans l'onglet Vidéo

**Ce qui a été fait**
- Diagnostic : Event Construct se relance à chaque ouverture du menu pause, et `Event_ConstructResolutionComboBox` ajoutait de nouveau toutes les résolutions sans vider la liste.
- Correctif (accord de BN) : au début de `Event_ConstructResolutionComboBox`, *ComboBox_Resolution → Clear Options* puis *AvailableResolutions → Clear*, avant *GetSupportedFullscreenResolutions*.
- Testé en PIE : 21 résolutions au premier affichage, toujours 21 au deuxième, et la résolution actuelle reste sélectionnée.

**Fichiers et assets touchés**
- `WBP_SettingMenu` (EventGraph, `Event_ConstructResolutionComboBox`).

**Sauvegardes d'origine**
- `Saved/ResolutionFixBackup_20261218/`

**Reste à faire**
- Rien pour ce point.

---

## Dialogue : branchement de BP_DialogueNPC

**Ce qui a été fait**
- À la demande de BN, branchement fait par Claude via l'API Python (BlueprintGraphEditor). Comme l'API ne sait pas ajouter une interface, `BP_DialogueNPC` a été recréé en dupliquant `BP_TestInteractNPC` (qui implémente déjà `BPI_Interact`).
- Graphe nettoyé : seul `Event Interact` reste, relié à `Dialogue` (DialogueComponent) → `Interact`. Variables de l'ancien système supprimées (`TextTestNPC`, `UIDialogueRef`, `ItemInfo`). Compile sans erreur.

**Assets touchés**
- `World/NPC/BP_DialogueNPC` : remplacé par la nouvelle version (vache, collision Interact, composant `Dialogue` avec `DialogueID = NPC_Test_Intro`).
- `Lvl_OverworldMap` : instance `DialogueNPC_Test` replacée en (400, 0, 50).
- `BP_TestInteractNPC` : non modifié.

**Test en jeu (PIE)**
- Vérifié : interaction avec la vache (InteractCheck) → dialogue ouvert, joueur bloqué + curseur ; choix « Oui » → flag `QuestPotatoAccepted` ; fin → contrôle rendu ; 2e discussion → le choix « Où est le champ déjà ? » remplace « Oui » ; E via le PNJ fait avancer.

**Reste à faire**
- Touches du clavier vérifiées par BN : OK.
- Plus tard : écouter les événements de dialogue (`Event_QuestPotatoStart`) depuis le futur système de quêtes .

---

## Onglets Audio et Contrôles vides dans le menu pause

**Ce qui a été fait**
- Diagnostic : dans le designer, `CanvasPanel_Audio` et `CanvasPanel_Control` sont en *Hidden*. `Event_ChangeTabSetting` ne changeait que la visibilité de leurs *enfants*, jamais celle des panneaux eux-mêmes, donc ces deux onglets restaient invisibles.
- Correctif : au début de `Event_ChangeTabSetting`, trois *SetVisibility* sur les panneaux eux-mêmes : `ClickedTab` en *Self Hit Test Invisible* (visible, sans bloquer les clics), `OtherTab1` et `OtherTab2` en *Hidden*. Les boucles existantes sur les enfants n'ont pas changé.
- Testé en PIE : chaque bouton affiche son onglet et cache les deux autres. L'onglet Audio montre ses 3 sliders, l'onglet Contrôles ses 9 lignes.

**Fichiers et assets touchés**
- `WBP_SettingMenu` (EventGraph, `Event_ChangeTabSetting`).

**Sauvegardes d'origine**
- `Saved/TabFixBackup_20261218/`

**Reste à faire**
- Rien pour ce point.

---

## Document technique : dialogue et labour

**Ce qui a été fait**
- À la demande de BN, ajout de deux sections à la fin de `Document_Technique.md`, sans modifier le reste :
  - « Système de dialogue » : pourquoi l'ancien système Blueprint (`UI_Dialogue`, tableau de textes) a été remplacé par le système C++ piloté par DataTables, son fonctionnement (schéma mermaid) et les choix techniques.
  - « Système de labour et de semis » : fonctionnement, rôle de chaque classe, pourquoi l'architecture a été faite ainsi, et l'évolution prévue vers un système de temps interne au jeu (croissance aujourd'hui en temps réel, temporaire).
- Aucun code, asset ou éditeur touché.

**Fichiers touchés**
- `Documents/Document_Technique.md` (ajout à la fin).
- `Documents/JOURNAL_CLAUDE.md` (cette entrée).

**Reste à faire**
- Créer le système de temps de jeu, puis adapter `ACropActor` et `UCropDataAsset` pour que les stades suivent le temps du jeu (et mettre à jour la section du document).
- Ajouter des captures d'écran aux nouvelles sections si BN le souhaite, comme pour les autres parties du document.

---

## Dialogue : suppression de l'ancien système

**Ce qui a été fait**
- À la demande de BN, suppression de l'ancien dialogue en Blueprint (tableau de textes), remplacé par le système C++. Avant suppression, vérifié qu'aucun autre asset ne les référençait (seulement entre eux).

**Assets supprimés**
- `UI/Dialogue/UI_Dialogue` (et le dossier vide `UI/Dialogue`)
- `World/NPC/BP_TestInteractNPC`
- `Dialogue/Backup/BP_TestInteractNPC_BACKUP`, `Dialogue/Backup/UI_Dialogue_BACKUP` (et le dossier `Dialogue/Backup`)

**Sauvegardes d'origine**
- Copies des `.uasset` dans `Saved/OldDialogueBackup_20261218/` (pour restaurer : recopier dans `Content/UnitedHarvest/` éditeur fermé).

**Reste à faire**
- Rien pour le dialogue. Plus tard : écouter les événements de dialogue depuis le futur système de quêtes.

---

## PV et stamina en entiers (étape 1 : composants C++)

**Fait**
- Inventaire : PV et stamina étaient tous en float. BP_Player (`Health`, `MaxHealth`, `Stamina`, `MaxStamina` ; Event AnyDamage, ItemToolUse, CheckDeath, Respawn), BP_BaseEnemy (`Health`, `MaxHealth`, `AttackDamage` ; parent = Pawn, la classe C++ `ABaseenemy` n'est utilisée par aucun Blueprint), `S_ItemInfo.StaminaCost` (valeurs 0 ou 3 dans DT_ItemData), `BP_BaseTool.GetToolDamage` (RandomFloatInRange). La sauvegarde ne stocke ni les PV ni la stamina : aucun impact.
- BN a choisi l'option « composants C++ ». Création de 3 classes neuves dans `Stats/` :
  - `UStatsMath::ToStatAmount(float)` : seule règle float -> entier (arrondi au plus proche, minimum 1 si > 0).
  - `UHealthComponent` : PV en int32, s'abonne tout seul à `OnTakeAnyDamage` du propriétaire, `ApplyDamage`, `Heal`, `ResetToMax`, `GetHealthPercent`, événements `OnHealthChanged` et `OnHealthDepleted` (une seule fois jusqu'au ResetToMax).
  - `UStaminaComponent` : stamina en int32, `TryConsume(Cost)` -> vrai/faux, `Restore`, `ResetToMax`, `HasEnough`, `GetStaminaPercent`, événement `OnStaminaChanged`.

**Fichiers créés (aucun fichier existant modifié)**
- `Source/United_Harvest/Public/Stats/StatsMath.h`, `HealthComponent.h`, `StaminaComponent.h`
- `Source/United_Harvest/Private/Stats/StatsMath.cpp`, `HealthComponent.cpp`, `StaminaComponent.cpp`
- Copie dans les fichiers du projet Claude : `stats/`

**Reste à faire**
- BN : compiler (éditeur fermé).
- Ensuite : ajouter les composants à BP_Player et BP_BaseEnemy, rebrancher AnyDamage / ItemToolUse / CheckDeath / Respawn / AttackCheck, supprimer les anciennes variables float, passer `S_ItemInfo.StaminaCost`, `AttackDamage` et `GetToolDamage` en entier (sauvegarde des assets avant modification).

---

## PV et stamina en entiers (étape 2 : Blueprints rebranchés)

**Fait**
- BN a compilé les composants `Stats/`. Ajout de `HealthComponent` et `StaminaComponent` à `BP_Player`, et de `HealthComponent` à `BP_BaseEnemy`.
- `BP_Player` :
  - EventGraph : la chaîne *Event AnyDamage → Health - Damage → Clamp → Set Health → CheckDeath* est supprimée. Le composant retire lui-même les PV arrondis. Nouvel événement *On Health Depleted (HealthComponent)* → `CheckDeath`.
  - `CheckDeath` : la condition *Health <= 0* devient *HealthComponent → IsDepleted*. Les nœuds orphelins (Set Health/Stamina) sont supprimés.
  - `Respawn` : *Set Health(MaxHealth)* et *Set Stamina(MaxStamina)* deviennent *HealthComponent → ResetToMax* puis *StaminaComponent → ResetToMax*.
  - `ItemToolUse` : *StaminaComponent → TryConsume(ToStatAmount(StaminaCost))* → Branch. Vrai : affiche « Stamina : » + GetStamina (entier). Faux : *HealthComponent → ApplyDamage(GetMaxHealth / 4)* (division entière), affiche « Pas assez de stamina ! PV : » + GetHealth, puis `CheckDeath`.
  - Variables float `Health`, `MaxHealth`, `Stamina`, `MaxStamina` supprimées. Composant Farming, `FarmingUse` et `ClosePauseMenu` non touchés.
- `BP_BaseEnemy` :
  - *Event AnyDamage → Health - Damage* supprimé. *On Health Changed* → affiche « Ennemi PV : » + NewHealth (entier). *On Health Depleted* → Destroy Actor.
  - Variables `Health` et `MaxHealth` supprimées (PV max = 100 sur le composant). `AttackDamage` passe en Integer (10), converti automatiquement en float pour *Apply Damage*.
- Les deux Blueprints compilent sans erreur. Tous les Blueprints du projet ont été recompilés : seul `BP_Block` est en erreur, mais il ne touche ni aux PV ni à la stamina et n'a pas été modifié.

**Assets modifiés**
- `Player/BP_Player`, `Enemies/BP_BaseEnemy` (sauvegardés).

**Sauvegardes d'origine**
- `Saved/StatsIntBackup_20261218/` (BP_Player, BP_BaseEnemy, S_ItemInfo, DT_ItemData + `DT_ItemData.json`, BP_BaseTool, BP_BaseItem, C_Inventory, UI_PlayerHUD, UI_InventoryIcons, BP_Axe, BP_Hammer, BP_Hoe).

**Reste à faire**
- Test en jeu : le PIE n'a pas pu démarrer (fenêtre de l'éditeur réduite).
- `S_ItemInfo.StaminaCost` est encore en float : Python ne peut pas changer le type d'un champ de structure. Il faut le passer en Integer à la main, puis retirer le nœud `ToStatAmount` dans `ItemToolUse` et vérifier les valeurs 3 dans `DT_ItemData`.
- `GetToolDamage` reste en float (aléatoire) : les dégâts sont arrondis à la réception par le composant.
- `BP_Block` : erreur de compilation qui existait déjà, sans lien avec ce changement.
- La classe C++ `ABaseenemy` (float, inutilisée) n'a pas été modifiée.

---

## Document technique : arrosage prévu et captures d'écran

**Ce qui a été fait**
- Ajout de la sous-section « Évolution prévue : l'arrosage » à la fin de la partie labour de `Document_Technique.md` (arrosoir reconnu par `UFarmingComponent`, état arrosé porté par `ATilledSoilActor`, lien avec le temps de jeu et la sauvegarde).
- Captures d'écran prises pour le document. BN les insère lui-même dans le document.
- Pour la capture des champs, des champs et des plantes ont été posés temporairement dans `Lvl_OverworldMap`, puis supprimés. La map n'a pas été sauvegardée. Un PIE court a été lancé pour la boîte de dialogue, puis arrêté.

**Fichiers touchés**
- `Documents/Document_Technique.md` (ajout à la fin).
- Ajoutés dans `Documents/Images/` : `dialogue_pnj_vache.png`, `dialogue_boite_en_jeu.png`, `dialogue_bp_dialoguenpc.png`, `dialogue_dt_dialoguelines.png`, `farming_champs_stades_patate.png`, `farming_bp_player_farminguse.png`, `farming_da_crop_patate.png`.
- Aucun asset ni code modifié.

**Reste à faire**
- BN : insérer les captures dans le document.
- Observé pendant la capture : dans la boîte de dialogue, le texte des choix passe à la ligne très tôt (« Non / merci »). C'est seulement esthétique, non corrigé.

---

## Document technique : partie Ennemis

**Ce qui a été fait**
- Ajout de la partie « Ennemis » à la fin de `Document_Technique.md` : le fonctionnement actuel (`BP_BaseEnemy`, `HealthComponent`, `AttackCheck`, statistiques réglées dans le Blueprint, avec un schéma mermaid) et l'évolution prévue. Les ennemis passeront sur une base de données (une ligne par type d'ennemi) qui contiendra les statistiques, un multiplicateur par niveau, les drops (chance, quantité, objets de `DT_ItemData`) et d'autres informations.
- Lecture seule de `BP_BaseEnemy` et de `Source/.../Enemies` pour décrire l'existant. Aucun asset ni code modifié.

**Fichiers touchés**
- `Documents/Document_Technique.md` (ajout à la fin).

**Reste à faire**
- Refonte des ennemis : créer la structure et la DataTable des ennemis, l'énumérateur d'ID, le calcul du multiplicateur par niveau et la fonction de drops, puis faire lire sa ligne à `BP_BaseEnemy`.
- Supprimer ou remplacer la classe C++ `ABaseenemy`, qui n'est pas utilisée.


---

## Diagnostic : le packaging Windows échoue

**Ce qui a été fait**
- Lecture de l'Output Log (`Saved/Logs/United_Harvest.log`) des deux tentatives de packaging (Windows, Shipping).
- Le code C++ compile sans erreur (37 actions, « Result: Succeeded »), y compris les nouveaux dossiers Farming, Dialogue, Save, Settings et Stats.
- L'échec vient du cook. Il plante (assertion `!Hash.IsZero()` dans `AnimSequence.cpp`) sur `anim_WheelBarrow_idle` et `anim_WheelBarrow_walk` (`/Game/ThirdParty/FarmerPack/Animations/Props/`). Ces deux animations pointent encore vers l'ancien squelette `/Game/Asset/3D_LOW_POLY_FarmerPack/Props/SK_WheelBarrow_Skeleton`, qui n'existe plus depuis que le pack a été déplacé dans `ThirdParty/FarmerPack` (pas de redirecteur). Le squelette existe bien au nouvel endroit : `/Game/ThirdParty/FarmerPack/Props/SK_WheelBarrow_Skeleton`.
- Deuxième problème, non bloquant : `BP_Block` a pour parent `/Game/ThirdPerson/Blueprints/Interaction/ItemData/Props/BP_BaseProp`, qui a été déplacé dans `/Game/UnitedHarvest/Items/Props/BP_BaseProp`. Aucun asset ne référence `BP_Block`.
- Aucun asset ni code modifié.

**Fichiers touchés**
- Aucun (lecture seule).

**Reste à faire**
- Réassigner le squelette `SK_WheelBarrow_Skeleton` aux deux animations de brouette (ou les supprimer, ainsi que la map démo `FarmerPack/Maps/Farmer` et `WheelBarrow_BP` qui les utilisent), puis relancer le packaging.
- Reparenter `BP_Block` sur `/Game/UnitedHarvest/Items/Props/BP_BaseProp`, ou le supprimer.


---

## Suppression des animations de brouette cassées

**Ce qui a été fait**
- À la demande de BN, suppression des assets démo du FarmerPack qui faisaient planter le cook : les deux animations de brouette (squelette introuvable), la map démo et le Blueprint de brouette qui les utilisaient. Aucun autre asset ne les référençait.
- Sauvegarde des fichiers d'origine avant suppression.
- Scan de tout `/Game` : d'autres assets pointent encore vers d'anciens chemins (dossiers déplacés sans redirecteur). Les assets cibles existent tous au nouvel endroit :
  - `ThirdParty/FarmerPack/Props/SKM_WheelBarrow` → ancien squelette et physics asset dans `/Game/Asset/3D_LOW_POLY_FarmerPack/` (risque de plantage au cook, comme les anims).
  - `ThirdParty/FarmerPack/Characters/Mesh/PA_Farmer_male_PhysicsAsset` → ancien `SKM_Farmer_male`.
  - `SM_Patate_Stade_1` à `5` (`UnitedHarvest/World/Crops/Potato/Meshes`) → anciens matériaux `/Game/Asset/Potato/Materials/PdT_*`.
  - `BP_Patate` → anciens meshes `/Game/Asset/Potato/Meshes/SM_Patate_Stade_*`.
  - `UnitedHarvest/Core/BP_ThirdPersonGameMode` → ancien chemin `/Game/ThirdPerson/.../BP_ThirdPersonGameMode`.
  - `BP_Block` → anciens `BP_BaseProp` et `BP_BaseItem`.
  - `ThirdParty/CrystalAltar/Meshes/SM_CrystalAltarV2_Crystal` → ancien `/Game/Asset/CrystalAltar/Materials/M_CrystalAltar_Crystal`.

**Fichiers / assets touchés**
- Supprimés : `/Game/ThirdParty/FarmerPack/Animations/Props/anim_WheelBarrow_idle`, `anim_WheelBarrow_walk`, `/Game/ThirdParty/FarmerPack/Maps/Farmer`, `/Game/ThirdParty/FarmerPack/Props/props_BPs/WheelBarrow_BP`.

**Sauvegardes d'origine**
- `Saved/WheelBarrowBackup_20261218/FarmerPack/` (les 4 fichiers .uasset/.umap, même arborescence).

**Reste à faire**
- Relancer le packaging pour vérifier.
- Recâbler les références cassées listées plus haut (ou supprimer `SKM_WheelBarrow` et `BP_Block` s'ils ne servent pas).

---

## Nettoyage des références cassées (patates, CrystalAltar, brouette, BP_Block)

**Ce qui a été fait**
- `SKM_WheelBarrow` supprimé (son squelette pointait vers l'ancien dossier `/Game/Asset/3D_LOW_POLY_FarmerPack/`, ce qui risquait de refaire planter le cook). `SK_WheelBarrow_Skeleton` et `PA_WheelBarrow_PhysicsAsset` sont gardés : ils ne gardent qu'une référence d'aperçu (éditeur seulement) vers le mesh supprimé.
- Les 5 meshes `SM_Patate_Stade_*` avaient tous leurs matériaux vides. Chaque slot a été rebranché sur le matériau du même nom dans `UnitedHarvest/World/Crops/Potato/Materials/` (`PdT_Tige`, `PdT_Feuille`, `PdT_FeuilleClaire`, `PdT_Petale`, `PdT_Coeur`, `PdT_FeuilleJaune`, `PdT_TigeSeche`, `PdT_Baie`).
- `BP_Patate` : les 5 composants Stade_1 à Stade_5 avaient un mesh vide. Ils ont été rebranchés sur `SM_Patate_Stade_*`, puis le Blueprint a été compilé et sauvegardé. Ce Blueprint n'est utilisé nulle part (l'ancien système avant `ACropActor`).
- `SM_CrystalAltarV2_Crystal` : matériau rebranché sur `/Game/ThirdParty/CrystalAltar/Materials/M_CrystalAltar_Crystal`.
- `BP_Block` n'a PAS pu être supprimé : l'éditeur garde le fichier ouvert (« ForceDeleteObject failed », fichier verrouillé).
- Laissé tel quel car sans risque pour le cook : `PA_Farmer_male_PhysicsAsset` (aperçu vers l'ancien `SKM_Farmer_male`) et `BP_ThirdPersonGameMode` (référence vers son propre ancien chemin `/Game/ThirdPerson/...`).

**Fichiers / assets touchés**
- Supprimé : `/Game/ThirdParty/FarmerPack/Props/SKM_WheelBarrow`.
- Modifiés et sauvegardés : `SM_Patate_Stade_1_Germe`, `_2_Jeune_Pousse`, `_3_Croissance`, `_4_Floraison`, `_5_Maturite`, `BP_Patate`, `SM_CrystalAltarV2_Crystal`.

**Sauvegardes d'origine**
- `Saved/BrokenRefsBackup_20261218/` (les 9 .uasset avant modification, même arborescence que Content/, BP_Block compris).

**Reste à faire**
- BN : supprimer `BP_Block` dans le Content Browser (clic droit > Delete) ou après un redémarrage de l'éditeur.
- BN : relancer le packaging Windows.


---

## Packaging : suppression du dossier __TempCheck

**Ce qui a été fait**
- Après les corrections précédentes, le cook ne plante plus. Il échouait sur une seule erreur : `Package is unloadable: Content/__TempCheck/WBP_SettingMenu.uasset`. Ce fichier (131 octets) n'était pas un asset, mais un pointeur Git LFS copié là pour une vérification temporaire.
- À la demande de BN, le dossier `Content/__TempCheck` a été supprimé. Rien ne l'utilisait.
- `BP_Block` ne donne que des warnings au cook (parent introuvable), qui ne bloquent pas.

**Fichiers touchés**
- Supprimé : `Content/__TempCheck/` (pas de sauvegarde : le fichier ne contenait qu'un pointeur Git LFS).

**Reste à faire**
- BN : relancer le packaging Windows.
- BN : supprimer `BP_Block` dans le Content Browser.
