"""Run with UE's Python commandlet. Preserves any existing material."""
import unreal as u

path = "/Game/Art/M_Talon"
if not u.EditorAssetLibrary.does_asset_exist(path):
    mat = u.AssetToolsHelpers.get_asset_tools().create_asset(
        "M_Talon", "/Game/Art", u.Material, u.MaterialFactoryNew())
    api = u.MaterialEditingLibrary
    mat.set_editor_property("two_sided", True)
    rgb = api.create_material_expression(mat, u.MaterialExpressionVertexColor, -420, -180)
    api.connect_material_property(rgb, "", u.MaterialProperty.MP_BASE_COLOR)
    for name, pos, val, channel in [
        ("Roughness", 0, 0.75, u.MaterialProperty.MP_ROUGHNESS),
        ("Metallic", 160, 0, u.MaterialProperty.MP_METALLIC),
    ]:
        expr = api.create_material_expression(mat, u.MaterialExpressionScalarParameter, -420, pos)
        expr.set_editor_property("parameter_name", name)
        expr.set_editor_property("default_value", val)
        api.connect_material_property(expr, "", channel)
    # The regular editor compiles the stored graph when the asset is first rendered.
    assert u.EditorAssetLibrary.save_loaded_asset(mat, False)
u.log("TALON_MATERIAL_OK")
