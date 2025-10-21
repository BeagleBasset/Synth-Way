/**
 * JMJ
 *
 * FadeManager.hpp
 * ----------------
 *
 * Handles fade-in and fade-out transitions for screen effects and music.
 *
 * The FadeManager controls a smooth transition effect (typically a black overlay)
 * between game states. It can also synchronize audio fade-in/fade-out effects
 * by adjusting the music volume over time.
 *
 * Responsibilities:
 * - Update() gradually modifies the alpha value for fade transitions.
 * - Draw() renders the fade overlay.
 * - StartFadeIn() initiates a fade-in effect (optionally with music).
 * - StartFadeOut() initiates a fade-out effect.
 * - IsFading() checks if any fade transition is in progress.
 */

#pragma once
#include <raylib.h>
#include <memory>

class FadeManager
{
public:
	FadeManager() = default;
	~FadeManager();

	void Update(float dt);
	void Draw();
	void StartFadeIn(std::shared_ptr<Music> m = nullptr);
	void StartFadeOut();
	bool IsFading();
private:
	// --Fade Parameters--
	float	FadeAlpha{ 0.0f };
	bool	FadingIn{ false };
	bool	FadingOut{ false };
	float	FadeSpeed{ 1.0f };

	// --Music Reference--
	std::shared_ptr<Music> BackgroundMusic;
};

