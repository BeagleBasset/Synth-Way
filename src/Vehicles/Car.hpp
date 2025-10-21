/**
 * JMJ
 *
 * Car.hpp
 * --------
 *
 * Represents the player's controllable car in the racing game.
 * The Car class handles movement, drawing, engine sounds, and collision behavior.
 *
 * Responsibilities:
 * - Manage car physics such as acceleration, braking, and turning.
 * - Update engine sound pitch and volume based on speed.
 * - Render the car sprite in its current state and orientation.
 * - Detect and handle crashes.
 *
 * Dependencies:
 * - raylib for rendering and sound management
 * - Globals.hpp for game constants
 * - SpriteSheetManager.hpp for sprite handling
 * - CarSpriteEnum.hpp for car animation states
 */

#pragma once
#include <raylib.h>
#include "Globals.hpp"
#include "Managers/SpriteSheetManager.hpp"
#include "CarSpriteEnum.hpp"

class Car
{
public:
    Car();
    ~Car();

    // --Core Game Loop Methods--
    void    Draw();
    float   Update(float curvature);
    void    OnCrash();
    bool    IsCrash();

    // --Getters--
    int         GetSpeed();
    Vector2     GetPosition();
    Rectangle   GetRectangle();

protected:
    // --Virtual Update Helpers (for subclasses)--
    virtual void UpdateCarState(float curvature);
    virtual void UpdateCarRectangle();

protected:
    // --State Variables--
    float       Speed{ 0.0f };
    Vector2     Position;
    Rectangle   CarRectangle;
    bool        Mirror{ false };

private:
    // --Internal Logic--
    void UpdateEngineSound();
    void KeyboardHandler(float curvature);

private:
    // --Status Flags--
    bool IsCrashed{ false };

    // --Car Constants--
    static constexpr float SCALEFACTOR{ 1.0f };
    static constexpr int   TOPSPEED{ 25 };
    static constexpr float CAROFFSETY{ 64.0f };
    static constexpr float CAROFFSETX{ 64.0f };
    static constexpr float ACCELERATION{ 1.5f };
    static constexpr float DECELERATION{ 0.5f };
    static constexpr float CURVATUREEFFECT{ 0.50f };
    static constexpr float TURNINGSPEED{ 0.3f };
    static constexpr float MINSPEED{ 0.0f };

    // --Components--
    CarSateEnum carState;
    SpriteSheetManager carSprite;

    // --Sounds--
    Sound EngineSound;
    Sound BreakSound;
    Sound CrashSound;
};