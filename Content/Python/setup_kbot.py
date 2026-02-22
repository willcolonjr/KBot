"""
KBot Editor Setup Script
========================
Run this in the UE5 Editor Python console to create:
1. Blueprint subclasses for all C++ gameplay classes
2. A basic test map with player starts and cover

Usage: In UE Editor, go to Tools > Execute Python Script, select this file.
Or open the Output Log Python console and run: exec(open(r'<project>/Content/Python/setup_kbot.py').read())
"""

import unreal

def create_blueprint(asset_name, package_path, parent_class_name):
    """Create a Blueprint asset from a C++ parent class."""
    full_path = f'{package_path}/{asset_name}'

    if unreal.EditorAssetLibrary.does_asset_exist(full_path):
        unreal.log_warning(f'Skipping existing asset: {full_path}')
        return None

    # Try to get the class from the unreal module (works for reflected classes)
    parent_class = getattr(unreal, parent_class_name, None)

    if parent_class is None:
        unreal.log_error(f'Could not find class: {parent_class_name}')
        return None

    factory = unreal.BlueprintFactory()
    factory.set_editor_property('ParentClass', parent_class)

    asset_tools = unreal.AssetToolsHelpers.get_asset_tools()
    bp = asset_tools.create_asset(asset_name, package_path, unreal.Blueprint, factory)

    if bp:
        unreal.EditorAssetLibrary.save_asset(full_path)
        unreal.log(f'Created: {full_path}')
    else:
        unreal.log_error(f'Failed to create: {full_path}')

    return bp


def create_all_blueprints():
    """Create Blueprint subclasses for all gameplay C++ classes."""
    blueprints = [
        # Characters
        ('BP_KBotCharacter', '/Game/Blueprints/Characters', 'KBotCharacter'),

        # Weapons
        ('BP_AssaultRifle', '/Game/Blueprints/Weapons', 'KBotWeaponBase'),
        ('BP_SMG', '/Game/Blueprints/Weapons', 'KBotWeaponBase'),
        ('BP_SniperRifle', '/Game/Blueprints/Weapons', 'KBotWeaponBase'),
        ('BP_Shotgun', '/Game/Blueprints/Weapons', 'KBotWeaponBase'),
        ('BP_Pistol', '/Game/Blueprints/Weapons', 'KBotWeaponBase'),
        ('BP_LMG', '/Game/Blueprints/Weapons', 'KBotWeaponBase'),

        # Vehicles
        ('BP_Tank', '/Game/Blueprints/Vehicles', 'KBotTank'),
        ('BP_Helicopter', '/Game/Blueprints/Vehicles', 'KBotHelicopter'),
        ('BP_Jet', '/Game/Blueprints/Vehicles', 'KBotJet'),
        ('BP_Boat', '/Game/Blueprints/Vehicles', 'KBotBoat'),
        ('BP_IFV', '/Game/Blueprints/Vehicles', 'KBotIFV'),
        ('BP_TransportTruck', '/Game/Blueprints/Vehicles', 'KBotTransportTruck'),
        ('BP_Quadbike', '/Game/Blueprints/Vehicles', 'KBotQuadbike'),

        # Game Modes
        ('BP_ConquestGameMode', '/Game/Blueprints/GameModes', 'KBotConquestGameMode'),
        ('BP_BreakthroughGameMode', '/Game/Blueprints/GameModes', 'KBotBreakthroughGameMode'),
    ]

    created = 0
    for asset_name, package_path, parent_class in blueprints:
        bp = create_blueprint(asset_name, package_path, parent_class)
        if bp:
            created += 1

    unreal.log(f'Created {created}/{len(blueprints)} Blueprint assets.')


def setup_test_map():
    """Create a simple test map with player starts, ground, and cover."""

    # Create new level
    unreal.EditorLevelLibrary.new_level('/Game/Maps/TestMap')
    unreal.log('Created new level: TestMap')

    # --- Ground plane (large scaled cube) ---
    try:
        ground = unreal.EditorLevelLibrary.spawn_actor_from_class(
            unreal.StaticMeshActor,
            unreal.Vector(0, 0, 0),
            unreal.Rotator(0, 0, 0)
        )
        if ground:
            cube_mesh = unreal.load_asset('/Engine/BasicShapes/Cube')
            if cube_mesh:
                ground.static_mesh_component.set_static_mesh(cube_mesh)
            ground.set_actor_scale3d(unreal.Vector(500, 500, 1))
            ground.set_actor_label('Ground')
            unreal.log('Spawned ground plane')
    except Exception as e:
        unreal.log_warning(f'Could not create ground: {e}')

    # --- Player Starts ---
    start_positions = [
        # Team 1 spawns (north side)
        (5000, -2000, 200), (5000, 0, 200), (5000, 2000, 200),
        (6000, -1000, 200), (6000, 1000, 200),
        # Team 2 spawns (south side)
        (-5000, -2000, 200), (-5000, 0, 200), (-5000, 2000, 200),
        (-6000, -1000, 200), (-6000, 1000, 200),
    ]

    for i, (x, y, z) in enumerate(start_positions):
        try:
            start = unreal.EditorLevelLibrary.spawn_actor_from_class(
                unreal.PlayerStart,
                unreal.Vector(x, y, z),
                unreal.Rotator(0, 0, 0)
            )
            if start:
                start.set_actor_label(f'PlayerStart_{i}')
        except Exception as e:
            unreal.log_warning(f'Could not spawn PlayerStart_{i}: {e}')

    unreal.log(f'Spawned {len(start_positions)} player starts')

    # --- Cover objects ---
    cover_positions = [
        # Central area cover
        (0, -300, 150), (0, 300, 150),
        (500, 0, 150), (-500, 0, 150),
        # Mid-field cover
        (2000, -1000, 150), (2000, 1000, 150),
        (-2000, -1000, 150), (-2000, 1000, 150),
        (3000, -500, 150), (3000, 500, 150),
        (-3000, -500, 150), (-3000, 500, 150),
        # Near-spawn cover
        (4000, 0, 150), (-4000, 0, 150),
    ]

    for i, (x, y, z) in enumerate(cover_positions):
        try:
            cover = unreal.EditorLevelLibrary.spawn_actor_from_class(
                unreal.StaticMeshActor,
                unreal.Vector(x, y, z),
                unreal.Rotator(0, 0, 0)
            )
            if cover:
                cube_mesh = unreal.load_asset('/Engine/BasicShapes/Cube')
                if cube_mesh:
                    cover.static_mesh_component.set_static_mesh(cube_mesh)
                cover.set_actor_scale3d(unreal.Vector(3, 3, 3))
                cover.set_actor_label(f'Cover_{i}')
        except Exception as e:
            unreal.log_warning(f'Could not spawn cover {i}: {e}')

    unreal.log(f'Spawned {len(cover_positions)} cover objects')

    # --- Capture Points ---
    try:
        cp_class = getattr(unreal, 'KBotCapturePoint', None)
        if cp_class:
            cp_positions = [
                (0, 0, 100, 'Alpha'),
                (3000, 0, 100, 'Bravo'),
                (-3000, 0, 100, 'Charlie'),
                (1500, 2000, 100, 'Delta'),
                (-1500, -2000, 100, 'Echo'),
            ]
            for x, y, z, name in cp_positions:
                cp = unreal.EditorLevelLibrary.spawn_actor_from_class(
                    cp_class,
                    unreal.Vector(x, y, z),
                    unreal.Rotator(0, 0, 0)
                )
                if cp:
                    cp.set_actor_label(f'CapturePoint_{name}')

            unreal.log(f'Spawned {len(cp_positions)} capture points')
        else:
            unreal.log_warning('KBotCapturePoint class not found - skipping capture points')
    except Exception as e:
        unreal.log_warning(f'Could not create capture points: {e}')

    # --- Add a directional light for visibility ---
    try:
        light = unreal.EditorLevelLibrary.spawn_actor_from_class(
            unreal.DirectionalLight,
            unreal.Vector(0, 0, 5000),
            unreal.Rotator(-45, 0, 0)
        )
        if light:
            light.set_actor_label('SunLight')
    except Exception as e:
        unreal.log_warning(f'Could not create light: {e}')

    # --- Add a sky atmosphere ---
    try:
        sky = unreal.EditorLevelLibrary.spawn_actor_from_class(
            unreal.SkyAtmosphere,
            unreal.Vector(0, 0, 0),
            unreal.Rotator(0, 0, 0)
        )
        if sky:
            sky.set_actor_label('SkyAtmosphere')
    except Exception as e:
        unreal.log_warning(f'Could not create sky atmosphere: {e}')

    # Save the level
    try:
        unreal.EditorLevelLibrary.save_current_level()
        unreal.log('Test map saved successfully!')
    except Exception as e:
        unreal.log_warning(f'Could not save level: {e}')


# ==========================================
# Run everything
# ==========================================
unreal.log('========================================')
unreal.log('  KBot Setup Script - Starting...')
unreal.log('========================================')

create_all_blueprints()
setup_test_map()

unreal.log('========================================')
unreal.log('  KBot Setup Complete!')
unreal.log('  - Blueprint subclasses created')
unreal.log('  - TestMap created with player starts,')
unreal.log('    cover, capture points, and lighting')
unreal.log('========================================')
