"""
KBot Phase 6 — Effects & Particle Systems
==========================================
Creates Niagara particle systems for sci-fi weapon effects,
thruster trails, explosions, and ambient station atmosphere.
Run in UE Editor: Tools > Execute Python Script
"""

import unreal

EAL = unreal.EditorAssetLibrary
AT = unreal.AssetToolsHelpers.get_asset_tools()

# ============================================================
# HELPERS
# ============================================================
def ensure_package(path):
    if not EAL.does_directory_exist(path):
        EAL.make_directory(path)

def create_niagara_system(name, package_path):
    """Create a Niagara System asset."""
    full = f'{package_path}/{name}'
    if EAL.does_asset_exist(full):
        unreal.log_warning(f'Niagara system exists: {full}')
        return unreal.load_asset(full)

    # Use NiagaraSystemFactoryNew to create empty system
    try:
        factory = unreal.NiagaraSystemFactoryNew()
        ns = AT.create_asset(name, package_path, unreal.NiagaraSystem, factory)
        if ns:
            EAL.save_asset(full)
            unreal.log(f'Created Niagara system: {full}')
            return ns
    except Exception as e:
        unreal.log_warning(f'Could not create Niagara system {name}: {e}')
    return None


# ============================================================
# EFFECT DEFINITIONS
# ============================================================
"""
We create Niagara system placeholders. The actual emitter logic
uses in-engine templates. Each system gets a descriptive name
and can be further customized in the Niagara editor.
"""

EFFECTS = {
    # Path prefix => list of (system_name, description)
    '/Game/Effects/Weapons': [
        ('NS_PlasmaMuzzleFlash', 'Blue-white burst with energy sparks'),
        ('NS_LaserMuzzleFlash', 'Green compact flash with refraction rings'),
        ('NS_RailgunMuzzleFlash', 'Purple high-energy discharge with coil glow'),
        ('NS_ScatterBlasterFlash', 'Wide orange energy dispersal'),
        ('NS_GatlingLaserFlash', 'Rapid red strobe pulse'),
        ('NS_MissileLaunchSmoke', 'Gray-white missile exhaust trail'),
        ('NS_PlasmaTrail', 'Blue glowing projectile trail'),
        ('NS_LaserBeam', 'Green coherent beam trail'),
        ('NS_RailgunTrail', 'Purple streak with ionization wake'),
        ('NS_BulletTrail', 'Generic high-velocity tracer'),
        ('NS_PlasmaImpact', 'Blue energy splash on hit with sparks'),
        ('NS_LaserImpact', 'Green scorch mark with dissipation'),
        ('NS_MetalImpact', 'Orange sparks showering from metal hit'),
        ('NS_ShieldHitRipple', 'Translucent shield impact ripple'),
    ],
    '/Game/Effects/Vehicles': [
        ('NS_ThrusterTrail_Blue', 'Blue engine exhaust cone with heat haze'),
        ('NS_ThrusterTrail_Orange', 'Orange afterburner flame trail'),
        ('NS_HoverDust', 'Dust particles kicked up by hover repulsors'),
        ('NS_ShieldRecharge', 'Hexagonal shield regeneration shimmer'),
        ('NS_VehicleExplosion', 'Large sci-fi vehicle detonation with shockwave'),
        ('NS_WarpJumpEffect', 'Warp/quantum drive activation sparkle'),
    ],
    '/Game/Effects/Environment': [
        ('NS_FloatingDust', 'Ambient floating dust motes in station air'),
        ('NS_SteamVent', 'Steam/gas venting from station pipes'),
        ('NS_HologramFlicker', 'Holographic display scan line flicker'),
        ('NS_SparkShower', 'Intermittent electrical sparks from damaged conduit'),
        ('NS_AirlockVent', 'Decompression gas venting effect'),
        ('NS_AmbientEmbers', 'Slow-floating emissive particles (atmosphere)'),
    ],
    '/Game/Effects/Characters': [
        ('NS_ShieldBreak', 'Personal shield shatter effect'),
        ('NS_MeleeSwing', 'Energy blade swing arc trail'),
        ('NS_GrenadeExplosion', 'Sci-fi plasma grenade detonation'),
        ('NS_SpawnTeleport', 'Quantum materialization spawn-in effect'),
        ('NS_DeathDissolve', 'Character death dissolve particles'),
    ],
}


def create_all_effects():
    """Create all Niagara effect placeholder systems."""
    total = 0
    for path, effects in EFFECTS.items():
        ensure_package(path)
        for name, desc in effects:
            ns = create_niagara_system(name, path)
            if ns:
                total += 1

    unreal.log(f'Created {total} Niagara effect systems.')
    return total


# ============================================================
# SOUND CUE PLACEHOLDERS
# ============================================================
def create_sound_folders():
    """Create the audio folder structure for sci-fi sounds."""
    audio_folders = [
        '/Game/Audio/Weapons',
        '/Game/Audio/Vehicles',
        '/Game/Audio/Environment',
        '/Game/Audio/UI',
        '/Game/Audio/Music',
    ]
    for path in audio_folders:
        ensure_package(path)
    unreal.log('Audio folder structure created.')


# ============================================================
# MAIN
# ============================================================
def run():
    unreal.log('=== Phase 6: Effects & Particle Systems ===')

    create_all_effects()
    create_sound_folders()

    unreal.log('=== Phase 6 COMPLETE ===')
    unreal.log('NOTE: Open each Niagara system in the editor to configure')
    unreal.log('emitter modules (sprite renderer, color curves, spawn rate, etc.)')

if __name__ == '__main__':
    run()
else:
    run()
