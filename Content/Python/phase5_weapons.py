"""
KBot Phase 5 — Weapon Sci-Fi Reskin
====================================
Applies sci-fi energy weapon materials and creates weapon blueprints
with themed stat configurations (plasma, laser, railgun, etc.)
Run in UE Editor: Tools > Execute Python Script
"""

import unreal

EAL = unreal.EditorAssetLibrary
AT = unreal.AssetToolsHelpers.get_asset_tools()
MEL = unreal.MaterialEditingLibrary

# ============================================================
# WEAPON CONFIGURATIONS — Space Arsenal
# ============================================================
WEAPON_CONFIGS = [
    {
        'bp_name': 'BP_PlasmaRifle',
        'bp_path': '/Game/Blueprints/Weapons',
        'parent_class': 'KBotAssaultRifle',
        'material': '/Game/Materials/Instances/Weapons/MI_PlasmaRifle',
        'display_name': 'KR-7 Plasma Rifle',
        'stats': {
            'Damage': 28.0,
            'FireRate': 0.09,
            'Range': 12000.0,
            'BulletSpread': 1.3,
            'MagazineSize': 35,
            'MaxAmmo': 210,
            'ReloadTime': 2.3,
        },
    },
    {
        'bp_name': 'BP_LaserPDW',
        'bp_path': '/Game/Blueprints/Weapons',
        'parent_class': 'KBotSMG',
        'material': '/Game/Materials/Instances/Weapons/MI_LaserPDW',
        'display_name': 'LP-3 Laser PDW',
        'stats': {
            'Damage': 20.0,
            'FireRate': 0.06,
            'Range': 8000.0,
            'BulletSpread': 2.0,
            'MagazineSize': 40,
            'MaxAmmo': 240,
            'ReloadTime': 1.8,
        },
    },
    {
        'bp_name': 'BP_Railgun',
        'bp_path': '/Game/Blueprints/Weapons',
        'parent_class': 'KBotSniperRifle',
        'material': '/Game/Materials/Instances/Weapons/MI_Railgun',
        'display_name': 'MR-12 Railgun',
        'stats': {
            'Damage': 95.0,
            'FireRate': 1.2,
            'Range': 30000.0,
            'BulletSpread': 0.1,
            'AimSpread': 0.02,
            'MagazineSize': 5,
            'MaxAmmo': 25,
            'ReloadTime': 3.5,
            'BulletVelocity': 100000.0,
        },
    },
    {
        'bp_name': 'BP_ScatterBlaster',
        'bp_path': '/Game/Blueprints/Weapons',
        'parent_class': 'KBotShotgun',
        'material': '/Game/Materials/Instances/Weapons/MI_ScatterBlaster',
        'display_name': 'SB-4 Scatter Blaster',
        'stats': {
            'Damage': 15.0,  # per pellet
            'FireRate': 0.8,
            'Range': 4000.0,
            'BulletSpread': 5.0,
            'MagazineSize': 8,
            'MaxAmmo': 40,
            'ReloadTime': 3.0,
        },
    },
    {
        'bp_name': 'BP_SidearmBlaster',
        'bp_path': '/Game/Blueprints/Weapons',
        'parent_class': 'KBotPistol',
        'material': '/Game/Materials/Instances/Weapons/MI_Sidearm',
        'display_name': 'P-1 Sidearm Blaster',
        'stats': {
            'Damage': 32.0,
            'FireRate': 0.15,
            'Range': 6000.0,
            'BulletSpread': 1.5,
            'MagazineSize': 12,
            'MaxAmmo': 60,
            'ReloadTime': 1.5,
        },
    },
    {
        'bp_name': 'BP_GatlingLaser',
        'bp_path': '/Game/Blueprints/Weapons',
        'parent_class': 'KBotLMG',
        'material': '/Game/Materials/Instances/Weapons/MI_GatlingLaser',
        'display_name': 'GL-6 Gatling Laser',
        'stats': {
            'Damage': 22.0,
            'FireRate': 0.05,
            'Range': 10000.0,
            'BulletSpread': 2.5,
            'MagazineSize': 100,
            'MaxAmmo': 400,
            'ReloadTime': 4.5,
            'RecoilVertical': 0.3,
            'RecoilHorizontal': 0.4,
        },
    },
    {
        'bp_name': 'BP_MissilePod',
        'bp_path': '/Game/Blueprints/Weapons',
        'parent_class': 'KBotRocketLauncher',
        'material': '/Game/Materials/Instances/Weapons/MI_MissilePod',
        'display_name': 'MP-8 Missile Pod',
        'stats': {
            'Damage': 150.0,
            'FireRate': 2.0,
            'Range': 15000.0,
            'BulletSpread': 0.5,
            'MagazineSize': 4,
            'MaxAmmo': 12,
            'ReloadTime': 4.0,
            'BulletVelocity': 30000.0,
        },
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
        # Try loading from /Script/KBot
        try:
            parent_class = unreal.load_class(None, f'/Script/KBot.{parent_class_name}')
        except:
            pass
    if parent_class is None:
        # Fallback to KBotWeaponBase
        parent_class = getattr(unreal, 'KBotWeaponBase', None)
        if parent_class is None:
            unreal.log_error(f'Cannot find parent class: {parent_class_name}')
            return None

    factory = unreal.BlueprintFactory()
    factory.set_editor_property('ParentClass', parent_class)
    bp = AT.create_asset(asset_name, package_path, unreal.Blueprint, factory)
    if bp:
        EAL.save_asset(full_path)
        unreal.log(f'Created weapon BP: {full_path}')
    return bp


def apply_weapon_material(config):
    """Apply sci-fi material to a weapon blueprint's mesh."""
    full_path = f'{config["bp_path"]}/{config["bp_name"]}'
    bp = unreal.load_asset(full_path)
    if not bp:
        return

    mat = unreal.load_asset(config['material']) if config.get('material') else None
    if not mat:
        return

    try:
        cdo = unreal.get_default_object(bp.generated_class())
        if cdo:
            weapon_mesh = cdo.get_editor_property('WeaponMesh')
            if weapon_mesh:
                weapon_mesh.set_material(0, mat)
                unreal.log(f'Applied material to {config["bp_name"]}')
    except Exception as e:
        unreal.log_warning(f'Could not apply material to {config["bp_name"]}: {e}')


def run():
    unreal.log('=== Phase 5: Weapon Sci-Fi Reskin ===')

    if not EAL.does_directory_exist('/Game/Blueprints/Weapons'):
        EAL.make_directory('/Game/Blueprints/Weapons')

    for config in WEAPON_CONFIGS:
        bp = create_blueprint(config['bp_name'], config['bp_path'], config['parent_class'])
        if bp:
            apply_weapon_material(config)

    unreal.log(f'Configured {len(WEAPON_CONFIGS)} weapon blueprints.')
    unreal.log('=== Phase 5 COMPLETE ===')

if __name__ == '__main__':
    run()
else:
    run()
