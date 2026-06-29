import unreal

names = [name for name in dir(unreal) if "Widget" in name or "Blueprint" in name]
for name in sorted(names):
    if "Widget" in name:
        unreal.log_warning(name)

hud_bp = unreal.EditorAssetLibrary.load_asset("/Game/BP/WBP_HUD")
unreal.log_warning(f"HUD class: {type(hud_bp)}")
for name in sorted(dir(hud_bp)):
    if "tree" in name.lower() or "widget" in name.lower():
        unreal.log_warning(f"HUD attr: {name}")
