/**
* Author: Deyon Wijewardana
* Assignment: Last Breath
* Date due: 12/07/2026, 2:00pm
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include "LevelB.h"

LevelB::LevelB()
    : Scene{ { 0.0f, 0.0f }, "#000000" }
{}

LevelB::LevelB(Vector2 origin, const char *bgHexCode)
    : Scene{ origin, bgHexCode }
{}

LevelB::~LevelB() { shutdown(); }

void LevelB::initialise()
{
    // ----- what makes this dive different -----
    mFishGoal              = 6;
    mOxygenDrain           = 1.2f; // oxygen lost per second
    mStartDepth            = 60;
    mNextScene             = LEVEL_C;
    mBannerFile            = "assets/banner_2.png";
    mBackgroundFile        = "assets/background_2.png";
    mGameState.depthLevel  = 2; // tells the shader how dark it is

    startDive(mLevelData, LEVEL_WIDTH, LEVEL_HEIGHT, "assets/reef_music.mp3");

    addSubmarine(19, 4);
    addDiver(19, 7);

    // fish to catch (column, row)
    addFish(30, 9);
    addFish(10, 17);
    addDartFish(26, 18);
    addFish(18, 27);
    addFish(33, 35);
    addDartFish(12, 45);
    addFish(28, 45);
    addFish(10, 54);
    addDartFish(20, 62);

    // big fish (column, row)
    addBigFish(20, 45);

    // jellyfish (column, row)
    addJellyfish(20, 16);
    addJellyfish(8, 27);
    addJellyfish(22, 37);
    addJellyfish(33, 44);
    addJellyfish(18, 55);

    // air bubble vents (column, row)
    addBubble(8, 9);
    addBubble(33, 17);
    addBubble(6, 45);
    addBubble(33, 62);
}

void LevelB::update(float deltaTime) { updateDive(deltaTime); }

void LevelB::render() { renderDive(); }

void LevelB::shutdown()
{
    // only clean up if the dive was actually started
    if (mGameState.player != nullptr) endDive();
}
