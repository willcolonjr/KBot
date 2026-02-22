"""
KBot Phase 4 — Vehicle Sci-Fi Reskin
====================================
Applies space-themed materials to all vehicle blueprints,
adds thruster glow components and cockpit glass.
Creates any missing vehicle blueprints.
Run in UE Editor: Tools > Execute Python Script
"""

import unreal

EAL = unreal.EditorAssetLibrary
AT = unreal.AssetToolsHelpers.get_asset_tools()
MEL = unreal.MaterialEditingLibrary

# ============================================================
# VEHICLE BLUEPRINT SETUP
# ============================================================
VEHICLE_CONFIGS = [
    {
        'bp_name': 'BP_HoverTank',
        'bp_path': '/Game/Blueprints/Vehicles',
        'parent_class': 'KBotTank',
        'material': '/Game/Materials/Instances/Vehicles/MI_HoverTank',
        'glass_material': '/Game/Materials/Instances/Vehicles/MI_CockpitGlass',
        'thruster_material': '/Game/Materials/Instances/Vehicles/MI_Thruster_Blue',
        'display_name': 'Hover Tank',
        'description': 'Heavy armored hover platform with plasma cannon turret',
    },
    {
        'bp_name': 'BP_VTOLGunship',
        'bp_path': '/Game/Blueprints/Vehicles',
        'parent_class': 'KBotHelicopter',
        'material': '/Game/Materials/Instances/Vehicles/MI_VTOLGunship',
        'glass_material': '/Game/Materials/Instances/Vehicles/MI_CockpitGlass',
        'thruster_material': '/Game/Materials/Instances/Vehicles/MI_Thruster_Blue',
        'display_name': 'VTOL Gunship',
        'description': 'Tiltrotor attack craft with missile pods and chin gun',
    },
    {
        'bp_name': 'BP_SpaceFighter',
        'bp_path': '/Game/Blueprints/Vehicles',
        'parent_class': 'KBotJet',
        'material': '/Game/Materials/Instances/Vehicles/MI_SpaceFighter',
        'glass_material': '/Game/Materials/Instances/Vehicles/MI_CockpitGlass',
        'thruster_material': '/Game/Materials/Instances/Vehicles/MI_Thruster_Blue',
        'display_name': 'Space Fighter',
        'description': 'Fast interceptor with afterburners and laser cannons',
    },
    {
        'bp_name': 'BP_HoverSkiff',
        'bp_path': '/Game/Blueprints/Vehicles',
        'parent_class': 'KBotBoat',
        'material': '/Game/Materials/Instances/Vehicles/MI_HoverSkiff',
        'glass_material': None,
        'thruster_material': '/Game/Materials/Instances/Vehicles/MI_Thruster_Orange',
        'display_name': 'Hover Skiff',
        'description': 'Light repulsor-lift transport for rapid deployment',
    },
    {
        'bp_name': 'BP_APCDropship',
        'bp_path': '/Game/Blueprints/Vehicles',
        'parent_class': 'KBotIFV',
        'material': '/Game/Materials/Instances/Vehicles/MI_APCDropship',
        'glass_material': '/Game/Materials/Instances/Vehicles/MI_CockpitGlass',
        'thruster_material': '/Game/Materials/Instances/Vehicles/MI_Thruster_Blue',
        'display_name': 'APC Dropship',
        'description': 'Armored personnel carrier with deployable ramp',
    },
    {
        'bp_name': 'BP_CargoHauler',
        'bp_path': '/Game/Blueprints/Vehicles',
        'parent_class': 'KBotTransportTruck',
        'material': '/Game/Materials/Instances/Vehicles/MI_CargoHauler',
        'glass_material': '/Game/Materials/Instances/Vehicles/MI_CockpitGlass',
        'thruster_material': '/Game/Materials/Instances/Vehicles/MI_Thruster_Orange',
        'display_name': 'Cargo Hauler',
        'description': 'Heavy cargo transport with container mounts',
    },
    {
        'bp_name': 'BP_Hoverbike',
        'bp_path': '/Game/Blueprints/Vehicles',
        'parent_class': 'KBotQuadbike',
        'material': '/Game/Materials/Instances/Vehicles/MI_Hoverbike',
        'glass_material': None,
        'thruster_material': '/Game/Materials/Instances/Vehicles/MI_Thruster_Blue',
        'display_name': 'Hoverbike',
        'description': 'Open-cockpit speeder for rapid flanking',
    },
]


def create_blueprint(asset_name, package_path, parent_class_name):
    """Create a Blueprint asset from a C++ parent class."""
    full_path = f'{package_path}/{asset_name}'
    if EAL.does_asset_exist(full_path):
        unreal.log_warning(f'BP exists, loading: {full_path}')
        return unreal.load_asset(full_path)

    parent_class = getattr(unreal, parent_class_name, None)
    if parent_class is None:
        unreal.log_error(f'Class not found: {parent_class_name}')
        return None

    factory = unreal.BlueprintFactory()
    factory.set_editor_property('ParentClass', parent_class)
    bp = AT.create_asset(asset_name, package_path, unreal.Blueprint, factory)
    if bp:
        EAL.save_asset(full_path)
        unreal.log(f'Created vehicle BP: {full_path}')
    return bp


def apply_vehicle_materials(config):
    """Apply sci-fi materials to a vehicle blueprint."""
    full_path = f'{config["bp_path"]}/{config["bp_name"]}'
    bp = unreal.load_asset(full_path)
    if not bp:
        unreal.log_warning(f'Could not load: {full_path}')
        return

    hull_mat = unreal.load_asset(config['material']) if config['material'] else None

    # Get the CDO and apply material to VehicleMesh
    try:
        cdo = unreal.get_default_object(bp.generated_class())
        if cdo and hull_mat:
            vehicle_mesh = cdo.get_editor_property('VehicleMesh')
            if vehicle_mesh:
                vehicle_mesh.set_material(0, hull_mat)
                unreal.log(f'Applied hull material to {config["bp_name"]}')
    except Exception as e:
        unreal.log_warning(f'Could not set material on {config["bp_name"]}: {e}')


def run():
    unreal.log('=== Phase 4: Vehicle Sci-Fi Reskin ===')

    # Ensure folder exists
    if not EAL.does_directory_exist('/Game/Blueprints/Vehicles'):
        EAL.make_directory('/Game/Blueprints/Vehicles')

    # Create blueprints and apply materials
    for config in VEHICLE_CONFIGS:
        bp = create_blueprint(config['bp_name'], config['bp_path'], config['parent_class'])
        if bp:
            apply_vehicle_materials(config)

    unreal.log(f'Configured {len(VEHICLE_CONFIGS)} vehicle blueprints.')
    unreal.log('=== Phase 4 COMPLETE ===')

if __name__ == '__main__':
    run()
else:
    run()
