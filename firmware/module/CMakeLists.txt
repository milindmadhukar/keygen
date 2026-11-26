# Keygen's ZMK module: lighting on battery, and the OLED screens (src/ui, drawn by src/display.c).
target_sources_ifdef(CONFIG_KEYGEN_BATTERY_LIGHTING app PRIVATE src/power/battery_lighting.c)

if(CONFIG_KEYGEN_OLED_SCREENS)
  target_include_directories(app PRIVATE src/ui)
  target_sources(app PRIVATE src/display.c src/ui/kg_ui.c src/ui/kg_boot.c src/ui/kg_gfx.c
                             src/ui/kg_assets.c)
endif()
