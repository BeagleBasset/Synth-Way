#include "FadeManager.hpp"

FadeManager::~FadeManager()
{
}

void FadeManager::Update(float dt)
{
	bool musicUnload = false;
	if (FadingIn)
	{
		FadeAlpha -= FadeSpeed * dt;
		if (FadeAlpha <= 0.0f)
		{
			FadeAlpha	= 0.0f;
			FadingIn	= false;
		}
	}
	else if (FadingOut)
	{
		FadeAlpha += FadeSpeed * dt;
		if (FadeAlpha >= 1.0f)
		{
			FadeAlpha	= 1.0f;
			FadingOut	= false;
			musicUnload = true;
		}
	}

	if (BackgroundMusic) {
		float musicVolume = 1.0f - FadeAlpha;
		SetMusicVolume(*BackgroundMusic, musicVolume);
		UpdateMusicStream(*BackgroundMusic);
		if (musicUnload && FadeAlpha >= 1.0f) {
			StopMusicStream(*BackgroundMusic);
			UnloadMusicStream(*BackgroundMusic);
			BackgroundMusic.reset();
		}
	}
		
}

void FadeManager::Draw()
{
	if (FadeAlpha > 0.0f)
		DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, FadeAlpha));
}

void FadeManager::StartFadeIn(std::shared_ptr<Music> m)
{
	FadingIn	= true;
	FadingOut	= false;
	FadeAlpha	= 1.0f;
	BackgroundMusic = m;
	if (BackgroundMusic) PlayMusicStream(*BackgroundMusic);
}

void FadeManager::StartFadeOut()
{
	FadingOut	= true;
	FadingIn	= false;
	FadeAlpha	= 0.0f;
}

bool FadeManager::IsFading()
{
	return FadingIn || FadingOut;
}