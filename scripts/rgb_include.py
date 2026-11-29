# Build hooks for the CrowPanel firmware.
# Adds the ESP32-S3 RGB LCD include paths, and keeps LVGL's ARM Helium
# assembly out of this Xtensa build.

Import("env")

from os.path import join

package_dir = env.PioPlatform().get_package_dir("framework-arduinoespressif32-esp32s3-libs")
if not package_dir:
    raise SystemExit("framework-arduinoespressif32-esp32s3-libs is not installed")

env.Append(CPPPATH=[
    join(package_dir, "include", "esp_lcd", "include"),
    join(package_dir, "include", "esp_lcd", "rgb", "include"),
])


def skip_lvgl_helium(env, node):
    # ARM Helium assembly. The ESP32-S3 assembler cannot preprocess it.
    return None


env.AddBuildMiddleware(skip_lvgl_helium, "*lv_blend_helium.S")
