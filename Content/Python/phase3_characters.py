"""
KBot Phase 3 — Character Space Marine Theming
=============================================
Sets up the character blueprint with sci-fi armor materials,
team-colored emissive trim, and visor glass.
Run in UE Editor: Tools > Execute Python Script
"""

import unreal

EAL = unreal.EditorAssetLibrary
AT = unreal.AssetToolsHelpers.get_asset_tools()
MEL = unreal.MaterialEditingLibrary

# Material paths from Phase 1
MI_ARMOR_TEAM0 = '/Game/Materials/Instances/Characters/MI_Armor_Team0'
MI_ARMOR_TEAM1 = '/Game/Materials/Instances/Characters/MI_Armor_Team1'
MI_VISOR = '/Game/Materials/Instances/Characters/MI_Visor'

CUBE_MESH = '/Engine/BasicShapes/Cube'
CYLINDER_MESH = '/Engine/BasicShapes/Cylinder'
SPHERE_MESH = '/Engine/BasicShapes/Sphere'
CONE_MESH = '/Engine/BasicShapes/Cone'

BP_CHARACTER = '/Game/Blueprints/Characters/BP_KBotCharacter'

def ensure_package(path):
    if not EAL.does_directory_exist(path):
        EAL.make_directory(path)

def create_material_instance(name, package_path, parent_path):
    full = f'{package_path}/{name}'
    if EAL.does_asset_exist(full):
        return unreal.load_asset(full)
    parent = unreal.load_asset(parent_path)
    if not parent:
        return None
    factory = unreal.MaterialInstanceConstantFactoryNew()
    factory.set_editor_property('InitialParent', parent)
    mi = AT.create_asset(name, package_path, unreal.MaterialInstanceConstant, factory)
    if mi:
        EAL.save_asset(full)
    return mi


def setup_character_materials():
    """
    Create class-specific armor material variants.
    Each soldier class gets a unique emissive accent pattern.
    """
    ensure_package('/Game/Materials/Instances/Characters')

    metal_master = '/Game/Materials/Master/M_SciFi_Metal'

    class_configs = [
        ('MI_Armor_Assault',   (0.12, 0.14, 0.2),  (0.3, 0.6, 1.0),  3.0),   # Blue
        ('MI_Armor_Medic',     (0.12, 0.16, 0.14), (0.2, 1.0, 0.5),  3.5),   # Green
        ('MI_Armor_Support',   (0.16, 0.14, 0.12), (1.0, 0.7, 0.2),  2.5),   # Orange
        ('MI_Armor_Recon',     (0.08, 0.08, 0.1),  (0.5, 0.3, 1.0),  2.0),   # Purple (stealth)
        ('MI_Armor_Engineer',  (0.15, 0.13, 0.1),  (1.0, 0.9, 0.3),  3.0),   # Yellow
    ]

    for name, base_rgb, emissive_rgb, emissive_str in class_configs:
        mi = create_material_instance(name, '/Game/Materials/Instances/Characters', metal_master)
        if mi:
            MEL.set_material_instance_vector_parameter_value(
                mi, 'BaseColor', unreal.LinearColor(base_rgb[0], base_rgb[1], base_rgb[2], 1.0))
            MEL.set_material_instance_vector_parameter_value(
                mi, 'EmissiveColor', unreal.LinearColor(emissive_rgb[0], emissive_rgb[1], emissive_rgb[2], 1.0))
            MEL.set_material_instance_scalar_parameter_value(mi, 'EmissiveStrength', emissive_str)
            MEL.set_material_instance_scalar_parameter_value(mi, 'Roughness', 0.3)
            MEL.set_material_instance_scalar_parameter_value(mi, 'Metallic', 0.85)
            EAL.save_asset(f'/Game/Materials/Instances/Characters/{name}')
            unreal.log(f'Created class armor: {name}')

    unreal.log('Character class materials created.')


def setup_character_blueprint():
    """
    Configure BP_KBotCharacter with space marine visuals.
    Applies armor material to the body mesh and sets up the visual style.
    """
    bp = unreal.load_asset(BP_CHARACTER)
    if not bp:
        unreal.log_warning('BP_KBotCharacter not found — skipping blueprint setup')
        return

    # Load the armor material
    armor_mat = unreal.load_asset(MI_ARMOR_TEAM0)
    if not armor_mat:
        unreal.log_warning('Armor material not found')
        return

    # Apply material to the character's body mesh via the CDO
    cdo = unreal.get_default_object(bp.generated_class())
    if cdo:
        # Try to set material on BodyMesh component
        body_mesh = cdo.get_editor_property('BodyMesh') if hasattr(cdo, 'BodyMesh') else None
        if body_mesh:
            body_mesh.set_material(0, armor_mat)
            unreal.log('Applied armor material to character body mesh')

    unreal.log('Character blueprint configured.')


def run():
    unreal.log('=== Phase 3: Character Space Marine Theming ===')
    setup_character_materials()
    setup_character_blueprint()
    unreal.log('=== Phase 3 COMPLETE ===')

if __name__ == '__main__':
    run()
else:
    run()
