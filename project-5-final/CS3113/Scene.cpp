/**
* Author: Deyon Wijewardana
* Assignment: Last Breath
* Date due: 12/07/2026, 2:00pm
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include "Scene.h"

Scene::Scene() : mGameState{}, mOrigin{} {}

Scene::Scene(Vector2 origin, const char *bgHexCode)
    : mGameState{}, mOrigin{ origin }, mBGColourHexCode{ bgHexCode }
{}

// centre of a map tile in world coordinates
Vector2 Scene::tileToWorld(int col, int row)
{
    return {
        mGameState.map->getLeftBoundary() + col * TILE_SIZE + TILE_SIZE / 2.0f,
        mGameState.map->getTopBoundary()  + row * TILE_SIZE + TILE_SIZE / 2.0f
    };
}

void Scene::drawCentred(Texture2D texture, Vector2 position)
{
    Rectangle textureArea = {
        0.0f, 0.0f,
        static_cast<float>(texture.width),
        static_cast<float>(texture.height)
    };

    Rectangle destinationArea = {
        position.x, position.y,
        static_cast<float>(texture.width),
        static_cast<float>(texture.height)
    };

    Vector2 originOffset = { texture.width / 2.0f, texture.height / 2.0f };

    DrawTexturePro(texture, textureArea, destinationArea, originOffset, 0.0f, WHITE);
}

// draws text like "3/5" or "24M" using the pictures in digits.png (28 x 32 each)
// (the order in the picture is 0 1 2 3 4 5 6 7 8 9 / M)
void Scene::drawNumbers(std::string text, Vector2 position)
{
    for (int i = 0; i < text.size(); i++)
    {
        int glyph = 0;

        if      (text[i] == '/') glyph = 10;
        else if (text[i] == 'M') glyph = 11;
        else                     glyph = text[i] - '0';

        Rectangle textureArea     = getUVRectangle(&mDigitsTexture, glyph, 1, 12);
        Rectangle destinationArea = { position.x + i * 28.0f, position.y, 28.0f, 32.0f };

        DrawTexturePro(mDigitsTexture, textureArea, destinationArea, { 0.0f, 0.0f }, 0.0f, WHITE);
    }
}

/*
    ----------- SETTING UP A DIVE -----------
*/
void Scene::startDive(unsigned int *levelData, int width, int height, const char *musicFilepath)
{
    mGameState.nextSceneID   = NO_SCENE;
    mGameState.playerDied    = false;
    mGameState.creatureCount = 0;
    mGameState.oxygen        = MAX_OXYGEN;
    mGameState.hurtTimer     = 0.0f;
    mGameState.fishCaught    = 0;
    mGameState.alarmOn       = false;
    mLevelTime               = 0.0f;
    mAlarmTimer              = 0.0f;

    mGameState.bgm = LoadMusicStream(musicFilepath);
    SetMusicVolume(mGameState.bgm, 0.3f);
    PlayMusicStream(mGameState.bgm);

    mGameState.map = new Map(
        width, height,          // map grid cols & rows
        levelData,              // grid data
        "assets/tileset.png",   // texture filepath
        TILE_SIZE,              // tile size
        TILESET_COLUMNS, 1,     // texture cols & rows
        mOrigin                 // in-game origin
    );

    // the harpoon is made once and switched on/off when it's fired
    std::map<Direction, std::vector<int>> harpoonAtlas = {
        { RIGHT, { 0 } },
        { LEFT,  { 1 } },
    };

    mGameState.harpoon = new Entity(
        mOrigin,                                    // position
        { 34.0f * SPRITE_SCALE, 11.0f * SPRITE_SCALE }, // scale
        "assets/harpoon.png",                       // texture file address
        ATLAS,                                      // single image or atlas?
        { 2, 1 },                                   // atlas dimensions
        harpoonAtlas,                               // actual atlas
        HARPOON                                     // entity type
    );
    mGameState.harpoon->setSpeed(HARPOON_SPEED);
    mGameState.harpoon->setColliderDimensions({ 56.0f, 12.0f });
    mGameState.harpoon->deactivate();

    mBackgroundTexture = LoadTexture(mBackgroundFile);
    mBannerTexture     = LoadTexture(mBannerFile);
    mReturnTexture     = LoadTexture("assets/return_to_sub.png");
    mLowOxygenTexture  = LoadTexture("assets/low_oxygen.png");
    mOxygenBarTexture  = LoadTexture("assets/oxygen_bar.png");
    mOxygenFillTexture = LoadTexture("assets/oxygen_fill.png");
    mDigitsTexture     = LoadTexture("assets/digits.png");
    mDepthPanelTexture = LoadTexture("assets/depth_panel.png");
    mFishPanelTexture  = LoadTexture("assets/fish_panel.png");

    mHarpoonSound = LoadSound("assets/harpoon.wav");
    mCatchSound   = LoadSound("assets/catch.wav");
    mBiteSound    = LoadSound("assets/bite.wav");
    mStingSound   = LoadSound("assets/sting.wav");
    mClankSound   = LoadSound("assets/clank.wav");
    mBubbleSound  = LoadSound("assets/bubble.wav");
    mAlarmSound   = LoadSound("assets/alarm.wav");
    SetSoundVolume(mAlarmSound, 0.5f);
}

void Scene::addDiver(int col, int row)
{
    // diver.png: row 0 = swim right, row 1 = swim left,
    //            row 2 = idle right, row 3 = idle left (7 columns)
    std::map<Direction, std::vector<int>> swimAtlas = {
        { RIGHT, { 0, 1, 2, 3, 4, 5, 6 }        },
        { LEFT,  { 7, 8, 9, 10, 11, 12, 13 }    },
    };
    std::map<Direction, std::vector<int>> idleAtlas = {
        { RIGHT, { 14, 15, 16, 17, 18, 19 }     },
        { LEFT,  { 21, 22, 23, 24, 25, 26 }     },
    };

    mGameState.player = new Entity(
        tileToWorld(col, row),                          // position
        { 53.0f * SPRITE_SCALE, 58.0f * SPRITE_SCALE }, // scale
        "assets/diver.png",                             // texture file address
        ATLAS,                                          // single image or atlas?
        { 4, 7 },                                       // atlas dimensions
        swimAtlas,                                      // actual atlas
        PLAYER                                          // entity type
    );

    mGameState.player->setIdleAnimationAtlas(idleAtlas);
    mGameState.player->setSpeed(260);
    mGameState.player->setFrameSpeed(10);
    mGameState.player->setColliderDimensions({ 48.0f, 48.0f });
}

void Scene::addSubmarine(int col, int row)
{
    mGameState.submarine = new Entity(
        tileToWorld(col, row),                          // position
        { 66.0f * SPRITE_SCALE, 42.0f * SPRITE_SCALE }, // scale
        "assets/submarine.png",                         // texture file address
        SUBMARINE                                       // entity type
    );
}

void Scene::addCreature(Entity *creature)
{
    if (mGameState.creatureCount >= MAX_CREATURES)
    {
        delete creature;
        return;
    }

    mGameState.creatures[mGameState.creatureCount] = creature;
    mGameState.creatureCount++;
}

// small orange striped fish: the ones you catch
void Scene::addFish(int col, int row)
{
    std::map<Direction, std::vector<int>> atlas = {
        { RIGHT, { 0, 1, 2, 3 } },
        { LEFT,  { 4, 5, 6, 7 } },
    };

    Entity *fish = new Entity(
        tileToWorld(col, row),                          // position
        { 25.0f * SPRITE_SCALE, 20.0f * SPRITE_SCALE }, // scale
        "assets/fish.png",                              // texture file address
        ATLAS,                                          // single image or atlas?
        { 2, 4 },                                       // atlas dimensions
        atlas,                                          // actual atlas
        NPC                                             // entity type
    );

    fish->setAIType(WANDERER);
    fish->setAIState(SWIMMING);
    fish->setSpeed(60);
    fish->setFrameSpeed(6);
    fish->setColliderDimensions({ 40.0f, 30.0f });
    fish->moveLeft();

    addCreature(fish);
}

// faster blue fish (also caught for the goal)
void Scene::addDartFish(int col, int row)
{
    std::map<Direction, std::vector<int>> atlas = {
        { RIGHT, { 0, 1, 2, 3 } },
        { LEFT,  { 4, 5, 6, 7 } },
    };

    Entity *fish = new Entity(
        tileToWorld(col, row),                          // position
        { 30.0f * SPRITE_SCALE, 16.0f * SPRITE_SCALE }, // scale
        "assets/dart_fish.png",                         // texture file address
        ATLAS,                                          // single image or atlas?
        { 2, 4 },                                       // atlas dimensions
        atlas,                                          // actual atlas
        NPC                                             // entity type
    );

    fish->setAIType(WANDERER);
    fish->setAIState(SWIMMING);
    fish->setSpeed(100);
    fish->setFrameSpeed(10);
    fish->setColliderDimensions({ 52.0f, 22.0f });
    fish->moveRight();

    addCreature(fish);
}

// the shark that chases you
void Scene::addBigFish(int col, int row)
{
    std::map<Direction, std::vector<int>> atlas = {
        { RIGHT, { 0, 1, 2, 3 } },
        { LEFT,  { 4, 5, 6, 7 } },
    };

    Entity *bigFish = new Entity(
        tileToWorld(col, row),                          // position
        { 54.0f * SPRITE_SCALE, 30.0f * SPRITE_SCALE }, // scale
        "assets/big_fish.png",                          // texture file address
        ATLAS,                                          // single image or atlas?
        { 2, 4 },                                       // atlas dimensions
        atlas,                                          // actual atlas
        NPC                                             // entity type
    );

    bigFish->setAIType(FOLLOWER);
    bigFish->setAIState(IDLE);
    bigFish->setSpeed(70);
    bigFish->setFrameSpeed(6);
    bigFish->setColliderDimensions({ 88.0f, 40.0f });
    bigFish->moveLeft();

    addCreature(bigFish);
}

void Scene::addJellyfish(int col, int row)
{
    std::map<Direction, std::vector<int>> atlas = {
        { RIGHT, { 0, 1, 2, 3 } },
        { LEFT,  { 0, 1, 2, 3 } },
    };

    Entity *jellyfish = new Entity(
        tileToWorld(col, row),                          // position
        { 25.0f * SPRITE_SCALE, 28.0f * SPRITE_SCALE }, // scale
        "assets/jellyfish.png",                         // texture file address
        ATLAS,                                          // single image or atlas?
        { 1, 4 },                                       // atlas dimensions
        atlas,                                          // actual atlas
        NPC                                             // entity type
    );

    jellyfish->setAIType(FLOATER);
    jellyfish->setAIState(SWIMMING);
    jellyfish->setSpeed(30);
    jellyfish->setFrameSpeed(5);
    jellyfish->setColliderDimensions({ 40.0f, 44.0f });
    jellyfish->moveDown();

    addCreature(jellyfish);
}

void Scene::addBubble(int col, int row)
{
    Entity *bubble = new Entity(
        tileToWorld(col, row),                          // position
        { 18.0f * SPRITE_SCALE, 18.0f * SPRITE_SCALE }, // scale
        "assets/bubble.png",                            // texture file address
        NPC                                             // entity type
    );

    bubble->setAIType(RISER);
    bubble->setAIState(SWIMMING);
    bubble->setSpeed(55);
    bubble->setColliderDimensions({ 30.0f, 30.0f });

    addCreature(bubble);
}

/*
    ----------- PLAYING A DIVE -----------
*/
void Scene::fireHarpoon()
{
    Entity *player  = mGameState.player;
    Entity *harpoon = mGameState.harpoon;

    // only one harpoon at a time
    if (player == nullptr || harpoon->isActive()) return;

    // shoot it from in front of the diver, the way they're facing
    Vector2 start = player->getPosition();

    if (player->getDirection() == RIGHT)
    {
        start.x += HARPOON_OFFSET;
        harpoon->moveRight();
    }
    else
    {
        start.x -= HARPOON_OFFSET;
        harpoon->moveLeft();
    }

    harpoon->setPosition(start);
    harpoon->setStartPosition(start);
    harpoon->activate();

    PlaySound(mHarpoonSound);
}

void Scene::updateDive(float deltaTime)
{
    UpdateMusicStream(mGameState.bgm);
    mLevelTime += deltaTime;

    Entity *player  = mGameState.player;
    Entity *harpoon = mGameState.harpoon;

    player->update(deltaTime, nullptr, mGameState.map);

    // ----- oxygen runs out a little every second -----
    mGameState.oxygen -= mOxygenDrain * deltaTime;

    if (mGameState.hurtTimer > 0.0f) mGameState.hurtTimer -= deltaTime;

    // ----- harpoon: stops at rocks or after flying far enough -----
    harpoon->update(deltaTime, nullptr, mGameState.map);

    if (harpoon->isActive())
    {
        bool  hitRock   = harpoon->isCollidingLeft() || harpoon->isCollidingRight();
        float travelled = Vector2Distance(harpoon->getPosition(), harpoon->getStartPosition());

        if (hitRock) PlaySound(mClankSound);
        if (hitRock || travelled > HARPOON_RANGE) harpoon->deactivate();
    }

    // ----- creatures -----
    for (int i = 0; i < mGameState.creatureCount; i++)
    {
        Entity *creature = mGameState.creatures[i];

        creature->update(deltaTime, player, mGameState.map);

        if (!creature->isActive()) continue;

        if (harpoon->isActive() && harpoon->isColliding(creature)) harpoonHit(creature);
        if (player->isColliding(creature)) diverTouched(creature);
    }

    // ----- low oxygen alarm -----
    // the warning blinks: on for half a second, off for half a second
    mAlarmTimer += deltaTime;
    if (mAlarmTimer >= 1.0f) mAlarmTimer = 0.0f;

    mGameState.alarmOn = mGameState.oxygen < LOW_OXYGEN && mAlarmTimer < 0.5f;

    if (mGameState.oxygen < LOW_OXYGEN && !IsSoundPlaying(mAlarmSound))
        PlaySound(mAlarmSound);

    // ----- LOSE: out of air -----
    if (mGameState.oxygen <= 0.0f)
    {
        mGameState.oxygen     = 0.0f;
        mGameState.playerDied = true;
    }

    // ----- WIN: caught enough fish and made it back to the submarine -----
    if (mGameState.fishCaught >= mFishGoal && player->isColliding(mGameState.submarine))
        mGameState.nextSceneID = mNextScene;
}

void Scene::harpoonHit(Entity *creature)
{
    switch (creature->getAIType())
    {
    case WANDERER:
        // a fish: caught!
        creature->deactivate();
        mGameState.fishCaught++;
        mGameState.harpoon->deactivate();
        PlaySound(mCatchSound);
        break;
    case FOLLOWER:
        // a big fish: knocked out for a couple of seconds
        creature->stun();
        mGameState.harpoon->deactivate();
        PlaySound(mClankSound);
        break;
    case FLOATER:
        // a jellyfish: the harpoon just bounces off
        mGameState.harpoon->deactivate();
        PlaySound(mClankSound);
        break;
    default:
        // air bubbles: the harpoon goes straight through
        break;
    }
}

void Scene::diverTouched(Entity *creature)
{
    switch (creature->getAIType())
    {
    case RISER:
        // air bubble: get some oxygen back
        mGameState.oxygen += BUBBLE_OXYGEN;
        if (mGameState.oxygen > MAX_OXYGEN) mGameState.oxygen = MAX_OXYGEN;

        creature->deactivate();
        PlaySound(mBubbleSound);
        break;
    case FOLLOWER:
        // knocked-out big fish can't bite
        if (creature->getAIState() == STUNNED) break;

        if (hurtDiver(creature, BITE_DAMAGE))
        {
            creature->stun(); // it backs off after biting
            PlaySound(mBiteSound);
        }
        break;
    case FLOATER:
        if (hurtDiver(creature, STING_DAMAGE)) PlaySound(mStingSound);
        break;
    default:
        // fish don't hurt you
        break;
    }
}

// returns true if the diver actually got hurt
bool Scene::hurtDiver(Entity *creature, float damage)
{
    // still blinking from the last hit
    if (mGameState.hurtTimer > 0.0f) return false;

    mGameState.oxygen   -= damage;
    mGameState.hurtTimer = HURT_TIME;

    // knock the diver away from whatever hurt them
    Vector2 push = Vector2Subtract(mGameState.player->getPosition(), creature->getPosition());
    if (GetLength(push) > 0.0f) Normalise(&push);

    mGameState.player->setVelocity(Vector2Scale(push, KNOCKBACK_SPEED));

    return true;
}

void Scene::renderDive()
{
    ClearBackground(ColorFromHex(mBGColourHexCode));

    // the water background: one big picture per dive that covers the whole map (drawn at 2x)
    Rectangle textureArea = {
        0.0f, 0.0f,
        static_cast<float>(mBackgroundTexture.width),
        static_cast<float>(mBackgroundTexture.height)
    };
    Rectangle destinationArea = {
        mGameState.map->getLeftBoundary(),
        mGameState.map->getTopBoundary(),
        mBackgroundTexture.width  * SPRITE_SCALE,
        mBackgroundTexture.height * SPRITE_SCALE
    };
    DrawTexturePro(mBackgroundTexture, textureArea, destinationArea, { 0.0f, 0.0f }, 0.0f, WHITE);

    mGameState.map->render();
    mGameState.submarine->render();

    for (int i = 0; i < mGameState.creatureCount; i++)
        mGameState.creatures[i]->render();

    mGameState.harpoon->render();

    // blink after getting hurt: hurtTimer * 10 counts tenths of a second,
    // and on every even tenth we skip drawing the diver
    bool blinkOff = mGameState.hurtTimer > 0.0f &&
                    static_cast<int>(mGameState.hurtTimer * 10.0f) % 2 == 0;

    if (!blinkOff) mGameState.player->render();
}

// drawn after the camera, so it stays still on the screen
void Scene::renderHUD()
{
    // the menu and end screens have no HUD
    if (mGameState.player == nullptr) return;

    // ----- oxygen bar (top left): the fill shrinks as oxygen runs out -----
    Rectangle barArea = {
        0.0f, 0.0f,
        static_cast<float>(mOxygenBarTexture.width),
        static_cast<float>(mOxygenBarTexture.height)
    };
    DrawTexturePro(mOxygenBarTexture, barArea, { 16.0f, 16.0f, barArea.width, barArea.height },
                   { 0.0f, 0.0f }, 0.0f, WHITE);

    float fillWidth = 222.0f * (mGameState.oxygen / MAX_OXYGEN);
    Color fillColour = WHITE;
    if (mGameState.oxygen < LOW_OXYGEN) fillColour = RED;

    Rectangle fillArea = {
        0.0f, 0.0f,
        static_cast<float>(mOxygenFillTexture.width),
        static_cast<float>(mOxygenFillTexture.height)
    };
    DrawTexturePro(mOxygenFillTexture, fillArea, { 79.0f, 36.0f, fillWidth, 17.0f },
                   { 0.0f, 0.0f }, 0.0f, fillColour);

    // ----- fish caught (under the oxygen bar), like "3/5" -----
    // (you can catch extra fish, but the counter stops at the goal)
    int shownFish = mGameState.fishCaught;
    if (shownFish > mFishGoal) shownFish = mFishGoal;

    drawCentred(mFishPanelTexture, { 16.0f + mFishPanelTexture.width / 2.0f, 108.0f });
    drawNumbers(std::to_string(shownFish) + "/" + std::to_string(mFishGoal), { 80.0f, 92.0f });

    // ----- depth meter (top right): 1 tile = 1 metre -----
    float divedDistance = mGameState.player->getPosition().y - mGameState.map->getTopBoundary();
    int   depth         = mStartDepth + static_cast<int>(divedDistance / TILE_SIZE);
    std::string depthText = std::to_string(depth) + "M";

    float panelLeft = mOrigin.x * 2.0f - 16.0f - mDepthPanelTexture.width;
    drawCentred(mDepthPanelTexture, { panelLeft + mDepthPanelTexture.width / 2.0f, 44.0f });
    drawNumbers(depthText, { mOrigin.x * 2.0f - 32.0f - depthText.size() * 28.0f, 28.0f });

    // ----- messages at the bottom of the screen -----
    if (mLevelTime < BANNER_TIME)
        drawCentred(mBannerTexture, { mOrigin.x, mOrigin.y * 2.0f - 80.0f });
    else if (mGameState.fishCaught >= mFishGoal)
        drawCentred(mReturnTexture, { mOrigin.x, mOrigin.y * 2.0f - 80.0f });

    // low oxygen warning at the top (blinks, see updateDive)
    if (mGameState.alarmOn)
        drawCentred(mLowOxygenTexture, { mOrigin.x, 44.0f });
}

void Scene::endDive()
{
    delete mGameState.player;
    mGameState.player = nullptr;
    delete mGameState.harpoon;
    mGameState.harpoon = nullptr;
    delete mGameState.submarine;
    mGameState.submarine = nullptr;
    delete mGameState.map;
    mGameState.map = nullptr;

    for (int i = 0; i < mGameState.creatureCount; i++)
        delete mGameState.creatures[i];
    mGameState.creatureCount = 0;

    UnloadMusicStream(mGameState.bgm);
    mGameState.bgm = {};

    UnloadTexture(mBackgroundTexture);
    UnloadTexture(mBannerTexture);
    UnloadTexture(mReturnTexture);
    UnloadTexture(mLowOxygenTexture);
    UnloadTexture(mOxygenBarTexture);
    UnloadTexture(mOxygenFillTexture);
    UnloadTexture(mDigitsTexture);
    UnloadTexture(mDepthPanelTexture);
    UnloadTexture(mFishPanelTexture);

    UnloadSound(mHarpoonSound);
    UnloadSound(mCatchSound);
    UnloadSound(mBiteSound);
    UnloadSound(mStingSound);
    UnloadSound(mClankSound);
    UnloadSound(mBubbleSound);
    UnloadSound(mAlarmSound);
}
