import unreal


def create_blueprint(asset_name, parent_class):
    asset_path = f"/Game/BP/{asset_name}"
    if unreal.EditorAssetLibrary.does_asset_exist(asset_path):
        unreal.log_warning(f"{asset_path} already exists")
        return

    factory = unreal.BlueprintFactory()
    factory.set_editor_property("ParentClass", parent_class)

    asset_tools = unreal.AssetToolsHelpers.get_asset_tools()
    blueprint = asset_tools.create_asset(asset_name, "/Game/BP", unreal.Blueprint, factory)
    unreal.EditorAssetLibrary.save_loaded_asset(blueprint)
    unreal.log_warning(f"Created {asset_path}")


slow_item_class = unreal.load_class(None, "/Script/MyProject.SlowItem")
time_bonus_item_class = unreal.load_class(None, "/Script/MyProject.TimeBonusItem")

create_blueprint("BP_SlowItem", slow_item_class)
create_blueprint("BP_TimeBonusItem", time_bonus_item_class)
