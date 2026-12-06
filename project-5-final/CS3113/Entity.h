#ifndef ENTITY_H
#define ENTITY_H

#include "Map.h"

enum Direction    { LEFT, UP, RIGHT, DOWN                             };
enum EntityStatus { ACTIVE, INACTIVE                                  };
enum EntityType   { PLAYER, NPC, HARPOON, SUBMARINE, NONE             };
enum AIType       { WANDERER, FOLLOWER, FLOATER, RISER                };
enum AIState      { SWIMMING, IDLE, FOLLOWING, FLEEING, STUNNED       };

// WANDERER = fish       (swims back and forth, flees from the diver)
// FOLLOWER = big fish   (sleeps until the diver is close, then chases)
// FLOATER  = jellyfish  (bobs up and down and pulses in size)
// RISER    = air bubble (floats up from its vent over and over)

class Entity
{
private:
    Vector2 mPosition;
    Vector2 mStartPosition; // where it spawned, the AI stays near here
    Vector2 mMovement;
    Vector2 mVelocity;

    Vector2 mScale;
    Vector2 mBaseScale;     // the jellyfish pulses around this size
    Vector2 mColliderDimensions;

    Texture2D   mTexture;
    TextureType mTextureType;
    Vector2     mSpriteSheetDimensions;

    std::map<Direction, std::vector<int>> mAnimationAtlas;     // frames while moving
    std::map<Direction, std::vector<int>> mIdleAnimationAtlas; // frames while still (only the diver)
    std::vector<int>                      mAnimationIndices;
    Direction                             mDirection;
    int                                   mFrameSpeed;

    int   mCurrentFrameIndex = 0;
    float mAnimationTime     = 0.0f;

    int   mSpeed;
    float mAngle;
    float mTimer = 0.0f; // stun countdown (big fish) or pulse clock (jellyfish)

    bool mIsCollidingTop    = false;
    bool mIsCollidingBottom = false;
    bool mIsCollidingRight  = false;
    bool mIsCollidingLeft   = false;

    EntityStatus mEntityStatus = ACTIVE;
    EntityType   mEntityType;

    AIType  mAIType;
    AIState mAIState;

    void checkCollisionY(Map *map);
    void checkCollisionX(Map *map);

    void resetColliderFlags()
    {
        mIsCollidingTop    = false;
        mIsCollidingBottom = false;
        mIsCollidingRight  = false;
        mIsCollidingLeft   = false;
    }

    void animate(float deltaTime);
    void AIActivate(Entity *target, float deltaTime);
    void AIWander(Entity *target);
    void AIFollow(Entity *target, float deltaTime);
    void AIFloat(float deltaTime);
    void AIRise();
    void patrol();

public:
    static constexpr int   DEFAULT_SIZE        = 250;
    static constexpr int   DEFAULT_SPEED       = 200;
    static constexpr int   DEFAULT_FRAME_SPEED = 14;
    static constexpr float WATER_DRAG          = 4.0f;   // how quickly the diver speeds up / slows down
    static constexpr float PATROL_RANGE        = 160.0f; // how far fish swim away from home
    static constexpr float FLEE_DISTANCE       = 170.0f; // fish get scared inside this distance
    static constexpr float FLEE_SPEED_BOOST    = 1.8f;
    static constexpr float FOLLOW_DISTANCE     = 320.0f; // big fish wake up inside this distance
    static constexpr float GIVE_UP_DISTANCE    = 600.0f; // and give up outside this one
    static constexpr float CHASE_SPEED_BOOST   = 2.5f;
    static constexpr float STUN_TIME           = 2.0f;
    static constexpr float FLOAT_RANGE         = 50.0f;  // how far jellyfish bob up and down
    static constexpr float PULSE_SPEED         = 4.0f;
    static constexpr float PULSE_AMOUNT        = 0.15f;  // jellyfish grow / shrink by 15%
    static constexpr float RISE_DISTANCE       = 140.0f; // how far bubbles rise before starting again

    Entity();
    Entity(
        Vector2     position,
        Vector2     scale,
        const char *textureFilepath,
        EntityType  entityType
    );
    Entity(
        Vector2                               position,
        Vector2                               scale,
        const char                           *textureFilepath,
        TextureType                           textureType,
        Vector2                               spriteSheetDimensions,
        std::map<Direction, std::vector<int>> animationAtlas,
        EntityType                            entityType
    );
    ~Entity();

    void update(float deltaTime, Entity *player, Map *map);
    void render();
    bool isColliding(Entity *other) const;
    void normaliseMovement() { Normalise(&mMovement); }

    void activate()   { mEntityStatus = ACTIVE;   }
    void deactivate() { mEntityStatus = INACTIVE; }
    void displayCollider();

    bool isActive() { return mEntityStatus == ACTIVE; }

    // knocked out for a couple of seconds (big fish only)
    void stun() { mAIState = STUNNED; mTimer = STUN_TIME; }

    // everything in this game is drawn from the side, so only left and
    // right change which way the sprite faces
    void moveUp()    { mMovement.y = -1;                    }
    void moveDown()  { mMovement.y =  1;                    }
    void moveLeft()  { mMovement.x = -1; mDirection = LEFT;  }
    void moveRight() { mMovement.x =  1; mDirection = RIGHT; }

    void resetMovement() { mMovement = { 0.0f, 0.0f }; }

    Vector2     getPosition()              const { return mPosition;              }
    Vector2     getStartPosition()         const { return mStartPosition;         }
    Vector2     getMovement()              const { return mMovement;              }
    Vector2     getVelocity()              const { return mVelocity;              }
    Vector2     getScale()                 const { return mScale;                 }
    Vector2     getColliderDimensions()    const { return mColliderDimensions;    }
    Vector2     getSpriteSheetDimensions() const { return mSpriteSheetDimensions; }
    Texture2D   getTexture()               const { return mTexture;               }
    TextureType getTextureType()           const { return mTextureType;           }
    Direction   getDirection()             const { return mDirection;             }
    int         getFrameSpeed()            const { return mFrameSpeed;            }
    int         getSpeed()                 const { return mSpeed;                 }
    float       getAngle()                 const { return mAngle;                 }
    EntityType  getEntityType()            const { return mEntityType;            }
    AIType      getAIType()                const { return mAIType;                }
    AIState     getAIState()               const { return mAIState;               }

    bool isCollidingTop()    const { return mIsCollidingTop;    }
    bool isCollidingBottom() const { return mIsCollidingBottom; }
    bool isCollidingLeft()   const { return mIsCollidingLeft;   }
    bool isCollidingRight()  const { return mIsCollidingRight;  }

    void setPosition(Vector2 newPosition)
        { mPosition = newPosition;                 }
    void setStartPosition(Vector2 newPosition)
        { mStartPosition = newPosition;            }
    void setMovement(Vector2 newMovement)
        { mMovement = newMovement;                 }
    void setVelocity(Vector2 newVelocity)
        { mVelocity = newVelocity;                 }
    void setScale(Vector2 newScale)
        { mScale = newScale; mBaseScale = newScale; }
    void setColliderDimensions(Vector2 newDimensions)
        { mColliderDimensions = newDimensions;     }
    void setSpeed(int newSpeed)
        { mSpeed = newSpeed;                       }
    void setFrameSpeed(int newSpeed)
        { mFrameSpeed = newSpeed;                  }
    void setAngle(float newAngle)
        { mAngle = newAngle;                       }
    void setAIState(AIState newState)
        { mAIState = newState;                     }
    void setAIType(AIType newType)
        { mAIType = newType;                       }
    void setIdleAnimationAtlas(std::map<Direction, std::vector<int>> idleAtlas)
        { mIdleAnimationAtlas = idleAtlas;         }
    void setDirection(Direction newDirection)
        { mDirection = newDirection;               }
};

#endif // ENTITY_H
