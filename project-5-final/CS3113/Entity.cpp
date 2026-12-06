/**
* Author: Deyon Wijewardana
* Assignment: Last Breath
* Date due: 12/07/2026, 2:00pm
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include "Entity.h"

Entity::Entity() :
    mPosition{ 0.0f, 0.0f }, mStartPosition{ 0.0f, 0.0f },
    mMovement{ 0.0f, 0.0f }, mVelocity{ 0.0f, 0.0f },
    mScale{ DEFAULT_SIZE, DEFAULT_SIZE }, mBaseScale{ DEFAULT_SIZE, DEFAULT_SIZE },
    mColliderDimensions{ DEFAULT_SIZE, DEFAULT_SIZE },
    mTexture{}, mTextureType{ SINGLE }, mSpriteSheetDimensions{},
    mAnimationAtlas{}, mIdleAnimationAtlas{}, mAnimationIndices{},
    mDirection{ RIGHT }, mFrameSpeed{ 0 }, mSpeed{ DEFAULT_SPEED },
    mAngle{ 0.0f }, mEntityType{ NONE }, mAIType{ WANDERER }, mAIState{ IDLE } {}

Entity::Entity(
    Vector2     position,
    Vector2     scale,
    const char *textureFilepath,
    EntityType  entityType
) :
    mPosition{ position }, mStartPosition{ position },
    mMovement{ 0.0f, 0.0f }, mVelocity{ 0.0f, 0.0f },
    mScale{ scale }, mBaseScale{ scale }, mColliderDimensions{ scale },
    mTexture{ LoadTexture(textureFilepath) }, mTextureType{ SINGLE },
    mSpriteSheetDimensions{}, mAnimationAtlas{}, mIdleAnimationAtlas{},
    mAnimationIndices{}, mDirection{ RIGHT }, mFrameSpeed{ 0 },
    mSpeed{ DEFAULT_SPEED }, mAngle{ 0.0f }, mEntityType{ entityType },
    mAIType{ WANDERER }, mAIState{ IDLE } {}

Entity::Entity(
    Vector2                               position,
    Vector2                               scale,
    const char                           *textureFilepath,
    TextureType                           textureType,
    Vector2                               spriteSheetDimensions,
    std::map<Direction, std::vector<int>> animationAtlas,
    EntityType                            entityType
) :
    mPosition{ position }, mStartPosition{ position },
    mMovement{ 0.0f, 0.0f }, mVelocity{ 0.0f, 0.0f },
    mScale{ scale }, mBaseScale{ scale }, mColliderDimensions{ scale },
    mTexture{ LoadTexture(textureFilepath) }, mTextureType{ textureType },
    mSpriteSheetDimensions{ spriteSheetDimensions },
    mAnimationAtlas{ animationAtlas }, mIdleAnimationAtlas{},
    mAnimationIndices{ animationAtlas.at(RIGHT) }, mDirection{ RIGHT },
    mFrameSpeed{ DEFAULT_FRAME_SPEED }, mSpeed{ DEFAULT_SPEED },
    mAngle{ 0.0f }, mEntityType{ entityType }, mAIType{ WANDERER },
    mAIState{ IDLE } {}

Entity::~Entity() { UnloadTexture(mTexture); }

void Entity::checkCollisionY(Map *map)
{
    if (map == nullptr) return;

    Vector2 topCentreProbe = {
        mPosition.x, mPosition.y - (mColliderDimensions.y / 2.0f)
    };
    Vector2 topLeftProbe = {
        mPosition.x - (mColliderDimensions.x / 2.0f),
        mPosition.y - (mColliderDimensions.y / 2.0f)
    };
    Vector2 topRightProbe = {
        mPosition.x + (mColliderDimensions.x / 2.0f),
        mPosition.y - (mColliderDimensions.y / 2.0f)
    };

    Vector2 bottomCentreProbe = {
        mPosition.x, mPosition.y + (mColliderDimensions.y / 2.0f)
    };
    Vector2 bottomLeftProbe = {
        mPosition.x - (mColliderDimensions.x / 2.0f),
        mPosition.y + (mColliderDimensions.y / 2.0f)
    };
    Vector2 bottomRightProbe = {
        mPosition.x + (mColliderDimensions.x / 2.0f),
        mPosition.y + (mColliderDimensions.y / 2.0f)
    };

    float xOverlap = 0.0f;
    float yOverlap = 0.0f;

    // COLLISION ABOVE (swimming up into rock)
    if ((map->isSolidTileAt(topCentreProbe, &xOverlap, &yOverlap) ||
         map->isSolidTileAt(topLeftProbe, &xOverlap, &yOverlap) ||
         map->isSolidTileAt(topRightProbe, &xOverlap, &yOverlap)) &&
        mVelocity.y < 0.0f)
    {
        mPosition.y     += yOverlap; // push down
        mVelocity.y      = 0.0f;
        mIsCollidingTop  = true;
    }

    // COLLISION BELOW (swimming down into rock)
    if ((map->isSolidTileAt(bottomCentreProbe, &xOverlap, &yOverlap) ||
         map->isSolidTileAt(bottomLeftProbe, &xOverlap, &yOverlap) ||
         map->isSolidTileAt(bottomRightProbe, &xOverlap, &yOverlap)) &&
        mVelocity.y > 0.0f)
    {
        mPosition.y        -= yOverlap; // push up
        mVelocity.y         = 0.0f;
        mIsCollidingBottom  = true;
    }
}

void Entity::checkCollisionX(Map *map)
{
    if (map == nullptr) return;

    Vector2 leftCentreProbe = {
        mPosition.x - (mColliderDimensions.x / 2.0f), mPosition.y
    };
    Vector2 leftTopProbe = {
        mPosition.x - (mColliderDimensions.x / 2.0f),
        mPosition.y - (mColliderDimensions.y / 2.0f)
    };
    Vector2 leftBottomProbe = {
        mPosition.x - (mColliderDimensions.x / 2.0f),
        mPosition.y + (mColliderDimensions.y / 2.0f)
    };

    Vector2 rightCentreProbe = {
        mPosition.x + (mColliderDimensions.x / 2.0f), mPosition.y
    };
    Vector2 rightTopProbe = {
        mPosition.x + (mColliderDimensions.x / 2.0f),
        mPosition.y - (mColliderDimensions.y / 2.0f)
    };
    Vector2 rightBottomProbe = {
        mPosition.x + (mColliderDimensions.x / 2.0f),
        mPosition.y + (mColliderDimensions.y / 2.0f)
    };

    float xOverlap = 0.0f;
    float yOverlap = 0.0f;

    // COLLISION ON RIGHT (moving right)
    if ((map->isSolidTileAt(rightCentreProbe, &xOverlap, &yOverlap) ||
         map->isSolidTileAt(rightTopProbe, &xOverlap, &yOverlap) ||
         map->isSolidTileAt(rightBottomProbe, &xOverlap, &yOverlap)) &&
        mVelocity.x > 0.0f && yOverlap >= 0.5f)
    {
        mPosition.x       -= xOverlap * 1.01f; // push left
        mVelocity.x        = 0.0f;
        mIsCollidingRight  = true;
    }

    // COLLISION ON LEFT (moving left)
    if ((map->isSolidTileAt(leftCentreProbe, &xOverlap, &yOverlap) ||
         map->isSolidTileAt(leftTopProbe, &xOverlap, &yOverlap) ||
         map->isSolidTileAt(leftBottomProbe, &xOverlap, &yOverlap)) &&
        mVelocity.x < 0.0f && yOverlap >= 0.5f)
    {
        mPosition.x      += xOverlap * 1.01f; // push right
        mVelocity.x       = 0.0f;
        mIsCollidingLeft  = true;
    }
}

/**
 * Checks if two entities are colliding based on their positions and collider
 * dimensions.
 *
 * @param other represents another Entity with which you want to check for
 * collision. It is a pointer to the Entity class.
 *
 * @return returns `true` if the two entities are colliding based on their
 * positions and collider dimensions, and `false` otherwise.
 */
bool Entity::isColliding(Entity *other) const
{
    if (!other->isActive() || other == this) return false;

    float xDistance = fabs(mPosition.x - other->getPosition().x) -
        ((mColliderDimensions.x + other->getColliderDimensions().x) / 2.0f);
    float yDistance = fabs(mPosition.y - other->getPosition().y) -
        ((mColliderDimensions.y + other->getColliderDimensions().y) / 2.0f);

    return xDistance < 0.0f && yDistance < 0.0f;
}

/**
 * Updates the current frame index of an entity's animation based on the
 * elapsed time and frame speed.
 *
 * @param deltaTime represents the time elapsed since the last frame update.
 */
void Entity::animate(float deltaTime)
{
    // the diver has a different set of frames for floating still
    if (GetLength(mMovement) == 0.0f && !mIdleAnimationAtlas.empty())
        mAnimationIndices = mIdleAnimationAtlas.at(mDirection);
    else
        mAnimationIndices = mAnimationAtlas.at(mDirection);

    mAnimationTime += deltaTime;
    float secondsPerFrame = 1.0f / mFrameSpeed;

    if (mAnimationTime >= secondsPerFrame)
    {
        mAnimationTime = 0.0f;
        mCurrentFrameIndex++;
    }

    // swim and idle have a different number of frames, so keep the index
    // inside whichever list we're using right now
    mCurrentFrameIndex %= mAnimationIndices.size();
}

void Entity::displayCollider()
{
    // draw the collision box
    Rectangle colliderBox = {
        mPosition.x - mColliderDimensions.x / 2.0f,
        mPosition.y - mColliderDimensions.y / 2.0f,
        mColliderDimensions.x,
        mColliderDimensions.y
    };

    DrawRectangleLines(
        colliderBox.x,      // Top-left X
        colliderBox.y,      // Top-left Y
        colliderBox.width,  // Width
        colliderBox.height, // Height
        GREEN               // Color
    );
}

void Entity::patrol()
{
    // swim back and forth, turning around at rocks or when too far from home
    mMovement.y = 0.0f;

    if (mDirection == LEFT)
    {
        if (mIsCollidingLeft || mPosition.x < mStartPosition.x - PATROL_RANGE)
            moveRight();
        else
            moveLeft();
    }
    else
    {
        if (mIsCollidingRight || mPosition.x > mStartPosition.x + PATROL_RANGE)
            moveLeft();
        else
            moveRight();
    }
}

void Entity::AIWander(Entity *target)
{
    // fish get scared when the diver comes close
    if (Vector2Distance(mPosition, target->getPosition()) < FLEE_DISTANCE)
        mAIState = FLEEING;
    else
        mAIState = SWIMMING;

    switch (mAIState)
    {
    case FLEEING:
        // swim the opposite way from the diver
        if (target->getPosition().x < mPosition.x) moveRight();
        else                                       moveLeft();
        break;
    case SWIMMING:
        patrol();
        break;
    default:
        break;
    }
}

void Entity::AIFollow(Entity *target, float deltaTime)
{
    float distanceToDiver = Vector2Distance(mPosition, target->getPosition());

    switch (mAIState)
    {
    case IDLE:
        // lazily swim back and forth until the diver gets close
        mAngle = 0.0f;
        patrol();

        if (distanceToDiver < FOLLOW_DISTANCE) mAIState = FOLLOWING;
        break;
    case FOLLOWING:
        // swim straight at the diver (any direction, we're underwater)
        mMovement = Vector2Subtract(target->getPosition(), mPosition);
        if (GetLength(mMovement) > 0.0f) Normalise(&mMovement);

        if (mMovement.x < 0.0f) mDirection = LEFT;
        else                    mDirection = RIGHT;

        if (distanceToDiver > GIVE_UP_DISTANCE) mAIState = IDLE;
        break;
    case STUNNED:
        // knocked out: stop and flip upside down until the timer runs out
        mMovement = { 0.0f, 0.0f };
        mAngle    = 180.0f;
        mTimer   -= deltaTime;

        if (mTimer <= 0.0f) mAIState = IDLE;
        break;
    default:
        break;
    }
}

void Entity::AIFloat(float deltaTime)
{
    // bob up and down around where it started
    if (mPosition.y > mStartPosition.y + FLOAT_RANGE || mIsCollidingBottom)
        moveUp();
    else if (mPosition.y < mStartPosition.y - FLOAT_RANGE || mIsCollidingTop)
        moveDown();

    // pulse: sin() goes between -1 and 1, so the size goes from 85% to 115%
    mTimer += deltaTime;
    float pulse = 1.0f + PULSE_AMOUNT * sin(mTimer * PULSE_SPEED);
    mScale = { mBaseScale.x * pulse, mBaseScale.y * pulse };
}

void Entity::AIRise()
{
    // air bubbles float up from their vent, then start again from the vent
    moveUp();

    if (mIsCollidingTop || mPosition.y < mStartPosition.y - RISE_DISTANCE)
        mPosition = mStartPosition;
}

void Entity::AIActivate(Entity *target, float deltaTime)
{
    switch (mAIType)
    {
    case WANDERER:
        AIWander(target);
        break;
    case FOLLOWER:
        AIFollow(target, deltaTime);
        break;
    case FLOATER:
        AIFloat(deltaTime);
        break;
    case RISER:
        AIRise();
        break;
    default:
        break;
    }
}

void Entity::update(float deltaTime, Entity *player, Map *map)
{
    if (mEntityStatus == INACTIVE) return;

    if (mEntityType == NPC) AIActivate(player, deltaTime);

    resetColliderFlags();

    if (mEntityType == PLAYER)
    {
        // water drag: every frame the velocity moves a bit closer to the speed
        // the diver wants, so they speed up and slow down smoothly (no gravity)
        Vector2 targetVelocity = { mMovement.x * mSpeed, mMovement.y * mSpeed };

        mVelocity.x += (targetVelocity.x - mVelocity.x) * WATER_DRAG * deltaTime;
        mVelocity.y += (targetVelocity.y - mVelocity.y) * WATER_DRAG * deltaTime;
    }
    else
    {
        float speed = mSpeed;

        if (mAIState == FLEEING)   speed *= FLEE_SPEED_BOOST;  // scared fish
        if (mAIState == FOLLOWING) speed *= CHASE_SPEED_BOOST; // hunting big fish

        mVelocity.x = mMovement.x * speed;
        mVelocity.y = mMovement.y * speed;
    }

    mPosition.y += mVelocity.y * deltaTime;
    checkCollisionY(map);

    mPosition.x += mVelocity.x * deltaTime;
    checkCollisionX(map);

    if (mTextureType == ATLAS) animate(deltaTime);
}

void Entity::render()
{
    if (mEntityStatus == INACTIVE) return;

    Rectangle textureArea;

    switch (mTextureType)
    {
    case SINGLE:
        // Whole texture (UV coordinates)
        textureArea = {
            // top-left corner
            0.0f, 0.0f,

            // bottom-right corner (of texture)
            static_cast<float>(mTexture.width),
            static_cast<float>(mTexture.height)
        };
        break;
    case ATLAS:
        textureArea = getUVRectangle(
            &mTexture,
            mAnimationIndices[mCurrentFrameIndex],
            mSpriteSheetDimensions.x,
            mSpriteSheetDimensions.y
        );
        break;
    default:
        break;
    }

    // Destination rectangle – centred on mPosition
    Rectangle destinationArea = {
        mPosition.x,
        mPosition.y,
        static_cast<float>(mScale.x),
        static_cast<float>(mScale.y)
    };

    // Origin inside the source texture (centre of the texture)
    Vector2 originOffset = {
        static_cast<float>(mScale.x) / 2.0f,
        static_cast<float>(mScale.y) / 2.0f
    };

    // Render the texture on screen
    DrawTexturePro(
        mTexture,
        textureArea, destinationArea, originOffset,
        mAngle, WHITE
    );

    // displayCollider();
}
