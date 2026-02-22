"""
KBot TestMap Population Script
Run from UE Editor: Tools > Execute Python Script > select this file
Creates spawn points, capture points, and blockout geometry for a playable Conquest map.
"""

import unreal

# ============================================================
# CONFIG
# ============================================================
MAP_SIZE = 25000.0  # 250m half-extent (500m x 500m total)
GROUND_Z = 0.0

# Team spawn areas (opposite ends of the map)
TEAM0_SPAWNS = [
    unreal.Vector(-20000, -2000, GROUND_Z + 100),
    unreal.Vector(-20000, 0, GROUND_Z + 100),
    unreal.Vector(-20000, 2000, GROUND_Z + 100),
    unreal.Vector(-19000, -1000, GROUND_Z + 100),
    unreal.Vector(-19000, 1000, GROUND_Z + 100),
]

TEAM1_SPAWNS = [
    unreal.Vector(20000, -2000, GROUND_Z + 100),
    unreal.Vector(20000, 0, GROUND_Z + 100),
    unreal.Vector(20000, 2000, GROUND_Z + 100),
    unreal.Vector(19000, -1000, GROUND_Z + 100),
    unreal.Vector(19000, 1000, GROUND_Z + 100),
]

# Capture points (spread across the map center)
CAPTURE_POINTS = [
    {"name": "A", "pos": unreal.Vector(-10000, 0, GROUND_Z)},
    {"name": "B", "pos": unreal.Vector(-3000, -6000, GROUND_Z)},
    {"name": "C", "pos": unreal.Vector(0, 0, GROUND_Z)},
    {"name": "D", "pos": unreal.Vector(3000, 6000, GROUND_Z)},
    {"name": "E", "pos": unreal.Vector(10000, 0, GROUND_Z)},
]

# Blockout buildings — simple cubes (position, scale, rotation_yaw)
BUILDINGS = [
    # --- Around Point A ---
    {"pos": unreal.Vector(-10500, -1500, GROUND_Z), "scale": unreal.Vector(8, 12, 6), "yaw": 0},
    {"pos": unreal.Vector(-9500, 1500, GROUND_Z), "scale": unreal.Vector(6, 8, 5), "yaw": 15},
    {"pos": unreal.Vector(-10000, 800, GROUND_Z), "scale": unreal.Vector(3, 6, 3), "yaw": 0},  # low wall

    # --- Around Point B ---
    {"pos": unreal.Vector(-3500, -6500, GROUND_Z), "scale": unreal.Vector(10, 10, 7), "yaw": 30},
    {"pos": unreal.Vector(-2500, -5500, GROUND_Z), "scale": unreal.Vector(5, 8, 5), "yaw": 0},
    {"pos": unreal.Vector(-3000, -7500, GROUND_Z), "scale": unreal.Vector(4, 4, 3), "yaw": 45},

    # --- Around Point C (center, most cover) ---
    {"pos": unreal.Vector(-1500, -1500, GROUND_Z), "scale": unreal.Vector(12, 6, 8), "yaw": 0},
    {"pos": unreal.Vector(1500, 1500, GROUND_Z), "scale": unreal.Vector(12, 6, 8), "yaw": 0},
    {"pos": unreal.Vector(0, -3000, GROUND_Z), "scale": unreal.Vector(6, 3, 4), "yaw": 90},
    {"pos": unreal.Vector(0, 3000, GROUND_Z), "scale": unreal.Vector(6, 3, 4), "yaw": 90},
    {"pos": unreal.Vector(-2500, 2500, GROUND_Z), "scale": unreal.Vector(4, 4, 6), "yaw": 0},
    {"pos": unreal.Vector(2500, -2500, GROUND_Z), "scale": unreal.Vector(4, 4, 6), "yaw": 0},

    # --- Around Point D ---
    {"pos": unreal.Vector(3500, 6500, GROUND_Z), "scale": unreal.Vector(10, 10, 7), "yaw": -30},
    {"pos": unreal.Vector(2500, 5500, GROUND_Z), "scale": unreal.Vector(5, 8, 5), "yaw": 0},
    {"pos": unreal.Vector(3000, 7500, GROUND_Z), "scale": unreal.Vector(4, 4, 3), "yaw": -45},

    # --- Around Point E ---
    {"pos": unreal.Vector(10500, 1500, GROUND_Z), "scale": unreal.Vector(8, 12, 6), "yaw": 0},
    {"pos": unreal.Vector(9500, -1500, GROUND_Z), "scale": unreal.Vector(6, 8, 5), "yaw": -15},
    {"pos": unreal.Vector(10000, -800, GROUND_Z), "scale": unreal.Vector(3, 6, 3), "yaw": 0},

    # --- Scattered cover between points ---
    {"pos": unreal.Vector(-6000, -3000, GROUND_Z), "scale": unreal.Vector(3, 8, 4), "yaw": 20},
    {"pos": unreal.Vector(-6000, 3000, GROUND_Z), "scale": unreal.Vector(5, 5, 5), "yaw": 0},
    {"pos": unreal.Vector(6000, 3000, GROUND_Z), "scale": unreal.Vector(3, 8, 4), "yaw": -20},
    {"pos": unreal.Vector(6000, -3000, GROUND_Z), "scale": unreal.Vector(5, 5, 5), "yaw": 0},

    # --- Road barriers / low walls ---
    {"pos": unreal.Vector(-15000, 0, GROUND_Z), "scale": unreal.Vector(2, 12, 2), "yaw": 0},
    {"pos": unreal.Vector(15000, 0, GROUND_Z), "scale": unreal.Vector(2, 12, 2), "yaw": 0},
]

# ============================================================
# HELPERS
# ============================================================
editor_lib = unreal.EditorLevelLibrary
cube_mesh_path = "/Engine/BasicShapes/Cube.Cube"
ground_mesh_path = "/Engine/BasicShapes/Plane.Plane"


def spawn_player_start(location, tag=""):
    """Spawn a PlayerStart at the given location with an optional tag."""
    actor = editor_lib.spawn_actor_from_class(unreal.PlayerStart, location)
    if actor and tag:
        actor.tags.append(tag)
    return actor


def spawn_capture_point(location, point_name):
    """Spawn a KBotCapturePoint at the given location."""
    cp_class = unreal.load_class(None, "/Script/KBot.KBotCapturePoint")
    if not cp_class:
        unreal.log_warning("Could not load KBotCapturePoint class!")
        return None
    actor = editor_lib.spawn_actor_from_class(cp_class, location)
    if actor:
        actor.set_editor_property("PointName", point_name)
    return actor


def spawn_building(location, scale, yaw=0.0):
    """Spawn a static mesh cube as blockout geometry."""
    actor = editor_lib.spawn_actor_from_class(unreal.StaticMeshActor, location)
    if not actor:
        return None

    mesh = unreal.load_asset(cube_mesh_path)
    smc = actor.static_mesh_component
    if smc and mesh:
        smc.set_static_mesh(mesh)
        # Grey concrete-like material
        smc.set_material(0, None)

    actor.set_actor_scale3d(scale)
    rot = unreal.Rotator(0, yaw, 0)
    actor.set_actor_rotation(rot, False)

    # Enable collision
    actor.set_mobility(unreal.ComponentMobility.STATIC)

    return actor


def spawn_ground_plane():
    """Spawn a large ground plane."""
    actor = editor_lib.spawn_actor_from_class(unreal.StaticMeshActor, unreal.Vector(0, 0, GROUND_Z))
    if not actor:
        return None

    mesh = unreal.load_asset(ground_mesh_path)
    smc = actor.static_mesh_component
    if smc and mesh:
        smc.set_static_mesh(mesh)

    # Scale the plane to cover the map (plane is 100x100 by default)
    plane_scale = MAP_SIZE / 50.0  # plane is 100 units, so /50 gives half-extent match
    actor.set_actor_scale3d(unreal.Vector(plane_scale, plane_scale, 1))
    actor.set_mobility(unreal.ComponentMobility.STATIC)
    actor.set_actor_label("Ground")

    return actor


# ============================================================
# MAIN
# ============================================================
def populate_map():
    unreal.log("=== KBot TestMap Population Script ===")

    # --- Ground ---
    unreal.log("Spawning ground plane...")
    spawn_ground_plane()

    # --- Player Starts ---
    unreal.log("Spawning player starts...")
    for i, loc in enumerate(TEAM0_SPAWNS):
        ps = spawn_player_start(loc, "Team0")
        if ps:
            ps.set_actor_label(f"PlayerStart_Team0_{i}")

    for i, loc in enumerate(TEAM1_SPAWNS):
        ps = spawn_player_start(loc, "Team1")
        if ps:
            ps.set_actor_label(f"PlayerStart_Team1_{i}")

    unreal.log(f"  Placed {len(TEAM0_SPAWNS)} Team0 + {len(TEAM1_SPAWNS)} Team1 spawn points")

    # --- Capture Points ---
    unreal.log("Spawning capture points...")
    for cp_data in CAPTURE_POINTS:
        cp = spawn_capture_point(cp_data["pos"], cp_data["name"])
        if cp:
            cp.set_actor_label(f"CapturePoint_{cp_data['name']}")
            unreal.log(f"  Placed capture point {cp_data['name']} at {cp_data['pos']}")

    # --- Blockout Buildings ---
    unreal.log("Spawning blockout buildings...")
    for i, bld in enumerate(BUILDINGS):
        b = spawn_building(bld["pos"], bld["scale"], bld.get("yaw", 0))
        if b:
            b.set_actor_label(f"Building_{i:02d}")

    unreal.log(f"  Placed {len(BUILDINGS)} buildings/walls")

    # --- Directional Light (sun) ---
    unreal.log("Spawning directional light...")
    light = editor_lib.spawn_actor_from_class(
        unreal.DirectionalLight,
        unreal.Vector(0, 0, 5000)
    )
    if light:
        light.set_actor_rotation(unreal.Rotator(-45, 30, 0), False)
        light.set_actor_label("Sun")
        light_comp = light.get_component_by_class(unreal.DirectionalLightComponent)
        if light_comp:
            light_comp.set_editor_property("intensity", 5.0)
            light_comp.set_editor_property("light_color", unreal.Color(255, 245, 230, 255))

    # --- Sky Atmosphere ---
    unreal.log("Spawning sky atmosphere...")
    sky_class = unreal.load_class(None, "/Script/Engine.SkyAtmosphere")
    if sky_class:
        editor_lib.spawn_actor_from_class(sky_class, unreal.Vector(0, 0, 0))

    # --- Sky Light for ambient ---
    unreal.log("Spawning sky light...")
    sky_light = editor_lib.spawn_actor_from_class(unreal.SkyLight, unreal.Vector(0, 0, 1000))
    if sky_light:
        sky_light_comp = sky_light.get_component_by_class(unreal.SkyLightComponent)
        if sky_light_comp:
            sky_light_comp.set_editor_property("source_type", unreal.SkyLightSourceType.SLS_CAPTURED_SCENE)

    unreal.log("=== TestMap population complete! ===")
    unreal.log("Don't forget to: Build > Build Lighting Only")


# Run it
populate_map()
