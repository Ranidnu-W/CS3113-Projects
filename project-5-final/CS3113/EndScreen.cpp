/**
* Author: Deyon Wijewardana
* Assignment: Last Breath
* Date due: 12/07/2026, 2:00pm
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include "EndScreen.h"

EndScreen::EndScreen()
    : Scene{ { 0.0f, 0.0f }, "#000000" }, mMessageFilepath{ "" }, mPromptFilepath{ "" }
{}

EndScreen::EndScreen(Vector2 origin, const char *bgHexCode,
                     const char *messageFilepath, const char *promptFilepath)
    : Scene{ origin, bgHexCode },
      mMessageFilepath{ messageFilepath }, mPromptFilepath{ promptFilepath }
{}

EndScreen::~EndScreen() { shutdown(); }

void EndScreen::initialise()
{
    mGameState.nextSceneID   = NO_SCENE;
    mGameState.playerDied    = false;
    mGameState.player        = nullptr;
    mGameState.map           = nullptr;
    mGameState.creatureCount = 0;
    mGameState.depthLevel    = 0; // no lighting on this screen

    mBackgroundImage = LoadTexture("assets/end_background.png");
    mMessageTexture  = LoadTexture(mMessageFilepath);
    mPromptTexture   = LoadTexture(mPromptFilepath);
}

// ENTER is handled in processInput() in main.cpp
void EndScreen::update(float deltaTime) {}

void EndScreen::render()
{
    ClearBackground(ColorFromHex(mBGColourHexCode));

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

    drawCentred(mMessageTexture, { mOrigin.x, mOrigin.y - 60.0f  });
    drawCentred(mPromptTexture,  { mOrigin.x, mOrigin.y + 130.0f });
}

void EndScreen::shutdown()
{
    UnloadTexture(mBackgroundImage);
    UnloadTexture(mMessageTexture);
    UnloadTexture(mPromptTexture);

    mBackgroundImage = {};
    mMessageTexture  = {};
    mPromptTexture   = {};
}
