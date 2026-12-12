# Keygen's ZMK module: the per-key lighting (src/fx, src/light.c), the link from the left half to
# the right (src/link.c), the OLED screens (src/ui, drawn by src/display.c), and one Bluetooth host
# at a time (src/profiles.c).
zephyr_include_directories(include)

if(CONFIG_SHIELD_KEYGEN_LEFT OR CONFIG_SHIELD_KEYGEN_RIGHT)
  target_include_directories(app PRIVATE src src/fx)
  target_sources(app PRIVATE src/link.c src/fx/kg_fx.c src/fx/kg_fx_leds.c)
  target_sources_ifdef(CONFIG_KEYGEN_LIGHTING app PRIVATE src/light.c)
  if(CONFIG_KEYGEN_ONE_HOST AND CONFIG_ZMK_SPLIT_ROLE_CENTRAL)
    target_sources(app PRIVATE src/profiles.c)
  endif()

  if(CONFIG_KEYGEN_OLED_SCREENS)
    target_include_directories(app PRIVATE src/ui)
    target_sources(app PRIVATE src/display.c src/ui/kg_ui.c src/ui/kg_boot.c src/ui/kg_gfx.c
                               src/ui/kg_assets.c)
  endif()
endif()
