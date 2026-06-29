import unreal


game_mode_bp = unreal.EditorAssetLibrary.load_asset("/Game/BP/BP_GameModeBase")
slow_item_bp = unreal.EditorAssetLibrary.load_asset("/Game/BP/BP_SlowItem")
time_bonus_item_bp = unreal.EditorAssetLibrary.load_asset("/Game/BP/BP_TimeBonusItem")

if not game_mode_bp or not slow_item_bp or not time_bonus_item_bp:
    raise RuntimeError("Failed to load one or more required blueprints.")

generated_class = game_mode_bp.generated_class()
default_object = unreal.get_default_object(generated_class)

default_object.set_editor_property("SlowItemClass", slow_item_bp.generated_class())
default_object.set_editor_property("TimeBonusItemClass", time_bonus_item_bp.generated_class())
default_object.set_editor_property("SpecialItemSpawnCount", 5)

unreal.EditorAssetLibrary.save_loaded_asset(game_mode_bp)
unreal.log_warning("Configured BP_GameModeBase special item spawns.")
