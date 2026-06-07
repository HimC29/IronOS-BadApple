#include "OperatingModes.h"
#include "Buttons.hpp"
#include "OLED.hpp"
#include "BadAppleFrames.hpp"
#include "cmsis_os.h"

OperatingMode gui_BadApple(const ButtonState buttons, guiContext *cxt)
{
    static uint32_t startTime = 0;
    static uint32_t pausedAt = 0;
    static bool initialized = true;
    static bool paused = false;
    
    if (initialized)
    {
        startTime = xTaskGetTickCount();
        initialized = false;
        paused = false;
    }

    // exit
    if (buttons == BUTTON_B_SHORT || buttons == BUTTON_B_LONG)
    {
        initialized = true;
        return OperatingMode::SettingsMenu;
    }

    // pause / resume with + button
    if (buttons == BUTTON_F_SHORT || buttons == BUTTON_F_LONG)
    {
        if (!paused)
        {
            // go into pause
            pausedAt = xTaskGetTickCount();
            paused = true;
        }
        else
        {
            // resume 
            uint32_t now = xTaskGetTickCount();
            startTime += (now - pausedAt);
            paused = false;
        }
    }

    const uint32_t FPS = 15;
    const uint32_t FRAME_TIME = 1000 / FPS;

    uint32_t now = xTaskGetTickCount();

    // pause
    uint32_t effectiveTime;

    if (paused)
    {
        effectiveTime = pausedAt - startTime;
    }
    else
    {
        effectiveTime = now - startTime;
    }

    uint32_t frame = (effectiveTime / FRAME_TIME) % BADAPPLE_FRAME_COUNT;

    OLED::drawImage(badAppleFrames[frame], 0, 96);

    return OperatingMode::BadApple;
}