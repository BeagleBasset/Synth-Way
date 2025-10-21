#include "MenuState.hpp"

MenuState::MenuState()
    : ButtonSprite(Globals::TEXTUREBUTTONSPATH, 215, 85)
{
	Background = LoadTexture(Globals::MENUSTATEBACKGROUNDPATH);
}

MenuState::~MenuState()
{
	UnloadTexture(Background);
}

void MenuState::OnEnter()
{
	auto bgMusic = std::make_shared<Music>(LoadMusicStream(Globals::SOUNDMENUSTATEBACKGROUNDMUSICPATH));
	fadeManager.StartFadeIn(bgMusic);
	ButtonPressed = false;
}

void MenuState::OnExit()
{
	fadeManager.StartFadeOut();
}

void MenuState::Update()
{

	fadeManager.Update(GetFrameTime());
	UpdateButtonState();
}

void MenuState::Draw()
{
	DrawTexture(Background, 0, 0, WHITE);
	DrawButtons();
	fadeManager.Draw();
}

void MenuState::UpdateButtonState()
{
    BlinkTimer += GetFrameTime();

    if (IsKeyPressed(KEY_DOWN)) SelectedIndex = 1;
    if (IsKeyPressed(KEY_UP))   SelectedIndex = 0;

    if (IsKeyPressed(KEY_ENTER))
    {
        ButtonPressed = true;
        OnExit();
    }

    if (ButtonPressed && !fadeManager.IsFading())
    {
        if (SelectedIndex == 0)
            Game::GetInstance().ChangeState(GameStateEnum::PLAY);
        else if (SelectedIndex == 1)
			Game::GetInstance().RequestClose();
    }

    if (BlinkTimer >= 1.0f) BlinkTimer = 0.0f;
}

void MenuState::DrawButtons()
{
    bool visible = fmod(BlinkTimer, 1.0f) < 0.5f;

    Vector2 playPos = { Globals::SCREENWIDTH / 2.0f, Globals::SCREENHEIGHT / 2.0f - 50 };
    Vector2 quitPos = { Globals::SCREENWIDTH / 2.0f, Globals::SCREENHEIGHT / 2.0f + 50 };

    int playIndex = (SelectedIndex == 0 && visible) ? 1 : 0;
    ButtonSprite.DrawSprite(playIndex, playPos, false, 1.0f, WHITE);

    int quitIndex = (SelectedIndex == 1 && visible) ? 3 : 2;
    ButtonSprite.DrawSprite(quitIndex, quitPos, false, 1.0f, WHITE);
}
