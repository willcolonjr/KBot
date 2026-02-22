"""
KBot Phase 2 — Space Station Environment Map
=============================================
Creates a sci-fi space station map with corridors, hangars, control rooms,
capture points with holographic markers, and a space skybox.
Run in UE Editor: Tools > Execute Python Script
"""

import unreal
import math

EAL = unreal.EditorAssetLibrary
ELL = unreal.EditorLevelLibrary

# ============================================================
# CONFIG
# ============================================================
MAP_PATH = '/Game/Maps/SpaceStation'
CUBE_MESH_PATH = '/Engine/BasicShapes/Cube'
CYLINDER_MESH_PATH = '/Engine/BasicShapes/Cylinder'
SPHERE_MESH_PATH = '/Engine/BasicShapes/Sphere'
PLANE_MESH_PATH = '/Engine/BasicShapes/Plane'

# Material instance paths (created by Phase 1)
MI_WALL = '/Game/Materials/Instances/Environment/MI_StationWall'
MI_FLOOR = '/Game/Materials/Instances/Environment/MI_StationFloor'
MI_CEILING = '/Game/Materials/Instances/Environment/MI_StationCeiling'
MI_HULL = '/Game/Materials/Instances/Environment/MI_HullExterior'
MI_HOLO_NEUTRAL = '/Game/Materials/Instances/Effects/MI_CaptureHolo_Neutral'

# ============================================================
# HELPERS
# ============================================================
def load_mesh(path):
    return unreal.load_asset(path)

def load_material(path):
    mat = unreal.load_asset(path)
    if not mat:
        unreal.log_warning(f'Material not found: {path} — using default')
    return mat

def spawn_static_mesh(label, mesh, material, pos, rot, scale):
    """Spawn a StaticMeshActor with given transform and material."""
    actor = ELL.spawn_actor_from_class(
        unreal.StaticMeshActor,
        unreal.Vector(pos[0], pos[1], pos[2]),
        unreal.Rotator(rot[0], rot[1], rot[2])
    )
    if actor:
        actor.set_actor_label(label)
        actor.set_actor_scale3d(unreal.Vector(scale[0], scale[1], scale[2]))
        smc = actor.static_mesh_component
        if mesh:
            smc.set_static_mesh(mesh)
        if material:
            smc.set_material(0, material)
        smc.set_mobility(unreal.ComponentMobility.STATIC)
    return actor

def spawn_point_light(label, pos, color, intensity=5000.0, radius=1000.0):
    """Spawn a point light."""
    actor = ELL.spawn_actor_from_class(
        unreal.PointLight,
        unreal.Vector(pos[0], pos[1], pos[2])
    )
    if actor:
        actor.set_actor_label(label)
        lc = actor.point_light_component
        lc.set_light_color(unreal.LinearColor(color[0], color[1], color[2], 1.0))
        lc.set_editor_property('Intensity', intensity)
        lc.set_editor_property('AttenuationRadius', radius)
    return actor

def spawn_spot_light(label, pos, rot, color, intensity=10000.0, inner_angle=22.0, outer_angle=44.0):
    """Spawn a spot light."""
    actor = ELL.spawn_actor_from_class(
        unreal.SpotLight,
        unreal.Vector(pos[0], pos[1], pos[2]),
        unreal.Rotator(rot[0], rot[1], rot[2])
    )
    if actor:
        actor.set_actor_label(label)
        sc = actor.spot_light_component
        sc.set_light_color(unreal.LinearColor(color[0], color[1], color[2], 1.0))
        sc.set_editor_property('Intensity', intensity)
        sc.set_editor_property('InnerConeAngle', inner_angle)
        sc.set_editor_property('OuterConeAngle', outer_angle)
    return actor

def spawn_player_start(label, pos, rot_yaw=0):
    actor = ELL.spawn_actor_from_class(
        unreal.PlayerStart,
        unreal.Vector(pos[0], pos[1], pos[2]),
        unreal.Rotator(0, rot_yaw, 0)
    )
    if actor:
        actor.set_actor_label(label)
    return actor

# ============================================================
# SPACE STATION LAYOUT
# ============================================================
"""
Layout (top-down, X is forward, Y is right):

  [Hangar A] ---- [Corridor A] ---- [Central Hub] ---- [Corridor B] ---- [Hangar B]
  (Team 0 spawn)        |              (Point C)             |        (Team 1 spawn)
                    [Point A]                            [Point E]
                         |                                    |
                    [Side Room A]    [Control Room]    [Side Room B]
                                      (Point B/D)
"""

# All measurements in Unreal units (1 UU = 1 cm)
FLOOR_Z = 0
WALL_HEIGHT = 600
ROOM_HEIGHT = 500  # Height of ceiling above floor

def build_room(name, center, size_x, size_y, cube_mesh, wall_mat, floor_mat, ceil_mat):
    """Build a rectangular room with floor, ceiling, and 4 walls."""
    cx, cy = center
    hx, hy = size_x / 2, size_y / 2
    wall_thick = 50

    # Floor
    spawn_static_mesh(
        f'{name}_Floor', cube_mesh, floor_mat,
        (cx, cy, FLOOR_Z - 25), (0, 0, 0),
        (size_x / 100, size_y / 100, 0.5)
    )

    # Ceiling
    spawn_static_mesh(
        f'{name}_Ceiling', cube_mesh, ceil_mat,
        (cx, cy, ROOM_HEIGHT + 25), (0, 0, 0),
        (size_x / 100, size_y / 100, 0.5)
    )

    # Walls (North, South, East, West)
    # North wall (+X)
    spawn_static_mesh(
        f'{name}_Wall_N', cube_mesh, wall_mat,
        (cx + hx, cy, ROOM_HEIGHT / 2), (0, 0, 0),
        (wall_thick / 100, size_y / 100, ROOM_HEIGHT / 100)
    )
    # South wall (-X)
    spawn_static_mesh(
        f'{name}_Wall_S', cube_mesh, wall_mat,
        (cx - hx, cy, ROOM_HEIGHT / 2), (0, 0, 0),
        (wall_thick / 100, size_y / 100, ROOM_HEIGHT / 100)
    )
    # East wall (+Y)
    spawn_static_mesh(
        f'{name}_Wall_E', cube_mesh, wall_mat,
        (cx, cy + hy, ROOM_HEIGHT / 2), (0, 0, 0),
        (size_x / 100, wall_thick / 100, ROOM_HEIGHT / 100)
    )
    # West wall (-Y)
    spawn_static_mesh(
        f'{name}_Wall_W', cube_mesh, wall_mat,
        (cx, cy - hy, ROOM_HEIGHT / 2), (0, 0, 0),
        (size_x / 100, wall_thick / 100, ROOM_HEIGHT / 100)
    )

def build_corridor(name, start, end, width, cube_mesh, wall_mat, floor_mat, ceil_mat):
    """Build a corridor between two points."""
    sx, sy = start
    ex, ey = end
    cx = (sx + ex) / 2
    cy = (sy + ey) / 2
    length = math.sqrt((ex - sx) ** 2 + (ey - sy) ** 2)
    angle = math.degrees(math.atan2(ey - sy, ex - sx))

    # Floor
    spawn_static_mesh(
        f'{name}_Floor', cube_mesh, floor_mat,
        (cx, cy, FLOOR_Z - 25), (0, angle, 0),
        (length / 100, width / 100, 0.5)
    )

    # Ceiling
    spawn_static_mesh(
        f'{name}_Ceiling', cube_mesh, ceil_mat,
        (cx, cy, ROOM_HEIGHT + 25), (0, angle, 0),
        (length / 100, width / 100, 0.5)
    )

    # Side walls (perpendicular to corridor direction)
    perp_x = -math.sin(math.radians(angle)) * width / 2
    perp_y = math.cos(math.radians(angle)) * width / 2

    spawn_static_mesh(
        f'{name}_Wall_L', cube_mesh, wall_mat,
        (cx + perp_x, cy + perp_y, ROOM_HEIGHT / 2), (0, angle, 0),
        (length / 100, 0.5, ROOM_HEIGHT / 100)
    )
    spawn_static_mesh(
        f'{name}_Wall_R', cube_mesh, wall_mat,
        (cx - perp_x, cy - perp_y, ROOM_HEIGHT / 2), (0, angle, 0),
        (length / 100, 0.5, ROOM_HEIGHT / 100)
    )


def add_props(cube_mesh, cylinder_mesh, wall_mat, floor_mat):
    """Add sci-fi props: crates, terminals, server racks, barrels."""

    # --- Cargo Crates (various sizes, scattered) ---
    crate_positions = [
        # Hangar A crates
        ((-18000, -1500, 75), (1.5, 1.0, 1.5)),
        ((-18000, -1200, 50), (1.0, 0.8, 1.0)),
        ((-17500, -2000, 100), (2.0, 1.5, 2.0)),
        ((-17500, 1500, 60), (1.2, 1.0, 1.2)),
        # Hangar B crates
        ((18000, -1500, 75), (1.5, 1.0, 1.5)),
        ((18000, 1200, 50), (1.0, 0.8, 1.0)),
        ((17500, 2000, 100), (2.0, 1.5, 2.0)),
        # Central Hub crates
        ((0, -2500, 60), (1.2, 0.8, 1.2)),
        ((0, 2500, 60), (1.2, 0.8, 1.2)),
        ((500, -2800, 40), (0.8, 0.6, 0.8)),
    ]
    for i, (pos, scale) in enumerate(crate_positions):
        spawn_static_mesh(f'Crate_{i}', cube_mesh, wall_mat, pos, (0, 15 * i, 0), scale)

    # --- Server Rack / Terminal columns ---
    terminal_positions = [
        # Control Room terminals
        ((-3000, 5000, 150), (0.4, 0.4, 3.0)),
        ((-2000, 5000, 150), (0.4, 0.4, 3.0)),
        ((-1000, 5000, 150), (0.4, 0.4, 3.0)),
        ((1000, 5000, 150), (0.4, 0.4, 3.0)),
        ((2000, 5000, 150), (0.4, 0.4, 3.0)),
        # Central Hub pillars
        ((-1500, -1500, ROOM_HEIGHT / 2), (0.6, 0.6, ROOM_HEIGHT / 100)),
        ((1500, -1500, ROOM_HEIGHT / 2), (0.6, 0.6, ROOM_HEIGHT / 100)),
        ((-1500, 1500, ROOM_HEIGHT / 2), (0.6, 0.6, ROOM_HEIGHT / 100)),
        ((1500, 1500, ROOM_HEIGHT / 2), (0.6, 0.6, ROOM_HEIGHT / 100)),
    ]
    for i, (pos, scale) in enumerate(terminal_positions):
        spawn_static_mesh(f'Terminal_{i}', cylinder_mesh, wall_mat, pos, (0, 0, 0), scale)

    # --- Barrels ---
    barrel_positions = [
        ((-8000, -600, 60), (0.5, 0.5, 1.2)),
        ((-8000, 600, 60), (0.5, 0.5, 1.2)),
        ((8000, -600, 60), (0.5, 0.5, 1.2)),
        ((8000, 600, 60), (0.5, 0.5, 1.2)),
    ]
    for i, (pos, scale) in enumerate(barrel_positions):
        spawn_static_mesh(f'Barrel_{i}', cylinder_mesh, floor_mat, pos, (0, 0, 0), scale)

    # --- Cover walls (waist-high) ---
    cover_positions = [
        # Corridor A cover
        ((-12000, -400, 50), (2.0, 0.3, 1.0), 0),
        ((-12000, 400, 50), (2.0, 0.3, 1.0), 0),
        ((-10000, 0, 50), (0.3, 2.0, 1.0), 0),
        # Corridor B cover
        ((12000, -400, 50), (2.0, 0.3, 1.0), 0),
        ((12000, 400, 50), (2.0, 0.3, 1.0), 0),
        ((10000, 0, 50), (0.3, 2.0, 1.0), 0),
        # Central Hub cover
        ((-2000, 0, 50), (0.3, 3.0, 1.0), 0),
        ((2000, 0, 50), (0.3, 3.0, 1.0), 0),
        ((0, -1500, 50), (3.0, 0.3, 1.0), 0),
        ((0, 1500, 50), (3.0, 0.3, 1.0), 0),
    ]
    for i, (pos, scale, yaw) in enumerate(cover_positions):
        spawn_static_mesh(f'Cover_{i}', cube_mesh, wall_mat, pos, (0, yaw, 0), scale)


def add_lighting():
    """Add atmospheric sci-fi lighting throughout the station."""

    # --- Ambient lights in corridors (cool blue/white) ---
    corridor_lights = [
        ('Light_CorridorA_1', (-14000, 0, 450), (0.6, 0.8, 1.0), 8000, 2000),
        ('Light_CorridorA_2', (-11000, 0, 450), (0.6, 0.8, 1.0), 8000, 2000),
        ('Light_CorridorB_1', (14000, 0, 450), (0.6, 0.8, 1.0), 8000, 2000),
        ('Light_CorridorB_2', (11000, 0, 450), (0.6, 0.8, 1.0), 8000, 2000),
    ]
    for name, pos, color, intensity, radius in corridor_lights:
        spawn_point_light(name, pos, color, intensity, radius)

    # --- Central Hub lights (brighter, more dramatic) ---
    hub_lights = [
        ('Light_Hub_Center', (0, 0, 480), (0.7, 0.85, 1.0), 15000, 4000),
        ('Light_Hub_NE', (2000, 2000, 450), (0.5, 0.7, 1.0), 5000, 1500),
        ('Light_Hub_NW', (2000, -2000, 450), (0.5, 0.7, 1.0), 5000, 1500),
        ('Light_Hub_SE', (-2000, 2000, 450), (0.5, 0.7, 1.0), 5000, 1500),
        ('Light_Hub_SW', (-2000, -2000, 450), (0.5, 0.7, 1.0), 5000, 1500),
    ]
    for name, pos, color, intensity, radius in hub_lights:
        spawn_point_light(name, pos, color, intensity, radius)

    # --- Hangar lights (warm industrial) ---
    hangar_lights = [
        ('Light_HangarA_1', (-18000, -1500, 450), (1.0, 0.9, 0.7), 10000, 3000),
        ('Light_HangarA_2', (-18000, 1500, 450), (1.0, 0.9, 0.7), 10000, 3000),
        ('Light_HangarB_1', (18000, -1500, 450), (1.0, 0.9, 0.7), 10000, 3000),
        ('Light_HangarB_2', (18000, 1500, 450), (1.0, 0.9, 0.7), 10000, 3000),
    ]
    for name, pos, color, intensity, radius in hangar_lights:
        spawn_point_light(name, pos, color, intensity, radius)

    # --- Control Room (green accent) ---
    spawn_point_light('Light_ControlRoom', (0, 5000, 450), (0.3, 0.8, 0.5), 8000, 2500)

    # --- Emergency/accent red lights ---
    spawn_point_light('Light_Emergency_A', (-8000, 0, 400), (1.0, 0.2, 0.1), 3000, 1000)
    spawn_point_light('Light_Emergency_B', (8000, 0, 400), (1.0, 0.2, 0.1), 3000, 1000)

    # --- Spot lights pointing down at capture objectives ---
    spawn_spot_light('Spot_PointA', (-8000, 0, 490), (-90, 0, 0), (0.3, 0.6, 1.0), 15000, 15, 30)
    spawn_spot_light('Spot_PointC', (0, 0, 490), (-90, 0, 0), (1.0, 1.0, 1.0), 20000, 20, 40)
    spawn_spot_light('Spot_PointE', (8000, 0, 490), (-90, 0, 0), (0.3, 0.6, 1.0), 15000, 15, 30)

    # --- Directional light (simulating sun through windows — very subtle) ---
    dir_light = ELL.spawn_actor_from_class(
        unreal.DirectionalLight,
        unreal.Vector(0, 0, 1000),
        unreal.Rotator(-45, 30, 0)
    )
    if dir_light:
        dir_light.set_actor_label('SpaceSunLight')
        dlc = dir_light.light_component
        dlc.set_light_color(unreal.LinearColor(0.8, 0.85, 1.0, 1.0))
        dlc.set_editor_property('Intensity', 2.0)

    # --- Sky/atmosphere (space) ---
    # Spawn exponential height fog for subtle atmospheric haze
    fog = ELL.spawn_actor_from_class(
        unreal.ExponentialHeightFog,
        unreal.Vector(0, 0, 200)
    )
    if fog:
        fog.set_actor_label('StationFog')
        fc = fog.get_component_by_class(unreal.ExponentialHeightFogComponent)
        if fc:
            fc.set_editor_property('FogDensity', 0.001)
            fc.set_editor_property('FogInscatteringColor', unreal.LinearColor(0.05, 0.08, 0.15, 1.0))

    unreal.log('Lighting setup complete.')


def add_capture_points(sphere_mesh, holo_mat):
    """Place capture point actors with holographic marker spheres."""

    capture_points = [
        {'name': 'Alpha', 'letter': 'A', 'pos': (-8000, 0, FLOOR_Z)},
        {'name': 'Bravo', 'letter': 'B', 'pos': (-3000, 4000, FLOOR_Z)},
        {'name': 'Charlie', 'letter': 'C', 'pos': (0, 0, FLOOR_Z)},
        {'name': 'Delta', 'letter': 'D', 'pos': (3000, 4000, FLOOR_Z)},
        {'name': 'Echo', 'letter': 'E', 'pos': (8000, 0, FLOOR_Z)},
    ]

    bp_class = unreal.load_asset('/Game/Blueprints/GameModes/BP_ConquestGameMode')

    for cp in capture_points:
        # Holographic marker sphere above the capture point
        marker = spawn_static_mesh(
            f'Holo_{cp["letter"]}', sphere_mesh, holo_mat,
            (cp['pos'][0], cp['pos'][1], 300), (0, 0, 0),
            (1.5, 1.5, 1.5)
        )

        # Spawn the actual capture point actor (C++ class)
        try:
            cp_class = unreal.load_class(None, '/Script/KBot.KBotCapturePoint')
            if cp_class:
                cp_actor = ELL.spawn_actor_from_class(
                    cp_class,
                    unreal.Vector(cp['pos'][0], cp['pos'][1], cp['pos'][2])
                )
                if cp_actor:
                    cp_actor.set_actor_label(f'CapturePoint_{cp["letter"]}')
                    cp_actor.set_editor_property('PointName', cp['letter'])
        except Exception as e:
            unreal.log_warning(f'Could not spawn CapturePoint {cp["letter"]}: {e}')

    unreal.log(f'Placed {len(capture_points)} capture points.')


def add_spawn_points():
    """Place team spawn points in the hangars."""

    # Team 0 spawns (Hangar A, -X side)
    team0_spawns = [
        (-19000, -2000, 100),
        (-19000, 0, 100),
        (-19000, 2000, 100),
        (-18500, -1000, 100),
        (-18500, 1000, 100),
        (-20000, -1500, 100),
        (-20000, 1500, 100),
        (-19500, 0, 100),
    ]

    # Team 1 spawns (Hangar B, +X side)
    team1_spawns = [
        (19000, -2000, 100),
        (19000, 0, 100),
        (19000, 2000, 100),
        (18500, -1000, 100),
        (18500, 1000, 100),
        (20000, -1500, 100),
        (20000, 1500, 100),
        (19500, 0, 100),
    ]

    for i, pos in enumerate(team0_spawns):
        spawn_player_start(f'Spawn_Team0_{i}', pos, 0)

    for i, pos in enumerate(team1_spawns):
        spawn_player_start(f'Spawn_Team1_{i}', pos, 180)

    unreal.log(f'Placed {len(team0_spawns) + len(team1_spawns)} spawn points.')


# ============================================================
# MAIN
# ============================================================
def run():
    unreal.log('=== Phase 2: Building Space Station Map ===')

    # Create new level
    ELL.new_level(MAP_PATH)
    unreal.log(f'Created new level: {MAP_PATH}')

    # Load meshes
    cube_mesh = load_mesh(CUBE_MESH_PATH)
    cylinder_mesh = load_mesh(CYLINDER_MESH_PATH)
    sphere_mesh = load_mesh(SPHERE_MESH_PATH)

    # Load materials
    wall_mat = load_material(MI_WALL)
    floor_mat = load_material(MI_FLOOR)
    ceil_mat = load_material(MI_CEILING)
    hull_mat = load_material(MI_HULL)
    holo_mat = load_material(MI_HOLO_NEUTRAL)

    # === BUILD ROOMS ===
    # Hangar A (Team 0 spawn) — large room at -X end
    build_room('HangarA', (-18500, 0), 5000, 8000, cube_mesh, wall_mat, floor_mat, ceil_mat)

    # Hangar B (Team 1 spawn) — large room at +X end
    build_room('HangarB', (18500, 0), 5000, 8000, cube_mesh, wall_mat, floor_mat, ceil_mat)

    # Central Hub (main fight area) — large open room
    build_room('CentralHub', (0, 0), 7000, 7000, cube_mesh, wall_mat, floor_mat, ceil_mat)

    # Control Room (south of hub)
    build_room('ControlRoom', (0, 5000), 5000, 4000, cube_mesh, wall_mat, floor_mat, ceil_mat)

    # Side Room A (near corridor A junction)
    build_room('SideRoomA', (-8000, 3000), 3000, 3000, cube_mesh, wall_mat, floor_mat, ceil_mat)

    # Side Room B (near corridor B junction)
    build_room('SideRoomB', (8000, 3000), 3000, 3000, cube_mesh, wall_mat, floor_mat, ceil_mat)

    # === BUILD CORRIDORS ===
    # Corridor A: Hangar A to Central Hub
    build_corridor('CorridorA', (-16000, 0), (-3500, 0), 1500, cube_mesh, wall_mat, floor_mat, ceil_mat)

    # Corridor B: Central Hub to Hangar B
    build_corridor('CorridorB', (3500, 0), (16000, 0), 1500, cube_mesh, wall_mat, floor_mat, ceil_mat)

    # Corridor to Control Room
    build_corridor('CorridorCtrl', (0, 3500), (0, 3000), 1200, cube_mesh, wall_mat, floor_mat, ceil_mat)

    # Corridor to Side Room A
    build_corridor('CorridorSideA', (-8000, 0), (-8000, 1500), 1000, cube_mesh, wall_mat, floor_mat, ceil_mat)

    # Corridor to Side Room B
    build_corridor('CorridorSideB', (8000, 0), (8000, 1500), 1000, cube_mesh, wall_mat, floor_mat, ceil_mat)

    # === EXTERIOR HULL (visible from windows / outside) ===
    # Large ground plane below (simulating station exterior)
    spawn_static_mesh('StationExterior', cube_mesh, hull_mat,
                      (0, 0, -200), (0, 0, 0), (500, 500, 1))

    # === POPULATE ===
    add_props(cube_mesh, cylinder_mesh, wall_mat, floor_mat)
    add_lighting()
    add_capture_points(sphere_mesh, holo_mat)
    add_spawn_points()

    # Save the level
    ELL.save_current_level()
    unreal.log('=== Phase 2 COMPLETE — Space Station Map Built ===')

if __name__ == '__main__':
    run()
else:
    run()
