/**
* Author: Deyon Wijewardana
* Assignment: Last Breath
* Date due: 12/07/2026, 2:00pm
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include "LevelA.h"

LevelA::LevelA()
    : Scene{ { 0.0f, 0.0f }, "#000000" }
{}

LevelA::LevelA(Vector2 origin, const char *bgHexCode)
    : Scene{ origin, bgHexCode }
{}

LevelA::~LevelA() { shutdown(); }

void LevelA::initialise()
{
    // ----- what makes this dive different -----
    mFishGoal              = 5;
    mOxygenDrain           = 1.0f; // oxygen lost per second
    mStartDepth            = 0;
    mNextScene             = LEVEL_B;
    mBannerFile            = "assets/banner_1.png";
    mBackgroundFile        = "assets/background_1.png";
    mGameState.depthLevel  = 1; // tells the shader how dark it is

    startDive(mLevelData, LEVEL_WIDTH, LEVEL_HEIGHT, "assets/shallows_music.mp3");

    addSubmarine(19, 4);
    addDiver(19, 7);

    // fish to catch (column, row)
    addFish(8, 9);
    addFish(31, 17);
    addFish(12, 18);
    addFish(22, 28);
    addFish(28, 38);
    addFish(9, 47);
    addFish(30, 47);

    // jellyfish (column, row)
    addJellyfish(20, 17);
    addJellyfish(14, 38);

    // air bubble vents (column, row)
    addBubble(33, 9);
    addBubble(8, 28);
    addBubble(22, 47);
}

void LevelA::update(float deltaTime) { updateDive(deltaTime); }

void LevelA::render() { renderDive(); }

void LevelA::shutdown()
{
    // only clean up if the dive was actually started
    if (mGameState.player != nullptr) endDive();
}
