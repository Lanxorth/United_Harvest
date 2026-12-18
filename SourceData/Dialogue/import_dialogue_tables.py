# Cree / met a jour les DataTables de dialogue a partir des JSON de ce dossier.
# A lancer dans l'editeur (Python) APRES la compilation des classes C++ de dialogue.

import os
import unreal

DEST = '/Game/UnitedHarvest/Dialogue/Data'
SRC = os.path.join(unreal.SystemLibrary.get_project_directory(), 'SourceData', 'Dialogue')

TABLES = [
    ('DT_Dialogues',        'DialogueEntryRow',   'Dialogues.json'),
    ('DT_DialogueLines',    'DialogueLineRow',    'Lines.json'),
    ('DT_DialogueChoices',  'DialogueChoiceRow',  'Choices.json'),
    ('DT_DialogueSpeakers', 'DialogueSpeakerRow', 'Speakers.json'),
]

def import_table(asset_name, struct_name, filename):
    struct = getattr(unreal, struct_name).static_struct()
    path = DEST + '/' + asset_name

    if unreal.EditorAssetLibrary.does_asset_exist(path):
        table = unreal.EditorAssetLibrary.load_asset(path)
    else:
        unreal.EditorAssetLibrary.make_directory(DEST)
        factory = unreal.DataTableFactory()
        factory.set_editor_property('struct', struct)
        table = unreal.AssetToolsHelpers.get_asset_tools().create_asset(asset_name, DEST, unreal.DataTable, factory)

    with open(os.path.join(SRC, filename), 'r', encoding='utf-8') as f:
        json_text = f.read()

    ok = unreal.DataTableFunctionLibrary.fill_data_table_from_json_string(table, json_text, struct)
    if not ok:
        unreal.log_warning('[Dialogue import] ' + asset_name + ' : echec de l import JSON')
    unreal.EditorAssetLibrary.save_asset(path)
    unreal.log('[Dialogue import] ' + asset_name + ' OK')

for t in TABLES:
    import_table(*t)
