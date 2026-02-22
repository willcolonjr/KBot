"""
KBot Space Theme — Master Runner
=================================
Run this script inside the Unreal Editor via:
  Tools > Execute Python Script > Content/Python/run_all_phases.py

It sequentially executes every phase script to generate all
procedural materials, environment layouts, vehicle/weapon/character
configs, and particle effect placeholders.

NOTE: The C++ UI theming (Phase 7) and CapturePoint holographic marker
are compiled into the engine — no script needed for those.
"""

import importlib
import sys
import os

# Ensure Content/Python is on the path
_script_dir = os.path.dirname(os.path.abspath(__file__))
if _script_dir not in sys.path:
    sys.path.insert(0, _script_dir)

phases = [
    ("phase1_materials",  "Phase 1 — Master Materials & Instances"),
    ("phase2_environment","Phase 2 — Space Station Environment"),
    ("phase3_characters", "Phase 3 — Character Armor Variants"),
    ("phase4_vehicles",   "Phase 4 — Sci-Fi Vehicle Blueprints"),
    ("phase5_weapons",    "Phase 5 — Sci-Fi Weapon Blueprints"),
    ("phase6_effects",    "Phase 6 — Niagara Particle Effects"),
]

print("=" * 60)
print("  KBot Space Theme — Running All Phases")
print("=" * 60)

for module_name, label in phases:
    print(f"\n{'─' * 60}")
    print(f"  ▶  {label}")
    print(f"{'─' * 60}")
    try:
        mod = importlib.import_module(module_name)
        # Re-run if already imported (e.g. iterating)
        importlib.reload(mod)
        print(f"  ✓  {label} — Complete")
    except Exception as e:
        print(f"  ✗  {label} — FAILED: {e}")

print(f"\n{'=' * 60}")
print("  All phases finished.  Rebuild C++ for UI / CapturePoint changes.")
print("=" * 60)
