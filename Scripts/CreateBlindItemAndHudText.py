import unreal


def create_blueprint(asset_name, parent_class):
    asset_path = f"/Game/BP/{asset_name}"
    if unreal.EditorAssetLibrary.does_asset_exist(asset_path):
        unreal.log_warning(f"{asset_path} already exists")
        return unreal.EditorAssetLibrary.load_asset(asset_path)

    factory = unreal.BlueprintFactory()
    factory.set_editor_property("ParentClass", parent_class)
    asset_tools = unreal.AssetToolsHelpers.get_asset_tools()
    blueprint = asset_tools.create_asset(asset_name, "/Game/BP", unreal.Blueprint, factory)
    unreal.EditorAssetLibrary.save_loaded_asset(blueprint)
    unreal.log_warning(f"Created {asset_path}")
    return blueprint


def find_widget(widget_tree, widget_name):
    for widget in widget_tree.get_all_widgets():
        if widget.get_name() == widget_name:
            return widget
    return None


def add_text_block(widget_tree, parent, name, text, x, y, width, height):
    existing = find_widget(widget_tree, name)
    if existing:
        unreal.log_warning(f"{name} already exists")
        return existing

    text_block = widget_tree.construct_widget(unreal.TextBlock, name)
    text_block.set_editor_property("text", unreal.Text(text))
    text_block.set_editor_property("color_and_opacity", unreal.SlateColor(unreal.LinearColor(1.0, 1.0, 1.0, 1.0)))

    if isinstance(parent, unreal.CanvasPanel):
        slot = parent.add_child_to_canvas(text_block)
        slot.set_editor_property("position", unreal.Vector2D(x, y))
        slot.set_editor_property("size", unreal.Vector2D(width, height))
    elif isinstance(parent, unreal.PanelWidget):
        parent.add_child(text_block)
    else:
        raise RuntimeError(f"{parent.get_name()} is not a panel widget.")

    unreal.log_warning(f"Added {name}")
    return text_block


blind_item_class = unreal.load_class(None, "/Script/MyProject.BlindItem")
create_blueprint("BP_BlindItem", blind_item_class)

hud_bp = unreal.EditorAssetLibrary.load_asset("/Game/BP/WBP_HUD")
if not hud_bp:
    raise RuntimeError("Failed to load /Game/BP/WBP_HUD")

widget_tree = hud_bp.get_editor_property("WidgetTree")
in_game_ui = find_widget(widget_tree, "InGameUI")
if not in_game_ui:
    raise RuntimeError("Failed to find InGameUI in WBP_HUD")

add_text_block(widget_tree, in_game_ui, "HealthText", "HP: 100 / 100", 40.0, 96.0, 220.0, 32.0)
add_text_block(widget_tree, in_game_ui, "WaveText", "Wave: 1", 40.0, 132.0, 220.0, 32.0)
add_text_block(widget_tree, in_game_ui, "DebuffText", "Debuff: None", 40.0, 168.0, 260.0, 80.0)

unreal.EditorAssetLibrary.save_loaded_asset(hud_bp)
unreal.log_warning("Updated WBP_HUD text widgets")
