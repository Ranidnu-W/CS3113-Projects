#ifndef MENU_H
#define MENU_H

#include "Scene.h"

class Menu : public Scene
{
private:
    // all the text is drawn as images
    Texture2D mBackgroundImage;
    Texture2D mTitleTexture;
    Texture2D mInstructionsTexture;
    Texture2D mPromptTexture;

public:
    Menu();
    Menu(Vector2 origin, const char *bgHexCode);
    ~Menu();

    void initialise() override;
    void update(float deltaTime) override;
    void render() override;
    void shutdown() override;
};

#endif // MENU_H
