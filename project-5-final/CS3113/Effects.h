#ifndef EFFECTS_H
#define EFFECTS_H

#include "cs3113.h"

// Based on the Effects class from the week 10 exercise (fade in), plus our
// own new effect: a screen shake when the diver gets hurt.
enum EffectType { NO_EFFECT, FADE_IN };

class Effects
{
private:
    float      mAlpha;
    float      mEffectSpeed;
    float      mScreenWidth;
    float      mScreenHeight;
    EffectType mCurrentEffect;

    float mShakeTimer; // our effect: counts down while the screen shakes

public:
    static constexpr float SOLID          = 1.0f,
                           TRANSPARENT    = 0.0f,
                           DEFAULT_SPEED  = 1.0f,
                           SHAKE_TIME     = 0.35f,  // how long a shake lasts
                           SHAKE_STRENGTH = 10.0f,  // how many pixels it moves
                           SHAKE_SPEED    = 60.0f;  // how fast it wobbles

    Effects(float screenWidth, float screenHeight);

    void start(EffectType effectType);
    void startShake();
    void update(float deltaTime);
    void render();

    Vector2 getShakeOffset() const;

    float      getAlpha()         const { return mAlpha;         }
    EffectType getCurrentEffect() const { return mCurrentEffect; }

    void setEffectSpeed(float effectSpeed) { mEffectSpeed = effectSpeed; }
};

#endif // EFFECTS_H
