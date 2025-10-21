#include "Game.hpp"

Game::Game()
{

}

Game::~Game()
{
	CloseAudioDevice();
	CloseWindow();
}

Game& Game::GetInstance()
{
	static Game instance;
	return instance;
}

void Game::Init()
{
	InitWindow(Globals::SCREENWIDTH, Globals::SCREENHEIGHT, Globals::TITLE);
	Image icon = LoadImage(Globals::ICONPATH);
	SetWindowIcon(icon);
	SetTargetFPS(60);
	SetAudioStreamBufferSizeDefault(8192);
	InitAudioDevice();
	CurrentState = GameStateFactory::CreateState(GameStateEnum::MENU);
	CurrentState->OnEnter();
}

void Game::Run()
{
	Init();
	while (!ShouldClose && !WindowShouldClose()) {
		BeginDrawing();
		CurrentState->Update();
		CurrentState->Draw();
		EndDrawing();
	}
}

void Game::ChangeState(GameStateEnum newState)
{
	if (CurrentState)
		CurrentState->OnExit();
	CurrentState = GameStateFactory::CreateState(newState);
	if (CurrentState)
		CurrentState->OnEnter();
}

void Game::RequestClose()
{
	ShouldClose = true;
}

void Game::SendData(int data)
{
	SharedData = data;
}

int Game::GetData()
{
	return SharedData;
}
