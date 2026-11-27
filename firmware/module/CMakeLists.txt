# Keygen's ZMK module: the per-key lighting (src/fx, src/light.c), the link from the left half to
# the right (src/link.c), and the OLED screens (src/ui, drawn by src/display.c).
zephyr_include_directories(include)

if(CONFIG_SHIELD_KEYGEN_LEFT OR CONFIG_SHIELD_KEYGEN_RIGHT)
  target_include_directories(app PRIVATE src src/fx)
  target_sources(app PRIVATE src/link.c src/fx/kg_fx.c src/fx/kg_fx_leds.c)
  target_sources_ifdef(CONFIG_KEYGEN_LIGHTING app PRIVATE src/light.c)

  if(CONFIG_KEYGEN_OLED_SCREENS)
    target_include_directories(app PRIVATE src/ui)
    target_sources(app PRIVATE src/display.c src/ui/kg_ui.c src/ui/kg_boot.c src/ui/kg_gfx.c
                               src/ui/kg_assets.c)
  endif()
endif()
