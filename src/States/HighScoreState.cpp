#include "HighScoreState.hpp"
#include <fstream>
#include <iomanip>
#include <sstream>
#include <ostream>

HighScoreState::HighScoreState()
    : ButtonSprite(Globals::TEXTUREBUTTONSPATH, 215, 85)
{
	Background = LoadTexture(Globals::HIGHSCORESTATEBACKGROUNDPATH);
    silver = Color{ 200, 200, 200, 255 };
    bronze = Color{ 205, 127, 50, 255 };
}

HighScoreState::~HighScoreState()
{
	UnloadTexture(Background);
}

void HighScoreState::OnEnter()
{
	Score = Game::GetInstance().GetData();
	LoadHighScores();
	IsNewHighScoreFlag = IsNewHighScore(Score);
    if (IsNewHighScoreFlag)
    {
		TempList = MakeTempList();
		DrawList = TempList;
    }
	else
    {
        DrawList = HighScores;
	}
	auto bgMusic = std::make_shared<Music>(LoadMusicStream(Globals::SOUNDHIGHSCORESTATEBACKGROUNDMUSICPATH));
	fadeManager.StartFadeIn(bgMusic);
	ButtonPressed = false;
}

void HighScoreState::OnExit()
{
	fadeManager.StartFadeOut();
}

void HighScoreState::Update()
{
	fadeManager.Update(GetFrameTime());
    if(!IsNewHighScoreFlag)
        UpdateButtonState();
    else
		UpdateNewHighScore();
}

void HighScoreState::Draw()
{
	DrawTexture(Background, 0, 0, WHITE);
    if (!IsNewHighScoreFlag)
        DrawButtons();
    else
        DrawCongratsText();
	DrawHighScores(DrawList, IsNewHighScoreFlag);
	fadeManager.Draw();
}

void HighScoreState::UpdateButtonState()
{
    BlinkTimer += GetFrameTime();

    if (IsKeyPressed(KEY_RIGHT))    SelectedIndex = 1;
    if (IsKeyPressed(KEY_LEFT))     SelectedIndex = 0;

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

void HighScoreState::DrawButtons()
{
    bool visible = fmod(BlinkTimer, 1.0f) < 0.5f;

    Vector2 playPos = { PLAYBUTTONWIDTHOFFSET, Globals::SCREENHEIGHT - BUTTONHEIGHTOFFSET };
    Vector2 quitPos = { Globals::SCREENWIDTH - QUITBUTTONSWIDTHOFFSET, Globals::SCREENHEIGHT - BUTTONHEIGHTOFFSET };

    int playIndex = (SelectedIndex == 0 && visible) ? 1 : 0;
    ButtonSprite.DrawSprite(playIndex, playPos, false, 1.0f, WHITE);

    int quitIndex = (SelectedIndex == 1 && visible) ? 3 : 2;
    ButtonSprite.DrawSprite(quitIndex, quitPos, false, 1.0f, WHITE);
}

void HighScoreState::LoadHighScores()
{
	std::ifstream file(Globals::HIGHSCOREFILEPATH, std::ios::binary);
	if (!file.is_open())
	{
		TraceLog(LOG_WARNING, "Unable to open the HighScore.bin file!");
		return;
	}

	HighScoreEntry entry;
	while (file.read(reinterpret_cast<char*>(&entry), sizeof(HighScoreEntry)))
	{
		HighScores.push_back(entry);
	}

	file.close();
}

void HighScoreState::DrawHighScores(std::vector<HighScoreEntry> drawScores, bool isNewHighscore)
{
    bool showCursor = false;
    if(isNewHighscore)
		showCursor = UpdateCursorBlink();
    
    for (size_t i = 0; i < drawScores.size(); ++i)
    {
        int y = StartY + (int)i * LineHeight;
        auto lineColor = GetColorForIndex((int)i);
        DrawRank((int)i, y, lineColor);

		// Draw differently if it's the new high score entry
        if ((int)i == NewHighScoreIndex)
        {
            DrawInputField(y);
            DrawUserInput(y, lineColor, showCursor);
            DrawScore(y, lineColor, Score);
        }
        else
        {
            DrawText(drawScores[i].name, NameX, y, FontSize, lineColor);
            DrawScore(y, lineColor, drawScores[i].score);
        }
    }
}

bool HighScoreState::IsNewHighScore(int score)
{
   for(size_t i = 0; i < HighScores.size(); ++i)
   {
       if (score > HighScores[i].score)
       {
		   NewHighScoreIndex = static_cast<int>(i);
           return true;
       }
   }
   return false;
}

void HighScoreState::UpdateNewHighScore()
{
	HandleUserInput();
	HandleBackspace();
    if (IsKeyPressed(KEY_ENTER) && !InputName.empty())
		ConfirmNewHighScoreEntry();
}

void HighScoreState::DrawCongratsText()
{
    std::string congrats;
    auto fontColor = RAYWHITE;
    if (NewHighScoreIndex == 0)
    {
        congrats = "Congrats! You are the best driver of the Universe!";
        fontColor = YELLOW;
    }
    else
    {
        congrats = TextFormat("Congrats! You reached the %d. position.", NewHighScoreIndex + 1);
    }
    int congratsW = MeasureText(congrats.c_str(), 30);
    DrawText(congrats.c_str(), (Globals::SCREENWIDTH - congratsW) / 2, Globals::SCREENHEIGHT - 100, 30, fontColor);
}

bool HighScoreState::UpdateCursorBlink()
{
    static float cursorTimer = 0.0f;
    cursorTimer += GetFrameTime();
    return fmod(cursorTimer, 1.0f) < 0.5f;
}

std::vector<HighScoreEntry> HighScoreState::MakeTempList()
{
    std::vector<HighScoreEntry> tempList = HighScores;

    HighScoreEntry placeholder{};
    memset(placeholder.name, 0, sizeof(placeholder.name));
    placeholder.score = Score;
    tempList.insert(tempList.begin() + NewHighScoreIndex, placeholder);
    tempList.pop_back();

	return tempList;
}

Color HighScoreState::GetColorForIndex(int index)
{
    switch (index)
    {
	case 0:
        return YELLOW;
		break;
	case 1:
        return silver;
		break;
        case 2:
			return bronze;
    default:
		return RAYWHITE;
    }
}

void HighScoreState::DrawInputField(int height)
{
    int boxWidth = 360;
    int boxHeight = FontSize + 10;
    DrawRectangleLines(NameX - 10, height - 5, boxWidth, boxHeight, RED);
}

void HighScoreState::DrawRank(int index, int height, Color lineColor)
{
    std::string rankStr = TextFormat("%d.", index + 1);
    DrawText(rankStr.c_str(), RankX, height, FontSize, lineColor);
}

void HighScoreState::DrawUserInput(int height, Color lineColor, bool showCursor)
{
    std::string displayText = InputName;
    if (showCursor)
        displayText += "_";

    DrawText(displayText.c_str(), NameX, height, FontSize, lineColor);
}

void HighScoreState::DrawScore(int height, Color lineColor, int score)
{
    std::string scoreStr = TextFormat("%d", score);
    int scoreTextW = MeasureText(scoreStr.c_str(), FontSize);
    DrawText(scoreStr.c_str(), ScoreRightX - scoreTextW, height, FontSize, lineColor);
}

void HighScoreState::HandleUserInput()
{
    int key = GetCharPressed();
    while (key > 0)
    {
        if ((key >= 32) && (key <= 125) && InputName.size() < sizeof(HighScoreEntry::name) - 1)
            InputName += static_cast<char>(key);

        key = GetCharPressed();
    }
}

void HighScoreState::HandleBackspace()
{
    if (IsKeyPressed(KEY_BACKSPACE) && !InputName.empty())
        InputName.pop_back();
}

void HighScoreState::ConfirmNewHighScoreEntry()
{
    NameEntered = true;
	SetNewHighScoreVector();
    SaveHighScoresToFile();
	SetVariablesAfterEntry();
}

void HighScoreState::SaveHighScoresToFile()
{
    std::ofstream out(Globals::HIGHSCOREFILEPATH, std::ios::binary | std::ios::trunc);
    for (auto& e : HighScores)
        out.write(reinterpret_cast<const char*>(&e), sizeof(HighScoreEntry));
    out.close();
}

void HighScoreState::SetNewHighScoreVector()
{
    HighScoreEntry newEntry{};
    COPY_STR(newEntry.name, InputName.c_str(), sizeof(newEntry.name));
    newEntry.name[sizeof(newEntry.name) - 1] = '\0';
    newEntry.score = Score;

    HighScores.insert(HighScores.begin() + NewHighScoreIndex, newEntry);
    HighScores.pop_back();
}

void HighScoreState::SetVariablesAfterEntry()
{
    IsNewHighScoreFlag = false;
    DrawList = HighScores;
    NewHighScoreIndex = -1;
}
