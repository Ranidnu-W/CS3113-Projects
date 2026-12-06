/**
* Author: Deyon Wijewardana
* Assignment: Last Breath
* Date due: 12/07/2026, 2:00pm
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include "Effects.h"

Effects::Effects(float screenWidth, float screenHeight)
    : mAlpha{ TRANSPARENT }, mEffectSpeed{ DEFAULT_SPEED },
      mScreenWidth{ screenWidth }, mScreenHeight{ screenHeight },
      mCurrentEffect{ NO_EFFECT }, mShakeTimer{ 0.0f }
{}

void Effects::start(EffectType effectType)
{
    mCurrentEffect = effectType;

    // a fade in starts fully black and gets see-through
    if (mCurrentEffect == FADE_IN) mAlpha = SOLID;
}

void Effects::startShake()
{
    mShakeTimer = SHAKE_TIME;
}

void Effects::update(float deltaTime)
{
    if (mCurrentEffect == FADE_IN)
    {
        mAlpha -= mEffectSpeed * deltaTime;

        if (mAlpha <= TRANSPARENT)
        {
            mAlpha         = TRANSPARENT;
            mCurrentEffect = NO_EFFECT;
        }
    }

    if (mShakeTimer > 0.0f) mShakeTimer -= deltaTime;
}

// drawn over the whole screen, after everything else
void Effects::render()
{
    if (mCurrentEffect == FADE_IN)
        DrawRectangle(0, 0, mScreenWidth, mScreenHeight, Fade(BLACK, mAlpha));
}

/**
 * Our own effect: how far to nudge the camera this frame. sin() and cos()
 * swing between -1 and 1 really fast, so the screen wobbles back and forth,
 * and the wobble gets smaller as the timer runs out.
 */
Vector2 Effects::getShakeOffset() const
{
    if (mShakeTimer <= 0.0f) return { 0.0f, 0.0f };

    float strength = SHAKE_STRENGTH * (mShakeTimer / SHAKE_TIME);
    float time     = static_cast<float>(GetTime());

    return {
        strength * sin(time * SHAKE_SPEED),
        strength * cos(time * SHAKE_SPEED)
    };
}
