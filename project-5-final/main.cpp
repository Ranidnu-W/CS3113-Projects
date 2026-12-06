/**
* Author: Deyon Wijewardana
* Assignment: Last Breath
* Date due: 12/07/2026, 2:00pm
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include "CS3113/Menu.h"
#include "CS3113/LevelA.h"
#include "CS3113/LevelB.h"
#include "CS3113/LevelC.h"
#include "CS3113/EndScreen.h"
#include "CS3113/ShaderProgram.h"
#include "CS3113/Effects.h"

// Global Constants
constexpr int SCREEN_WIDTH  = 1000,
              SCREEN_HEIGHT = 600,
              FPS           = 120;

constexpr Vector2 ORIGIN = { SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 };

constexpr float FIXED_TIMESTEP = 1.0f / 60.0f,
                FADE_SPEED     = 1.2f;  // fade in takes a bit under a second

// Global Variables
AppStatus gAppStatus       = RUNNING;
float     gPreviousTicks   = 0.0f,
          gTimeAccumulator = 0.0f;

Camera2D gCamera = {};

Scene                     *gCurrentScene   = nullptr;
SceneID                    gCurrentSceneID = NO_SCENE;
SceneID                    gLastDiveID     = LEVEL_A; // for "try again"
std::map<SceneID, Scene *> gLevels         = {};

ShaderProgram gShader;
Vector2       gLightPosition = { 0.0f, 0.0f };

Effects *gEffects  = nullptr;
bool     gWasHurt  = false;
bool     gMuted    = false;

// sounds are global so they don't get cut off when a level unloads
Sound gSelectSound     = {},
      gLevelClearSound = {},
      gOutOfAirSound   = {};

// Function Declarations
void switchToScene(SceneID id);
void initialise();
void processInput();
void update();
void render();
void shutdown();

void switchToScene(SceneID id)
{
    if (gCurrentScene) gCurrentScene->shutdown();

    gCurrentSceneID = id;
    gCurrentScene   = gLevels[id];
    gCurrentScene->initialise();

    // menu and end screens have no player
    if (gCurrentScene->getState().player)
    {
        gCamera.target = gCurrentScene->getState().player->getPosition();
        gLightPosition = gCamera.target;
    }
    else
        gCamera.target = ORIGIN;

    gWasHurt = false;
    gEffects->start(FADE_IN);
}

void initialise()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Last Breath");
    InitAudioDevice();

    gShader.load("shaders/vertex.glsl", "shaders/fragment.glsl");

    gSelectSound     = LoadSound("assets/select.wav");
    gLevelClearSound = LoadSound("assets/level_clear.wav");
    gOutOfAirSound   = LoadSound("assets/out_of_air.wav");

    gLevels[MENU]    = new Menu(ORIGIN, "#0B1A2E");
    gLevels[LEVEL_A] = new LevelA(ORIGIN, "#1E3F66");
    gLevels[LEVEL_B] = new LevelB(ORIGIN, "#16304F");
    gLevels[LEVEL_C] = new LevelC(ORIGIN, "#0B1A2E");
    gLevels[WIN]     = new EndScreen(ORIGIN, "#0B1A2E", "assets/you_win.png",  "assets/back_to_menu.png");
    gLevels[LOSE]    = new EndScreen(ORIGIN, "#1A0B12", "assets/you_lose.png", "assets/try_again.png");

    gEffects = new Effects(SCREEN_WIDTH, SCREEN_HEIGHT);
    gEffects->setEffectSpeed(FADE_SPEED);

    gCamera.offset   = ORIGIN;
    gCamera.rotation = 0.0f;
    gCamera.zoom     = 1.0f;

    switchToScene(MENU);

    SetTargetFPS(FPS);
}

void processInput()
{
    if (IsKeyPressed(KEY_Q) || WindowShouldClose()) gAppStatus = TERMINATED;

    // M mutes / unmutes all music and sound effects
    if (IsKeyPressed(KEY_M))
    {
        gMuted = !gMuted;
        SetMasterVolume(gMuted ? 0.0f : 1.0f);
    }

    // shortcut: jump straight to a dive (handy for playtesting / presenting)
    if      (IsKeyPressed(KEY_ONE))   switchToScene(LEVEL_A);
    else if (IsKeyPressed(KEY_TWO))   switchToScene(LEVEL_B);
    else if (IsKeyPressed(KEY_THREE)) switchToScene(LEVEL_C);

    if (IsKeyPressed(KEY_ENTER))
    {
        if (gCurrentSceneID == MENU)
        {
            PlaySound(gSelectSound);
            switchToScene(LEVEL_A);
        }
        else if (gCurrentSceneID == WIN)
        {
            PlaySound(gSelectSound);
            switchToScene(MENU);
        }
        else if (gCurrentSceneID == LOSE)
        {
            // try the same dive again
            PlaySound(gSelectSound);
            switchToScene(gLastDiveID);
        }
    }

    Entity *player = gCurrentScene->getState().player;
    if (player == nullptr) return;

    player->resetMovement();

    // swim in 8 directions (no gravity, no jumping)
    if      (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))  player->moveLeft();
    else if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) player->moveRight();

    if      (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))    player->moveUp();
    else if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))  player->moveDown();

    if (IsKeyPressed(KEY_SPACE)) gCurrentScene->fireHarpoon();

    // to avoid faster diagonal speed
    if (GetLength(player->getMovement()) > 1.0f) player->normaliseMovement();
}

void update()
{
    // Delta time
    float ticks     = static_cast<float>(GetTime());
    float deltaTime = ticks - gPreviousTicks;
    gPreviousTicks  = ticks;

    // Fixed timestep
    deltaTime += gTimeAccumulator;

    if (deltaTime < FIXED_TIMESTEP)
    {
        gTimeAccumulator = deltaTime;
        return;
    }

    while (deltaTime >= FIXED_TIMESTEP)
    {
        gCurrentScene->update(FIXED_TIMESTEP);
        gEffects->update(FIXED_TIMESTEP);
        deltaTime -= FIXED_TIMESTEP;

        Entity *player = gCurrentScene->getState().player;
        Map    *map    = gCurrentScene->getState().map;

        if (player && map)
        {
            // follow the diver both ways (the levels go down)
            Vector2 cameraTarget = player->getPosition();

            // keep the camera from showing past the edges of the map
            float leftLimit   = map->getLeftBoundary()   + SCREEN_WIDTH  / 2.0f;
            float rightLimit  = map->getRightBoundary()  - SCREEN_WIDTH  / 2.0f;
            float topLimit    = map->getTopBoundary()    + SCREEN_HEIGHT / 2.0f;
            float bottomLimit = map->getBottomBoundary() - SCREEN_HEIGHT / 2.0f;

            if (cameraTarget.x < leftLimit)   cameraTarget.x = leftLimit;
            if (cameraTarget.x > rightLimit)  cameraTarget.x = rightLimit;
            if (cameraTarget.y < topLimit)    cameraTarget.y = topLimit;
            if (cameraTarget.y > bottomLimit) cameraTarget.y = bottomLimit;

            panCamera(&gCamera, &cameraTarget);

            // the shader's light follows the diver
            gLightPosition = player->getPosition();
        }
    }

    gTimeAccumulator = deltaTime;
}

void render()
{
    GameState state = gCurrentScene->getState();

    // our special effect: shake the camera a little after getting hurt
    Vector2 shake  = gEffects->getShakeOffset();
    gCamera.offset = { ORIGIN.x + shake.x, ORIGIN.y + shake.y };

    // the shader tints the screen red while the low oxygen warning blinks
    int lowOxygen = 0;
    if (state.player && state.alarmOn) lowOxygen = 1;

    BeginDrawing();
    BeginMode2D(gCamera);
    gShader.begin();

    gShader.setVector2("lightPosition", gLightPosition);
    gShader.setInt("depthLevel", state.depthLevel);
    gShader.setInt("lowOxygen", lowOxygen);

    gCurrentScene->render();

    gShader.end();
    EndMode2D();

    // HUD and fade go on top, without the camera or the shader
    gCurrentScene->renderHUD();
    gEffects->render();

    EndDrawing();
}

void shutdown()
{
    for (std::pair<const SceneID, Scene *> &entry : gLevels)
        delete entry.second;

    gLevels.clear();

    delete gEffects;
    gEffects = nullptr;

    gShader.unload();

    UnloadSound(gSelectSound);
    UnloadSound(gLevelClearSound);
    UnloadSound(gOutOfAirSound);

    CloseAudioDevice();
    CloseWindow();
}

int main(void)
{
    initialise();

    while (gAppStatus == RUNNING)
    {
        processInput();
        update();

        GameState state = gCurrentScene->getState();

        // start a screen shake the moment the diver gets hurt
        bool isHurt = state.player && state.hurtTimer > 0.0f;
        if (isHurt && !gWasHurt) gEffects->startShake();
        gWasHurt = isHurt;

        if (state.playerDied)
        {
            PlaySound(gOutOfAirSound);
            gLastDiveID = gCurrentSceneID;
            switchToScene(LOSE);
        }
        else if (state.nextSceneID != NO_SCENE)
        {
            PlaySound(gLevelClearSound);
            switchToScene(state.nextSceneID);
        }

        render();
    }

    shutdown();

    return 0;
}
