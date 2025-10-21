#include "PlayState.hpp"

PlayState::PlayState()
	: NumberSprite(Globals::TEXTURENUMBERSPATH, 210, 210)
{
	Background = LoadTexture(Globals::PLAYSTATEBACKGROUNDPATH);
}

PlayState::~PlayState()
{
	UnloadTexture(Background);
}


void PlayState::OnEnter()
{
	BgMusic = std::make_shared<Music>(LoadMusicStream(Globals::SOUNDPLAYSTATEBACKGROUNDMUSICPATH));
	fadeManager.StartFadeIn(BgMusic);
	CountdownActive = true;
	CurrentIndex	= 0;
	CountdownTime	= 1.0f;
	NumberScale		= 2.5f;
	Score			= 0;
	CurrentSubState = PlaySubState::FADING_IN;
}

void PlayState::OnExit()
{
	if (BgMusic)
	{
		StopMusicStream(*BgMusic);
		UnloadMusicStream(*BgMusic);
		BgMusic.reset();
	}
	fadeManager.StartFadeOut();
	Game::GetInstance().SendData(Score);
}

void PlayState::Update()
{
	UpdateMusicStream(*BgMusic);
	HandleSubStates();
}

void PlayState::Draw()
{
	DrawTexture(Background, 0, 0, WHITE);
	road.DrawRoad(CarSpeed);
	trafficManager.Draw();
	car.Draw();
	assetManager.Draw();
	DrawScore();
	if (!fadeManager.IsFading() && CountdownActive)
	{
		DrawCountdown();
	}
	if (CurrentSubState == PlaySubState::GAME_OVER)
	{
		DrawGameOver();
	}
	fadeManager.Draw();
}

void PlayState::UpdateCountdown()
{
	CountdownTime -= GetFrameTime();
	if(NumberScale > 1.0f)
		NumberScale -= GetFrameTime() * 1.5f; 

	if (CountdownTime <= 0.0f)
	{
		CurrentIndex++;
		CountdownTime	= 1.0f;
		NumberScale		= 2.5f;

		if (CurrentIndex == 3) 
		{
			CountdownTime	= 2.0f;
			CurrentSubState = PlaySubState::PLAYING;
		}

		if (CurrentIndex > 3) // 3,2,1,GO
		{
			CountdownActive = false;
		}
	}
}

void PlayState::DrawCountdown()
{
	Vector2 pos = { Globals::SCREENWIDTH / 2.0f, Globals::SCREENHEIGHT / 2.0f };
	NumberSprite.DrawSprite(CurrentIndex, pos, false, NumberScale, WHITE);
}

void PlayState::UpdateScore()
{
	Score = static_cast<int>(road.GetDistance() * SCOREMULTIPLIER);
}

void PlayState::UpdateFadeIn()
{
	fadeManager.Update(GetFrameTime());
	if(fadeManager.IsFading() == false)
		CurrentSubState = PlaySubState::COUNTDOWN;
}

void PlayState::UpdatePlaying()
{
	// We need to update the Countdown because the player can drive during GO sign
	if(CountdownActive)
		UpdateCountdown();
	UpdateScore();
	CarSpeed = car.Update(road.GetCurvature());
	trafficManager.Update(GetFrameTime());
	assetManager.Update();
	if(car.IsCrash())
	{
		CurrentSubState = PlaySubState::GAME_OVER;
		CarSpeed = 0;
		GameOverBlinkTimer = 0.0f;
		BlinkVisible = true;
	}
}

void PlayState::UpdateGameOver()
{
	GameOverBlinkTimer += GetFrameTime();

	if (GameOverBlinkTimer >= 0.5f)
	{
		BlinkVisible = !BlinkVisible;
		GameOverBlinkTimer = 0.0f;
	}

	if (IsKeyPressed(KEY_ENTER))
	{
		Game::GetInstance().ChangeState(GameStateEnum::HIGHSCORE);
	}
}

void PlayState::DrawScore()
{
	DrawText(TextFormat("SCORE: %04i", Score), 20, 20, 30, RAYWHITE);
}

void PlayState::HandleSubStates()
{
	switch (CurrentSubState)
	{
	case PlaySubState::FADING_IN:
		UpdateFadeIn();
		break;
	case PlaySubState::COUNTDOWN:
		UpdateCountdown();
		break;
	case PlaySubState::PLAYING:
		UpdatePlaying();
		break;
	case PlaySubState::GAME_OVER:
		UpdateGameOver();
		break;
	}
}

void PlayState::DrawGameOver()
{
	const int fontSize = 60;
	const int screenW = Globals::SCREENWIDTH;
	const int screenH = Globals::SCREENHEIGHT;

	const char* gameOverText = "GAME OVER!";
	int textWidth = MeasureText(gameOverText, fontSize);
	DrawText(gameOverText, screenW / 2 - textWidth / 2 + 4, screenH / 2 - 100 + 4, fontSize, BLACK);
	DrawText(gameOverText, screenW / 2 - textWidth / 2, screenH / 2 - 100, fontSize, GAMEOVER_RED);

	DrawText(TextFormat("SCORE: %04i", Score),
		screenW / 2 - MeasureText(TextFormat("SCORE: %04i", Score), 30) / 2,
		screenH / 2, 30, YELLOW);

	const char* tipText = "Next time drive safer! Don't be like Poxi...";
	DrawText(tipText, screenW / 2 - MeasureText(tipText, 25) / 2,
		screenH / 2 + 60, 25, GAMEOVER_BLUE);

	// GameOver blinking logic
	if (!BlinkVisible)
	{
		const char* pressText = "Press ENTER!";
		DrawText(pressText, screenW / 2 - MeasureText(pressText, 25) / 2,
			screenH / 2 + 120, 25, GAMEOVER_GREEN);
	}
}


