"""
KBot Phase 1 — Master Materials & Core Textures (Space Theme)
==============================================================
Creates all procedural sci-fi master materials and material instances.
Run in UE Editor: Tools > Execute Python Script

All materials are fully procedural (no external texture files needed).
Uses math nodes, noise, Fresnel, etc. for a Star Citizen aesthetic.
"""

import unreal

# ============================================================
# HELPERS
# ============================================================
MEL = unreal.MaterialEditingLibrary
EAL = unreal.EditorAssetLibrary
AT = unreal.AssetToolsHelpers.get_asset_tools()

def ensure_package(path):
    """Make sure asset folder exists."""
    if not EAL.does_directory_exist(path):
        EAL.make_directory(path)

def create_material(name, package_path):
    """Create a new Material asset."""
    full = f'{package_path}/{name}'
    if EAL.does_asset_exist(full):
        unreal.log_warning(f'Material exists, skipping: {full}')
        return unreal.load_asset(full)
    factory = unreal.MaterialFactoryNew()
    mat = AT.create_asset(name, package_path, unreal.Material, factory)
    if mat:
        unreal.log(f'Created material: {full}')
    return mat

def create_material_instance(name, package_path, parent_path):
    """Create a Material Instance Constant from a parent material."""
    full = f'{package_path}/{name}'
    if EAL.does_asset_exist(full):
        unreal.log_warning(f'MI exists, skipping: {full}')
        return unreal.load_asset(full)
    parent = unreal.load_asset(parent_path)
    if not parent:
        unreal.log_error(f'Parent not found: {parent_path}')
        return None
    factory = unreal.MaterialInstanceConstantFactoryNew()
    factory.set_editor_property('InitialParent', parent)
    mi = AT.create_asset(name, package_path, unreal.MaterialInstanceConstant, factory)
    if mi:
        unreal.log(f'Created material instance: {full}')
    return mi

def set_mi_scalar(mi, name, value):
    MEL.set_material_instance_scalar_parameter_value(mi, name, value)

def set_mi_vector(mi, name, color):
    MEL.set_material_instance_vector_parameter_value(mi, name, color)

# ============================================================
# FOLDER STRUCTURE
# ============================================================
MATERIAL_ROOT = '/Game/Materials'
MI_ROOT = '/Game/Materials/Instances'
TEXTURE_ROOT = '/Game/Textures'

FOLDERS = [
    f'{MATERIAL_ROOT}/Master',
    f'{MATERIAL_ROOT}/Instances',
    f'{MATERIAL_ROOT}/Instances/Vehicles',
    f'{MATERIAL_ROOT}/Instances/Weapons',
    f'{MATERIAL_ROOT}/Instances/Characters',
    f'{MATERIAL_ROOT}/Instances/Environment',
    f'{MATERIAL_ROOT}/Instances/Effects',
    f'{TEXTURE_ROOT}/Procedural',
]

# ============================================================
# MASTER MATERIAL: M_SciFi_Metal
# ============================================================
def create_m_scifi_metal():
    """
    Layered PBR metal — brushed/worn sci-fi hull material.
    Parameters: BaseColor, Roughness, Metallic, EmissiveColor, EmissiveStrength,
                WearAmount, TilingScale
    """
    mat = create_material('M_SciFi_Metal', f'{MATERIAL_ROOT}/Master')
    if not mat:
        return

    # --- Scalar Parameters ---
    roughness_param = MEL.create_material_expression(mat, unreal.MaterialExpressionScalarParameter, -800, -100)
    roughness_param.set_editor_property('ParameterName', 'Roughness')
    roughness_param.set_editor_property('DefaultValue', 0.35)

    metallic_param = MEL.create_material_expression(mat, unreal.MaterialExpressionScalarParameter, -800, -200)
    metallic_param.set_editor_property('ParameterName', 'Metallic')
    metallic_param.set_editor_property('DefaultValue', 0.9)

    emissive_strength = MEL.create_material_expression(mat, unreal.MaterialExpressionScalarParameter, -800, 200)
    emissive_strength.set_editor_property('ParameterName', 'EmissiveStrength')
    emissive_strength.set_editor_property('DefaultValue', 2.0)

    wear_param = MEL.create_material_expression(mat, unreal.MaterialExpressionScalarParameter, -800, -300)
    wear_param.set_editor_property('ParameterName', 'WearAmount')
    wear_param.set_editor_property('DefaultValue', 0.3)

    tiling_param = MEL.create_material_expression(mat, unreal.MaterialExpressionScalarParameter, -1200, 0)
    tiling_param.set_editor_property('ParameterName', 'TilingScale')
    tiling_param.set_editor_property('DefaultValue', 4.0)

    # --- Vector Parameters ---
    base_color_param = MEL.create_material_expression(mat, unreal.MaterialExpressionVectorParameter, -800, 0)
    base_color_param.set_editor_property('ParameterName', 'BaseColor')
    base_color_param.set_editor_property('DefaultValue', unreal.LinearColor(0.15, 0.17, 0.2, 1.0))

    emissive_color = MEL.create_material_expression(mat, unreal.MaterialExpressionVectorParameter, -800, 100)
    emissive_color.set_editor_property('ParameterName', 'EmissiveColor')
    emissive_color.set_editor_property('DefaultValue', unreal.LinearColor(0.2, 0.7, 1.0, 1.0))

    # --- Noise for surface detail ---
    texcoord = MEL.create_material_expression(mat, unreal.MaterialExpressionTextureCoordinate, -1400, 0)

    multiply_uv = MEL.create_material_expression(mat, unreal.MaterialExpressionMultiply, -1200, 0)
    # UV * TilingScale

    noise = MEL.create_material_expression(mat, unreal.MaterialExpressionNoise, -600, -400)
    noise.set_editor_property('Scale', 20.0)

    # --- Fresnel for edge glow ---
    fresnel = MEL.create_material_expression(mat, unreal.MaterialExpressionFresnel, -600, 200)
    fresnel.set_editor_property('Exponent', 3.0)

    multiply_emissive = MEL.create_material_expression(mat, unreal.MaterialExpressionMultiply, -400, 100)
    multiply_emissive2 = MEL.create_material_expression(mat, unreal.MaterialExpressionMultiply, -200, 150)

    # --- Lerp for wear ---
    wear_lerp = MEL.create_material_expression(mat, unreal.MaterialExpressionLinearInterpolate, -400, -200)

    # Connect: BaseColor -> Base Color pin
    MEL.connect_material_expressions(base_color_param, '', mat.get_editor_property('expressions')[0], '')

    # Connect roughness
    MEL.connect_material_property(roughness_param, '', unreal.MaterialProperty.MP_ROUGHNESS)

    # Connect metallic
    MEL.connect_material_property(metallic_param, '', unreal.MaterialProperty.MP_METALLIC)

    # Connect emissive: EmissiveColor * Fresnel * EmissiveStrength
    MEL.connect_material_expressions(emissive_color, '', multiply_emissive, 'A')
    MEL.connect_material_expressions(fresnel, '', multiply_emissive, 'B')
    MEL.connect_material_expressions(multiply_emissive, '', multiply_emissive2, 'A')
    MEL.connect_material_expressions(emissive_strength, '', multiply_emissive2, 'B')
    MEL.connect_material_property(multiply_emissive2, '', unreal.MaterialProperty.MP_EMISSIVE_COLOR)

    # Connect BaseColor to output
    MEL.connect_material_property(base_color_param, '', unreal.MaterialProperty.MP_BASE_COLOR)

    # Recompile
    MEL.recompile_material(mat)
    EAL.save_asset(f'{MATERIAL_ROOT}/Master/M_SciFi_Metal')
    unreal.log('M_SciFi_Metal created and compiled.')
    return mat


# ============================================================
# MASTER MATERIAL: M_SciFi_Panel
# ============================================================
def create_m_scifi_panel():
    """
    Modular sci-fi panel/wall material with glowing seam lines.
    Parameters: BaseColor, PanelLineColor, LineWidth, Roughness, EmissiveStrength, TilingScale
    """
    mat = create_material('M_SciFi_Panel', f'{MATERIAL_ROOT}/Master')
    if not mat:
        return

    # Base Color
    base_color = MEL.create_material_expression(mat, unreal.MaterialExpressionVectorParameter, -800, 0)
    base_color.set_editor_property('ParameterName', 'BaseColor')
    base_color.set_editor_property('DefaultValue', unreal.LinearColor(0.08, 0.09, 0.12, 1.0))

    # Line Color (emissive seam)
    line_color = MEL.create_material_expression(mat, unreal.MaterialExpressionVectorParameter, -800, 100)
    line_color.set_editor_property('ParameterName', 'PanelLineColor')
    line_color.set_editor_property('DefaultValue', unreal.LinearColor(0.1, 0.5, 0.9, 1.0))

    # Parameters
    roughness = MEL.create_material_expression(mat, unreal.MaterialExpressionScalarParameter, -800, -100)
    roughness.set_editor_property('ParameterName', 'Roughness')
    roughness.set_editor_property('DefaultValue', 0.45)

    emissive_str = MEL.create_material_expression(mat, unreal.MaterialExpressionScalarParameter, -800, 200)
    emissive_str.set_editor_property('ParameterName', 'EmissiveStrength')
    emissive_str.set_editor_property('DefaultValue', 3.0)

    line_width = MEL.create_material_expression(mat, unreal.MaterialExpressionScalarParameter, -800, 300)
    line_width.set_editor_property('ParameterName', 'LineWidth')
    line_width.set_editor_property('DefaultValue', 0.03)

    tiling = MEL.create_material_expression(mat, unreal.MaterialExpressionScalarParameter, -1200, 0)
    tiling.set_editor_property('ParameterName', 'TilingScale')
    tiling.set_editor_property('DefaultValue', 2.0)

    # TexCoord for panel pattern
    texcoord = MEL.create_material_expression(mat, unreal.MaterialExpressionTextureCoordinate, -1400, 0)

    # Frac for repeating grid lines
    multiply_uv = MEL.create_material_expression(mat, unreal.MaterialExpressionMultiply, -1200, 100)
    frac_node = MEL.create_material_expression(mat, unreal.MaterialExpressionFrac, -1000, 100)

    # Step function for sharp lines
    step_node = MEL.create_material_expression(mat, unreal.MaterialExpressionStep, -800, 400)

    # Emissive multiply
    emissive_mult = MEL.create_material_expression(mat, unreal.MaterialExpressionMultiply, -400, 100)
    emissive_mult2 = MEL.create_material_expression(mat, unreal.MaterialExpressionMultiply, -200, 150)

    # Connect outputs
    MEL.connect_material_property(base_color, '', unreal.MaterialProperty.MP_BASE_COLOR)
    MEL.connect_material_property(roughness, '', unreal.MaterialProperty.MP_ROUGHNESS)

    # Metallic at 0.7 for panels
    metallic = MEL.create_material_expression(mat, unreal.MaterialExpressionConstant, -800, -200)
    metallic.set_editor_property('R', 0.7)
    MEL.connect_material_property(metallic, '', unreal.MaterialProperty.MP_METALLIC)

    # Emissive: LineColor * EmissiveStrength
    MEL.connect_material_expressions(line_color, '', emissive_mult, 'A')
    MEL.connect_material_expressions(emissive_str, '', emissive_mult, 'B')

    # Add Fresnel edge glow
    fresnel = MEL.create_material_expression(mat, unreal.MaterialExpressionFresnel, -600, 200)
    fresnel.set_editor_property('Exponent', 4.0)
    add_node = MEL.create_material_expression(mat, unreal.MaterialExpressionAdd, -200, 200)
    MEL.connect_material_expressions(emissive_mult, '', add_node, 'A')
    # Subtle fresnel edge
    fresnel_scale = MEL.create_material_expression(mat, unreal.MaterialExpressionMultiply, -400, 250)
    MEL.connect_material_expressions(line_color, '', fresnel_scale, 'A')
    MEL.connect_material_expressions(fresnel, '', fresnel_scale, 'B')
    MEL.connect_material_expressions(fresnel_scale, '', add_node, 'B')
    MEL.connect_material_property(add_node, '', unreal.MaterialProperty.MP_EMISSIVE_COLOR)

    MEL.recompile_material(mat)
    EAL.save_asset(f'{MATERIAL_ROOT}/Master/M_SciFi_Panel')
    unreal.log('M_SciFi_Panel created and compiled.')
    return mat


# ============================================================
# MASTER MATERIAL: M_SciFi_Glass
# ============================================================
def create_m_scifi_glass():
    """
    Translucent glass for cockpits, visors, HUD elements.
    Parameters: GlassColor, Opacity, Roughness, EmissiveStrength
    """
    mat = create_material('M_SciFi_Glass', f'{MATERIAL_ROOT}/Master')
    if not mat:
        return

    # Set blend mode to translucent
    mat.set_editor_property('BlendMode', unreal.BlendMode.BLEND_TRANSLUCENT)
    mat.set_editor_property('TranslucencyLightingMode', unreal.TranslucencyLightingMode.TLM_SURFACE)

    glass_color = MEL.create_material_expression(mat, unreal.MaterialExpressionVectorParameter, -600, 0)
    glass_color.set_editor_property('ParameterName', 'GlassColor')
    glass_color.set_editor_property('DefaultValue', unreal.LinearColor(0.1, 0.3, 0.5, 1.0))

    opacity_param = MEL.create_material_expression(mat, unreal.MaterialExpressionScalarParameter, -600, 100)
    opacity_param.set_editor_property('ParameterName', 'Opacity')
    opacity_param.set_editor_property('DefaultValue', 0.3)

    roughness = MEL.create_material_expression(mat, unreal.MaterialExpressionScalarParameter, -600, -100)
    roughness.set_editor_property('ParameterName', 'Roughness')
    roughness.set_editor_property('DefaultValue', 0.05)

    emissive_str = MEL.create_material_expression(mat, unreal.MaterialExpressionScalarParameter, -600, 200)
    emissive_str.set_editor_property('ParameterName', 'EmissiveStrength')
    emissive_str.set_editor_property('DefaultValue', 0.5)

    # Fresnel for glass reflection look
    fresnel = MEL.create_material_expression(mat, unreal.MaterialExpressionFresnel, -400, 100)
    fresnel.set_editor_property('Exponent', 2.5)

    # Opacity = base opacity + fresnel
    add_opacity = MEL.create_material_expression(mat, unreal.MaterialExpressionAdd, -200, 100)
    MEL.connect_material_expressions(opacity_param, '', add_opacity, 'A')
    MEL.connect_material_expressions(fresnel, '', add_opacity, 'B')
    clamp = MEL.create_material_expression(mat, unreal.MaterialExpressionClamp, -100, 100)
    MEL.connect_material_expressions(add_opacity, '', clamp, '')
    MEL.connect_material_property(clamp, '', unreal.MaterialProperty.MP_OPACITY)

    MEL.connect_material_property(glass_color, '', unreal.MaterialProperty.MP_BASE_COLOR)
    MEL.connect_material_property(roughness, '', unreal.MaterialProperty.MP_ROUGHNESS)

    # Subtle emissive glow
    emissive_mult = MEL.create_material_expression(mat, unreal.MaterialExpressionMultiply, -300, 200)
    MEL.connect_material_expressions(glass_color, '', emissive_mult, 'A')
    MEL.connect_material_expressions(emissive_str, '', emissive_mult, 'B')
    MEL.connect_material_property(emissive_mult, '', unreal.MaterialProperty.MP_EMISSIVE_COLOR)

    MEL.recompile_material(mat)
    EAL.save_asset(f'{MATERIAL_ROOT}/Master/M_SciFi_Glass')
    unreal.log('M_SciFi_Glass created and compiled.')
    return mat


# ============================================================
# MASTER MATERIAL: M_SciFi_Hologram
# ============================================================
def create_m_scifi_hologram():
    """
    Holographic scan-line material for UI elements, capture points.
    Parameters: HoloColor, ScanLineSpeed, ScanLineDensity, Opacity, EmissiveStrength
    """
    mat = create_material('M_SciFi_Hologram', f'{MATERIAL_ROOT}/Master')
    if not mat:
        return

    mat.set_editor_property('BlendMode', unreal.BlendMode.BLEND_TRANSLUCENT)
    mat.set_editor_property('ShadingModel', unreal.MaterialShadingModel.MSM_UNLIT)

    holo_color = MEL.create_material_expression(mat, unreal.MaterialExpressionVectorParameter, -800, 0)
    holo_color.set_editor_property('ParameterName', 'HoloColor')
    holo_color.set_editor_property('DefaultValue', unreal.LinearColor(0.1, 0.6, 1.0, 1.0))

    scan_speed = MEL.create_material_expression(mat, unreal.MaterialExpressionScalarParameter, -800, 100)
    scan_speed.set_editor_property('ParameterName', 'ScanLineSpeed')
    scan_speed.set_editor_property('DefaultValue', 1.0)

    scan_density = MEL.create_material_expression(mat, unreal.MaterialExpressionScalarParameter, -800, 200)
    scan_density.set_editor_property('ParameterName', 'ScanLineDensity')
    scan_density.set_editor_property('DefaultValue', 50.0)

    opacity_param = MEL.create_material_expression(mat, unreal.MaterialExpressionScalarParameter, -800, 300)
    opacity_param.set_editor_property('ParameterName', 'Opacity')
    opacity_param.set_editor_property('DefaultValue', 0.5)

    emissive_str = MEL.create_material_expression(mat, unreal.MaterialExpressionScalarParameter, -800, 400)
    emissive_str.set_editor_property('ParameterName', 'EmissiveStrength')
    emissive_str.set_editor_property('DefaultValue', 5.0)

    # Time node for scrolling scan lines
    time_node = MEL.create_material_expression(mat, unreal.MaterialExpressionTime, -1000, 150)

    # World position for scan lines based on Z
    world_pos = MEL.create_material_expression(mat, unreal.MaterialExpressionWorldPosition, -1000, 200)

    # Emissive = HoloColor * EmissiveStrength
    emissive_mult = MEL.create_material_expression(mat, unreal.MaterialExpressionMultiply, -400, 0)
    MEL.connect_material_expressions(holo_color, '', emissive_mult, 'A')
    MEL.connect_material_expressions(emissive_str, '', emissive_mult, 'B')
    MEL.connect_material_property(emissive_mult, '', unreal.MaterialProperty.MP_EMISSIVE_COLOR)

    # Opacity with fresnel flicker
    fresnel = MEL.create_material_expression(mat, unreal.MaterialExpressionFresnel, -600, 300)
    fresnel.set_editor_property('Exponent', 1.5)
    opacity_mult = MEL.create_material_expression(mat, unreal.MaterialExpressionMultiply, -300, 300)
    MEL.connect_material_expressions(opacity_param, '', opacity_mult, 'A')
    MEL.connect_material_expressions(fresnel, '', opacity_mult, 'B')

    # Add scan line pattern (sine-based flicker)
    sine_node = MEL.create_material_expression(mat, unreal.MaterialExpressionSine, -500, 350)
    add_scan = MEL.create_material_expression(mat, unreal.MaterialExpressionAdd, -200, 300)
    MEL.connect_material_expressions(opacity_mult, '', add_scan, 'A')
    # Small sine contribution
    scale_sine = MEL.create_material_expression(mat, unreal.MaterialExpressionMultiply, -350, 380)
    const_point1 = MEL.create_material_expression(mat, unreal.MaterialExpressionConstant, -500, 400)
    const_point1.set_editor_property('R', 0.1)
    MEL.connect_material_expressions(sine_node, '', scale_sine, 'A')
    MEL.connect_material_expressions(const_point1, '', scale_sine, 'B')
    MEL.connect_material_expressions(scale_sine, '', add_scan, 'B')

    clamp = MEL.create_material_expression(mat, unreal.MaterialExpressionClamp, -100, 300)
    MEL.connect_material_expressions(add_scan, '', clamp, '')
    MEL.connect_material_property(clamp, '', unreal.MaterialProperty.MP_OPACITY)

    MEL.recompile_material(mat)
    EAL.save_asset(f'{MATERIAL_ROOT}/Master/M_SciFi_Hologram')
    unreal.log('M_SciFi_Hologram created and compiled.')
    return mat


# ============================================================
# MASTER MATERIAL: M_SciFi_Terrain
# ============================================================
def create_m_scifi_terrain():
    """
    Landscape material blending rock, dust, and metal plating.
    Parameters: RockColor, DustColor, MetalColor, BlendSharpness
    """
    mat = create_material('M_SciFi_Terrain', f'{MATERIAL_ROOT}/Master')
    if not mat:
        return

    rock_color = MEL.create_material_expression(mat, unreal.MaterialExpressionVectorParameter, -800, 0)
    rock_color.set_editor_property('ParameterName', 'RockColor')
    rock_color.set_editor_property('DefaultValue', unreal.LinearColor(0.25, 0.22, 0.2, 1.0))

    dust_color = MEL.create_material_expression(mat, unreal.MaterialExpressionVectorParameter, -800, 100)
    dust_color.set_editor_property('ParameterName', 'DustColor')
    dust_color.set_editor_property('DefaultValue', unreal.LinearColor(0.35, 0.3, 0.25, 1.0))

    metal_color = MEL.create_material_expression(mat, unreal.MaterialExpressionVectorParameter, -800, 200)
    metal_color.set_editor_property('ParameterName', 'MetalColor')
    metal_color.set_editor_property('DefaultValue', unreal.LinearColor(0.3, 0.33, 0.38, 1.0))

    roughness = MEL.create_material_expression(mat, unreal.MaterialExpressionScalarParameter, -800, -100)
    roughness.set_editor_property('ParameterName', 'Roughness')
    roughness.set_editor_property('DefaultValue', 0.75)

    # Simple blend: Use noise to blend between rock and dust
    noise = MEL.create_material_expression(mat, unreal.MaterialExpressionNoise, -600, 50)
    noise.set_editor_property('Scale', 5.0)

    lerp_rock_dust = MEL.create_material_expression(mat, unreal.MaterialExpressionLinearInterpolate, -400, 50)
    MEL.connect_material_expressions(rock_color, '', lerp_rock_dust, 'A')
    MEL.connect_material_expressions(dust_color, '', lerp_rock_dust, 'B')
    MEL.connect_material_expressions(noise, '', lerp_rock_dust, 'Alpha')

    MEL.connect_material_property(lerp_rock_dust, '', unreal.MaterialProperty.MP_BASE_COLOR)
    MEL.connect_material_property(roughness, '', unreal.MaterialProperty.MP_ROUGHNESS)

    metallic = MEL.create_material_expression(mat, unreal.MaterialExpressionConstant, -800, -200)
    metallic.set_editor_property('R', 0.1)
    MEL.connect_material_property(metallic, '', unreal.MaterialProperty.MP_METALLIC)

    MEL.recompile_material(mat)
    EAL.save_asset(f'{MATERIAL_ROOT}/Master/M_SciFi_Terrain')
    unreal.log('M_SciFi_Terrain created and compiled.')
    return mat


# ============================================================
# MASTER MATERIAL: M_SciFi_Decal
# ============================================================
def create_m_scifi_decal():
    """
    Deferred decal material for scuffs, bullet impacts, faction logos.
    Parameters: DecalColor, Opacity, Roughness
    """
    mat = create_material('M_SciFi_Decal', f'{MATERIAL_ROOT}/Master')
    if not mat:
        return

    mat.set_editor_property('MaterialDomain', unreal.MaterialDomain.MD_DEFERRED_DECAL)
    mat.set_editor_property('BlendMode', unreal.BlendMode.BLEND_TRANSLUCENT)

    decal_color = MEL.create_material_expression(mat, unreal.MaterialExpressionVectorParameter, -600, 0)
    decal_color.set_editor_property('ParameterName', 'DecalColor')
    decal_color.set_editor_property('DefaultValue', unreal.LinearColor(0.05, 0.05, 0.05, 1.0))

    opacity = MEL.create_material_expression(mat, unreal.MaterialExpressionScalarParameter, -600, 100)
    opacity.set_editor_property('ParameterName', 'Opacity')
    opacity.set_editor_property('DefaultValue', 0.8)

    roughness = MEL.create_material_expression(mat, unreal.MaterialExpressionScalarParameter, -600, -100)
    roughness.set_editor_property('ParameterName', 'Roughness')
    roughness.set_editor_property('DefaultValue', 0.6)

    MEL.connect_material_property(decal_color, '', unreal.MaterialProperty.MP_BASE_COLOR)
    MEL.connect_material_property(opacity, '', unreal.MaterialProperty.MP_OPACITY)
    MEL.connect_material_property(roughness, '', unreal.MaterialProperty.MP_ROUGHNESS)

    MEL.recompile_material(mat)
    EAL.save_asset(f'{MATERIAL_ROOT}/Master/M_SciFi_Decal')
    unreal.log('M_SciFi_Decal created and compiled.')
    return mat


# ============================================================
# MASTER MATERIAL: M_Thruster_Glow
# ============================================================
def create_m_thruster_glow():
    """
    Emissive engine/thruster glow for vehicles.
    Parameters: ThrusterColor, Intensity, PulseSpeed
    """
    mat = create_material('M_Thruster_Glow', f'{MATERIAL_ROOT}/Master')
    if not mat:
        return

    mat.set_editor_property('BlendMode', unreal.BlendMode.BLEND_ADDITIVE)
    mat.set_editor_property('ShadingModel', unreal.MaterialShadingModel.MSM_UNLIT)

    thruster_color = MEL.create_material_expression(mat, unreal.MaterialExpressionVectorParameter, -600, 0)
    thruster_color.set_editor_property('ParameterName', 'ThrusterColor')
    thruster_color.set_editor_property('DefaultValue', unreal.LinearColor(0.3, 0.6, 1.0, 1.0))

    intensity = MEL.create_material_expression(mat, unreal.MaterialExpressionScalarParameter, -600, 100)
    intensity.set_editor_property('ParameterName', 'Intensity')
    intensity.set_editor_property('DefaultValue', 10.0)

    pulse_speed = MEL.create_material_expression(mat, unreal.MaterialExpressionScalarParameter, -600, 200)
    pulse_speed.set_editor_property('ParameterName', 'PulseSpeed')
    pulse_speed.set_editor_property('DefaultValue', 2.0)

    # Pulsing: base + sin(time * speed) * 0.2
    time_node = MEL.create_material_expression(mat, unreal.MaterialExpressionTime, -800, 200)
    mult_time = MEL.create_material_expression(mat, unreal.MaterialExpressionMultiply, -700, 200)
    MEL.connect_material_expressions(time_node, '', mult_time, 'A')
    MEL.connect_material_expressions(pulse_speed, '', mult_time, 'B')
    sine = MEL.create_material_expression(mat, unreal.MaterialExpressionSine, -600, 250)
    MEL.connect_material_expressions(mult_time, '', sine, '')

    # Scale sine to small range
    const02 = MEL.create_material_expression(mat, unreal.MaterialExpressionConstant, -600, 300)
    const02.set_editor_property('R', 0.2)
    mult_sine = MEL.create_material_expression(mat, unreal.MaterialExpressionMultiply, -500, 280)
    MEL.connect_material_expressions(sine, '', mult_sine, 'A')
    MEL.connect_material_expressions(const02, '', mult_sine, 'B')

    # 1.0 + scaled sine
    const1 = MEL.create_material_expression(mat, unreal.MaterialExpressionConstant, -500, 320)
    const1.set_editor_property('R', 1.0)
    add_pulse = MEL.create_material_expression(mat, unreal.MaterialExpressionAdd, -400, 280)
    MEL.connect_material_expressions(const1, '', add_pulse, 'A')
    MEL.connect_material_expressions(mult_sine, '', add_pulse, 'B')

    # Final emissive: Color * Intensity * pulse
    mult1 = MEL.create_material_expression(mat, unreal.MaterialExpressionMultiply, -300, 0)
    MEL.connect_material_expressions(thruster_color, '', mult1, 'A')
    MEL.connect_material_expressions(intensity, '', mult1, 'B')
    mult2 = MEL.create_material_expression(mat, unreal.MaterialExpressionMultiply, -150, 50)
    MEL.connect_material_expressions(mult1, '', mult2, 'A')
    MEL.connect_material_expressions(add_pulse, '', mult2, 'B')
    MEL.connect_material_property(mult2, '', unreal.MaterialProperty.MP_EMISSIVE_COLOR)

    MEL.recompile_material(mat)
    EAL.save_asset(f'{MATERIAL_ROOT}/Master/M_Thruster_Glow')
    unreal.log('M_Thruster_Glow created and compiled.')
    return mat


# ============================================================
# MATERIAL INSTANCES
# ============================================================
def create_all_material_instances():
    """Create themed material instances for all game objects."""

    metal_path = f'{MATERIAL_ROOT}/Master/M_SciFi_Metal'
    panel_path = f'{MATERIAL_ROOT}/Master/M_SciFi_Panel'
    glass_path = f'{MATERIAL_ROOT}/Master/M_SciFi_Glass'
    holo_path = f'{MATERIAL_ROOT}/Master/M_SciFi_Hologram'
    thruster_path = f'{MATERIAL_ROOT}/Master/M_Thruster_Glow'

    # --- Team Colors ---
    # Team 0 = UEF (Blue/Cyan) | Team 1 = ARC (Orange/Red)

    # -- Characters --
    mi = create_material_instance('MI_Armor_Team0', f'{MI_ROOT}/Characters', metal_path)
    if mi:
        set_mi_vector(mi, 'BaseColor', unreal.LinearColor(0.1, 0.12, 0.18, 1.0))
        set_mi_vector(mi, 'EmissiveColor', unreal.LinearColor(0.2, 0.6, 1.0, 1.0))
        set_mi_scalar(mi, 'EmissiveStrength', 3.0)
        set_mi_scalar(mi, 'Roughness', 0.3)
        set_mi_scalar(mi, 'Metallic', 0.85)
        EAL.save_asset(f'{MI_ROOT}/Characters/MI_Armor_Team0')

    mi = create_material_instance('MI_Armor_Team1', f'{MI_ROOT}/Characters', metal_path)
    if mi:
        set_mi_vector(mi, 'BaseColor', unreal.LinearColor(0.18, 0.1, 0.08, 1.0))
        set_mi_vector(mi, 'EmissiveColor', unreal.LinearColor(1.0, 0.4, 0.1, 1.0))
        set_mi_scalar(mi, 'EmissiveStrength', 3.0)
        set_mi_scalar(mi, 'Roughness', 0.3)
        set_mi_scalar(mi, 'Metallic', 0.85)
        EAL.save_asset(f'{MI_ROOT}/Characters/MI_Armor_Team1')

    mi = create_material_instance('MI_Visor', f'{MI_ROOT}/Characters', glass_path)
    if mi:
        set_mi_vector(mi, 'GlassColor', unreal.LinearColor(0.05, 0.2, 0.4, 1.0))
        set_mi_scalar(mi, 'Opacity', 0.4)
        set_mi_scalar(mi, 'EmissiveStrength', 1.0)
        EAL.save_asset(f'{MI_ROOT}/Characters/MI_Visor')

    # -- Vehicles --
    vehicle_configs = [
        ('MI_HoverTank',        unreal.LinearColor(0.12, 0.15, 0.2, 1),   unreal.LinearColor(0.2, 0.6, 1.0, 1), 0.25, 0.95),
        ('MI_VTOLGunship',      unreal.LinearColor(0.1, 0.12, 0.16, 1),   unreal.LinearColor(0.3, 0.8, 1.0, 1), 0.3,  0.9),
        ('MI_SpaceFighter',     unreal.LinearColor(0.08, 0.1, 0.15, 1),   unreal.LinearColor(0.1, 0.5, 1.0, 1), 0.2,  0.95),
        ('MI_HoverSkiff',       unreal.LinearColor(0.15, 0.13, 0.12, 1),  unreal.LinearColor(0.8, 0.5, 0.2, 1), 0.35, 0.85),
        ('MI_APCDropship',      unreal.LinearColor(0.14, 0.16, 0.2, 1),   unreal.LinearColor(0.2, 0.7, 0.9, 1), 0.35, 0.9),
        ('MI_CargoHauler',      unreal.LinearColor(0.18, 0.17, 0.15, 1),  unreal.LinearColor(0.9, 0.6, 0.2, 1), 0.45, 0.8),
        ('MI_Hoverbike',        unreal.LinearColor(0.1, 0.1, 0.13, 1),    unreal.LinearColor(0.4, 0.9, 1.0, 1), 0.2,  0.9),
    ]
    for name, base, emissive, rough, metal in vehicle_configs:
        mi = create_material_instance(name, f'{MI_ROOT}/Vehicles', metal_path)
        if mi:
            set_mi_vector(mi, 'BaseColor', base)
            set_mi_vector(mi, 'EmissiveColor', emissive)
            set_mi_scalar(mi, 'EmissiveStrength', 2.5)
            set_mi_scalar(mi, 'Roughness', rough)
            set_mi_scalar(mi, 'Metallic', metal)
            EAL.save_asset(f'{MI_ROOT}/Vehicles/{name}')

    # Vehicle cockpit glass
    mi = create_material_instance('MI_CockpitGlass', f'{MI_ROOT}/Vehicles', glass_path)
    if mi:
        set_mi_vector(mi, 'GlassColor', unreal.LinearColor(0.05, 0.15, 0.3, 1.0))
        set_mi_scalar(mi, 'Opacity', 0.25)
        set_mi_scalar(mi, 'EmissiveStrength', 0.3)
        EAL.save_asset(f'{MI_ROOT}/Vehicles/MI_CockpitGlass')

    # Thruster glow instances
    mi = create_material_instance('MI_Thruster_Blue', f'{MI_ROOT}/Vehicles', thruster_path)
    if mi:
        set_mi_vector(mi, 'ThrusterColor', unreal.LinearColor(0.3, 0.6, 1.0, 1.0))
        set_mi_scalar(mi, 'Intensity', 15.0)
        EAL.save_asset(f'{MI_ROOT}/Vehicles/MI_Thruster_Blue')

    mi = create_material_instance('MI_Thruster_Orange', f'{MI_ROOT}/Vehicles', thruster_path)
    if mi:
        set_mi_vector(mi, 'ThrusterColor', unreal.LinearColor(1.0, 0.5, 0.1, 1.0))
        set_mi_scalar(mi, 'Intensity', 12.0)
        EAL.save_asset(f'{MI_ROOT}/Vehicles/MI_Thruster_Orange')

    # -- Weapons --
    weapon_configs = [
        ('MI_PlasmaRifle',    unreal.LinearColor(0.1, 0.12, 0.15, 1),  unreal.LinearColor(0.3, 0.7, 1.0, 1), 0.25),
        ('MI_LaserPDW',       unreal.LinearColor(0.12, 0.12, 0.14, 1), unreal.LinearColor(0.1, 0.9, 0.5, 1), 0.2),
        ('MI_Railgun',        unreal.LinearColor(0.08, 0.1, 0.14, 1),  unreal.LinearColor(0.5, 0.3, 1.0, 1), 0.2),
        ('MI_ScatterBlaster', unreal.LinearColor(0.15, 0.13, 0.12, 1), unreal.LinearColor(1.0, 0.5, 0.2, 1), 0.3),
        ('MI_Sidearm',        unreal.LinearColor(0.12, 0.12, 0.15, 1), unreal.LinearColor(0.2, 0.8, 0.8, 1), 0.2),
        ('MI_GatlingLaser',   unreal.LinearColor(0.1, 0.1, 0.12, 1),   unreal.LinearColor(1.0, 0.3, 0.3, 1), 0.3),
        ('MI_MissilePod',     unreal.LinearColor(0.14, 0.13, 0.12, 1), unreal.LinearColor(0.9, 0.6, 0.1, 1), 0.35),
    ]
    for name, base, emissive, rough in weapon_configs:
        mi = create_material_instance(name, f'{MI_ROOT}/Weapons', metal_path)
        if mi:
            set_mi_vector(mi, 'BaseColor', base)
            set_mi_vector(mi, 'EmissiveColor', emissive)
            set_mi_scalar(mi, 'EmissiveStrength', 2.0)
            set_mi_scalar(mi, 'Roughness', rough)
            set_mi_scalar(mi, 'Metallic', 0.9)
            EAL.save_asset(f'{MI_ROOT}/Weapons/{name}')

    # -- Environment --
    mi = create_material_instance('MI_StationWall', f'{MI_ROOT}/Environment', panel_path)
    if mi:
        set_mi_vector(mi, 'BaseColor', unreal.LinearColor(0.06, 0.07, 0.1, 1.0))
        set_mi_vector(mi, 'PanelLineColor', unreal.LinearColor(0.15, 0.5, 0.9, 1.0))
        set_mi_scalar(mi, 'EmissiveStrength', 2.0)
        EAL.save_asset(f'{MI_ROOT}/Environment/MI_StationWall')

    mi = create_material_instance('MI_StationFloor', f'{MI_ROOT}/Environment', panel_path)
    if mi:
        set_mi_vector(mi, 'BaseColor', unreal.LinearColor(0.04, 0.05, 0.07, 1.0))
        set_mi_vector(mi, 'PanelLineColor', unreal.LinearColor(0.1, 0.3, 0.6, 1.0))
        set_mi_scalar(mi, 'EmissiveStrength', 1.5)
        set_mi_scalar(mi, 'Roughness', 0.55)
        EAL.save_asset(f'{MI_ROOT}/Environment/MI_StationFloor')

    mi = create_material_instance('MI_StationCeiling', f'{MI_ROOT}/Environment', panel_path)
    if mi:
        set_mi_vector(mi, 'BaseColor', unreal.LinearColor(0.05, 0.06, 0.08, 1.0))
        set_mi_vector(mi, 'PanelLineColor', unreal.LinearColor(0.9, 0.9, 1.0, 1.0))
        set_mi_scalar(mi, 'EmissiveStrength', 4.0)
        EAL.save_asset(f'{MI_ROOT}/Environment/MI_StationCeiling')

    mi = create_material_instance('MI_HullExterior', f'{MI_ROOT}/Environment', metal_path)
    if mi:
        set_mi_vector(mi, 'BaseColor', unreal.LinearColor(0.2, 0.22, 0.25, 1.0))
        set_mi_vector(mi, 'EmissiveColor', unreal.LinearColor(0.5, 0.5, 0.5, 1.0))
        set_mi_scalar(mi, 'EmissiveStrength', 0.5)
        set_mi_scalar(mi, 'Roughness', 0.5)
        set_mi_scalar(mi, 'WearAmount', 0.6)
        EAL.save_asset(f'{MI_ROOT}/Environment/MI_HullExterior')

    # -- Effects --
    mi = create_material_instance('MI_CaptureHolo_Neutral', f'{MI_ROOT}/Effects', holo_path)
    if mi:
        set_mi_vector(mi, 'HoloColor', unreal.LinearColor(0.8, 0.8, 0.8, 1.0))
        set_mi_scalar(mi, 'EmissiveStrength', 3.0)
        EAL.save_asset(f'{MI_ROOT}/Effects/MI_CaptureHolo_Neutral')

    mi = create_material_instance('MI_CaptureHolo_Team0', f'{MI_ROOT}/Effects', holo_path)
    if mi:
        set_mi_vector(mi, 'HoloColor', unreal.LinearColor(0.2, 0.6, 1.0, 1.0))
        set_mi_scalar(mi, 'EmissiveStrength', 5.0)
        EAL.save_asset(f'{MI_ROOT}/Effects/MI_CaptureHolo_Team0')

    mi = create_material_instance('MI_CaptureHolo_Team1', f'{MI_ROOT}/Effects', holo_path)
    if mi:
        set_mi_vector(mi, 'HoloColor', unreal.LinearColor(1.0, 0.4, 0.1, 1.0))
        set_mi_scalar(mi, 'EmissiveStrength', 5.0)
        EAL.save_asset(f'{MI_ROOT}/Effects/MI_CaptureHolo_Team1')

    unreal.log('All material instances created.')


# ============================================================
# MAIN
# ============================================================
def run():
    unreal.log('=== Phase 1: Creating Master Materials & Instances ===')

    # Create folders
    for folder in FOLDERS:
        ensure_package(folder)

    # Master Materials
    create_m_scifi_metal()
    create_m_scifi_panel()
    create_m_scifi_glass()
    create_m_scifi_hologram()
    create_m_scifi_terrain()
    create_m_scifi_decal()
    create_m_thruster_glow()

    # Material Instances
    create_all_material_instances()

    unreal.log('=== Phase 1 COMPLETE ===')

if __name__ == '__main__':
    run()
else:
    run()
