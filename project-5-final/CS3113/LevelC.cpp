/**
* Author: Deyon Wijewardana
* Assignment: Last Breath
* Date due: 12/07/2026, 2:00pm
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include "LevelC.h"

LevelC::LevelC()
    : Scene{ { 0.0f, 0.0f }, "#000000" }
{}

LevelC::LevelC(Vector2 origin, const char *bgHexCode)
    : Scene{ origin, bgHexCode }
{}

LevelC::~LevelC() { shutdown(); }

void LevelC::initialise()
{
    // ----- what makes this dive different -----
    mFishGoal              = 7;
    mOxygenDrain           = 1.4f; // oxygen lost per second
    mStartDepth            = 135;
    mNextScene             = WIN;
    mBannerFile            = "assets/banner_3.png";
    mBackgroundFile        = "assets/background_3.png";
    mGameState.depthLevel  = 3; // tells the shader how dark it is

    startDive(mLevelData, LEVEL_WIDTH, LEVEL_HEIGHT, "assets/abyss_music.mp3");

    addSubmarine(19, 4);
    addDiver(19, 7);

    // fish to catch (column, row)
    addDartFish(30, 9);
    addDartFish(9, 17);
    addFish(25, 26);
    addDartFish(18, 35);
    addDartFish(32, 35);
    addFish(10, 44);
    addDartFish(10, 53);
    addDartFish(24, 53);
    addDartFish(30, 62);
    addFish(20, 75);

    // big fish (column, row)
    addBigFish(24, 26);
    addBigFish(16, 53);
    addBigFish(22, 72);

    // jellyfish (column, row)
    addJellyfish(22, 16);
    addJellyfish(14, 26);
    addJellyfish(26, 35);
    addJellyfish(18, 44);
    addJellyfish(30, 53);
    addJellyfish(14, 62);
    addJellyfish(26, 72);

    // air bubble vents (column, row)
    addBubble(8, 9);
    addBubble(33, 17);
    addBubble(6, 44);
    addBubble(34, 53);
    addBubble(8, 72);
}

void LevelC::update(float deltaTime) { updateDive(deltaTime); }

void LevelC::render() { renderDive(); }

void LevelC::shutdown()
{
    // only clean up if the dive was actually started
    if (mGameState.player != nullptr) endDive();
}
