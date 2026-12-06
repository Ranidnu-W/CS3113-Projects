#ifndef SCENE_H
#define SCENE_H

#include "Entity.h"

constexpr int MAX_CREATURES = 40,
              TILESET_COLUMNS = 83; // tileset.png is one long row of tiles

// sizes in the world (the pixel art is drawn at 2x)
constexpr float TILE_SIZE    = 32.0f,
                SPRITE_SCALE = 2.0f;

// oxygen is the diver's timer AND health
constexpr float MAX_OXYGEN    = 100.0f,
                LOW_OXYGEN    = 30.0f,  // alarm + red screen below this
                BUBBLE_OXYGEN = 15.0f,  // air bubbles give this much back
                BITE_DAMAGE   = 20.0f,  // big fish bite
                STING_DAMAGE  = 12.0f;  // jellyfish sting

constexpr float HURT_TIME       = 1.2f,   // can't get hurt again for this long
                KNOCKBACK_SPEED = 450.0f,
                HARPOON_SPEED   = 650.0f,
                HARPOON_RANGE   = 420.0f,
                HARPOON_OFFSET  = 30.0f,  // fired from in front of the diver
                BANNER_TIME     = 4.0f;   // seconds the level name stays up

struct GameState
{
    Entity *player;
    Entity *harpoon;
    Entity *submarine;
    Map    *map;

    // fish, big fish, jellyfish and air bubbles
    Entity *creatures[MAX_CREATURES];
    int     creatureCount;

    Music bgm;

    float oxygen;
    float hurtTimer;  // above 0 right after getting hurt
    int   fishCaught;
    int   depthLevel; // 0 = no lighting (menus), 1-3 = how dark the shader makes it
    bool  alarmOn;    // true while the low oxygen warning is showing (it blinks)

    SceneID nextSceneID;
    bool    playerDied;
};

class Scene
{
protected:
    GameState   mGameState;
    Vector2     mOrigin;
    const char *mBGColourHexCode = "#000000";

    // ----- settings each dive picks in its initialise() -----
    int         mFishGoal    = 5;
    float       mOxygenDrain = 1.0f; // oxygen lost every second
    int         mStartDepth  = 0;    // metres, for the depth meter
    SceneID     mNextScene   = NO_SCENE;
    const char *mBannerFile     = "";
    const char *mBackgroundFile = "";

    // ----- pictures and sounds every dive uses -----
    Texture2D mBackgroundTexture;
    Texture2D mBannerTexture;
    Texture2D mReturnTexture;
    Texture2D mLowOxygenTexture;
    Texture2D mOxygenBarTexture;
    Texture2D mOxygenFillTexture;
    Texture2D mDigitsTexture;
    Texture2D mDepthPanelTexture;
    Texture2D mFishPanelTexture;

    Sound mHarpoonSound;
    Sound mCatchSound;
    Sound mBiteSound;
    Sound mStingSound;
    Sound mClankSound;
    Sound mBubbleSound;
    Sound mAlarmSound;

    float mLevelTime  = 0.0f; // seconds since the dive started
    float mAlarmTimer = 0.0f; // counts 0 -> 1 second over and over, for the blinking

    Vector2 tileToWorld(int col, int row);
    void    drawCentred(Texture2D texture, Vector2 position);
    void    drawNumbers(std::string text, Vector2 position);

    // shared dive code (LevelA, LevelB and LevelC all use these)
    void startDive(unsigned int *levelData, int width, int height, const char *musicFilepath);
    void addDiver(int col, int row);
    void addSubmarine(int col, int row);
    void addFish(int col, int row);
    void addDartFish(int col, int row);
    void addBigFish(int col, int row);
    void addJellyfish(int col, int row);
    void addBubble(int col, int row);
    void addCreature(Entity *creature);
    void updateDive(float deltaTime);
    void harpoonHit(Entity *creature);
    void diverTouched(Entity *creature);
    bool hurtDiver(Entity *creature, float damage);
    void renderDive();
    void endDive();

public:
    Scene();
    Scene(Vector2 origin, const char *bgHexCode);
    virtual ~Scene() {}

    virtual void initialise() = 0;
    virtual void update(float deltaTime) = 0;
    virtual void render() = 0;
    virtual void shutdown() = 0;

    void fireHarpoon();
    void renderHUD();

    GameState   getState()           const { return mGameState;        }
    Vector2     getOrigin()          const { return mOrigin;           }
    const char *getBGColourHexCode() const { return mBGColourHexCode; }
};

#endif // SCENE_H
