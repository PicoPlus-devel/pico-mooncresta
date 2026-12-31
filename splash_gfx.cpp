// The splash screen of the graphical menu
#include "menu_gfx.h"
#if FRENS_GFX_MENU
#include "splash_picture.h"
#include "repo_code.h"

void splashPage(MenuGfx::Splash &page)
{
    static const MenuGfx::Credit credits[] = {
        {"Based on", "MAME, A. Giles"},
        {nullptr, "Couriersud, S. Humbert"},
        {nullptr, "Robbbert"},
        {"Z80", "J. Buchmueller, A. Holub"},
        {"Discrete sound", "K. Wilkins, D. Renaud"},
        {"Pico port", "@frenskefrens"},
#if HSTX
        {"HDMI driver", "fliperama86"},
#else
        {"DVI driver", "@shuichi_takano"},
#endif
        {"NES/WII controllers", "@PaintYourDragon"},
        {nullptr, "@adafruit"},
    };
    page.picture = &splashPicture;
    page.clip = &splashPictureClip;
    page.title = "Moon Cresta";
    page.subtitle = "Arcade game emulator";
    page.credits = credits;
    page.creditCount = sizeof(credits) / sizeof(credits[0]);
    page.link = "github.com/PicoPlus-devel/pico-mooncresta";
    page.repo = &repoCode;
}
#endif
