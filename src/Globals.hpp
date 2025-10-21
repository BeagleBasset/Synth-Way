/*
* JMJ
* 
* Globals.hpp
* ------------
* 
* Contains global constants and resource paths used throughout the game.
* 
* This header defines screen dimensions, texture paths, sound paths, and 
* various gameplay-related constants that remain constant during runtime.
* 
* The `Globals` namespace helps prevent naming collisions and allows easy
* centralized management of configuration values.
*/

#pragma once
#include<cstring>

#ifdef _WIN32
#define COPY_STR(dest, src, size) strncpy_s(dest, src, size)
#else
#define COPY_STR(dest, src, size) do { \
        strncpy(dest, src, size - 1);       \
        dest[size - 1] = '\0';              \
    } while(0)
#endif

namespace Globals {
	// --Screen--
	inline constexpr  int		SCREENWIDTH{ 1024 };
	inline constexpr  int		SCREENHEIGHT{ 768 };
	inline constexpr  int		HORIZON{ (Globals::SCREENHEIGHT / 2) - 20 };

	// --Texts--
	inline constexpr const char* TITLE{ "Synth - Way" };
	
	// --Paths--
	// --Texture Paths--
	inline constexpr const char* ICONPATH{ "res/Graphics/car.png" };
	inline constexpr const char* PLAYSTATEBACKGROUNDPATH{ "res/Graphics/background.png" };
	inline constexpr const char* MENUSTATEBACKGROUNDPATH{ "res/Graphics/menubg.png" };
	inline constexpr const char* HIGHSCORESTATEBACKGROUNDPATH{ "res/Graphics/highscorebg.png" };
	inline constexpr const char* TEXTURENUMBERSPATH{ "res/Graphics/numbers-Sheet.png" };
	inline constexpr const char* TEXTUREBUTTONSPATH{ "res/Graphics/buttons-Sheet.png" };
	inline constexpr const char* TEXTURECARPATH{ "res/Graphics/car-Sheet.png" };
	inline constexpr const char* TEXTURETRAFFICCARREDPATH{ "res/Graphics/civilcar-Sheet.png" };
	inline constexpr const char* TEXTURETRAFFICCARGREENPATH{ "res/Graphics/civilcar-Sheet-green.png" };
	inline constexpr const char* TEXTURETRAFFICCARYELLOWPATH{ "res/Graphics/civilcar-Sheet-yellow.png" };
	inline constexpr const char* TEXTURETRAFFICCARWHITEPATH{ "res/Graphics/civilcar-Sheet-white.png" };
	inline constexpr const char* TEXTURELAMPPATH{ "res/Graphics/Lamp-Sheet.png" };
	inline constexpr const char* TEXTUREBILLBOARDPATH{ "res/Graphics/billboard.png" };

	// --Sound Paths--
	inline constexpr const char* SOUNDENGINEPATH{ "res/Audio/motor.ogg" };
	inline constexpr const char* SOUNDBREAKPATH{ "res/Audio/break.ogg" };
	inline constexpr const char* SOUNDCRASHPATH{ "res/Audio/crash.ogg" };
	inline constexpr const char* SOUNDPLAYSTATEBACKGROUNDMUSICPATH{ "res/Audio/lvl49.ogg" };
	inline constexpr const char* SOUNDHIGHSCORESTATEBACKGROUNDMUSICPATH{ "res/Audio/lvl48.ogg" };
	inline constexpr const char* SOUNDMENUSTATEBACKGROUNDMUSICPATH{ "res/Audio/menu.ogg" };

	// --HighScore Path--
	inline constexpr const char* HIGHSCOREFILEPATH{ "res/Score/HighScore.bin" };

	// --Car Geometry Constants
	inline constexpr float CARWIDTH{ 128 };
	inline constexpr float CARHEIGHT{ 64 };

	// --Car Texture Curvature Limits--
	inline constexpr float LIGHTTURNRIGHT{ 0.15f };
	inline constexpr float TURNRIGHT{ 0.22f };
	inline constexpr float LIGHTTURNLEFT{ -0.15f };
	inline constexpr float TURNLEFT{ -0.22f };
}


