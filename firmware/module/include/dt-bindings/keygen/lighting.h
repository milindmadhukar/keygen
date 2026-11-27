/*
 * Keygen's per-key lighting: the commands of &light (src/light.c).
 */
#pragma once

#define LT_TOG 0   /* lights on or off */
#define LT_ON 1
#define LT_OFF 2
#define LT_EFF 3   /* next effect */
#define LT_EFR 4   /* previous effect */
#define LT_COL 5   /* next colour */
#define LT_COR 6   /* previous colour */
#define LT_BRI 7   /* brighter */
#define LT_BRD 8   /* dimmer */
#define LT_SPI 9   /* faster */
#define LT_SPD 10  /* slower */
#define LT_DIR 11  /* the effect the other way */
#define LT_BAT 12  /* lighting on battery: allowed or not */
#define LT_MENU 13 /* the lighting menu on the right OLED, open or closed */
#define LT_NEXT 14 /* the menu's next field */
#define LT_PREV 15 /* its previous field */
#define LT_UP 16   /* the field one step up */
#define LT_DOWN 17 /* one step down */
#define LT_CLOSE 18 /* close the menu */
