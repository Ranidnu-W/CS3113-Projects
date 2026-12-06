/**
* Author: Deyon Wijewardana
* Assignment: Last Breath
* Date due: 12/07/2026, 2:00pm
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include "Menu.h"

Menu::Menu()
    : Scene{ { 0.0f, 0.0f }, "#000000" }
{}

Menu::Menu(Vector2 origin, const char *bgHexCode)
    : Scene{ origin, bgHexCode }
{}

Menu::~Menu() { shutdown(); }

void Menu::initialise()
{
    mGameState.nextSceneID   = NO_SCENE;
    mGameState.playerDied    = false;
    mGameState.player        = nullptr;
    mGameState.map           = nullptr;
    mGameState.creatureCount = 0;
    mGameState.depthLevel    = 0; // no lighting on the menu

    mBackgroundImage     = LoadTexture("assets/menu_background.png");
    mTitleTexture        = LoadTexture("assets/title.png");
    mInstructionsTexture = LoadTexture("assets/instructions.png");
    mPromptTexture       = LoadTexture("assets/press_enter.png");

    mGameState.bgm = LoadMusicStream("assets/menu_music.mp3");
    SetMusicVolume(mGameState.bgm, 0.3f);
    PlayMusicStream(mGameState.bgm);
}

// ENTER is handled in processInput() in main.cpp
void Menu::update(float deltaTime)
{
    UpdateMusicStream(mGameState.bgm);
}

void Menu::render()
{
    ClearBackground(ColorFromHex(mBGColourHexCode));

    // background art fills the whole window (drawn at 2x)
    Rectangle textureArea = {
        0.0f, 0.0f,
        static_cast<float>(mBackgroundImage.width),
        static_cast<float>(mBackgroundImage.height)
    };
    Rectangle destinationArea = {
        0.0f, 0.0f,
        mBackgroundImage.width  * SPRITE_SCALE,
        mBackgroundImage.height * SPRITE_SCALE
    };
    DrawTexturePro(mBackgroundImage, textureArea, destinationArea, { 0.0f, 0.0f }, 0.0f, WHITE);

    drawCentred(mTitleTexture,        { mOrigin.x, mOrigin.y - 195.0f });
    drawCentred(mInstructionsTexture, { mOrigin.x, mOrigin.y + 25.0f  });
    drawCentred(mPromptTexture,       { mOrigin.x, mOrigin.y + 210.0f });
}

void Menu::shutdown()
{
    UnloadTexture(mBackgroundImage);
    UnloadTexture(mTitleTexture);
    UnloadTexture(mInstructionsTexture);
    UnloadTexture(mPromptTexture);

    mBackgroundImage     = {};
    mTitleTexture        = {};
    mInstructionsTexture = {};
    mPromptTexture       = {};

    UnloadMusicStream(mGameState.bgm);
    mGameState.bgm = {};
}
