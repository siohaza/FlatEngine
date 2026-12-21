#pragma once
#include "nodebase.h"

class PurblePlaceMovie;
class MenuScene
{
  public:
    MenuScene();
    ~MenuScene();
    bool Load();
    NodeBase root;
    NodeSprite* background;
    NodeSprite* foreground;
    NodeBase cloudsContainer;
    PurblePlaceMovie* clouds;
    NodeButton* buttons[4];

  private:
    void ReleaseCloudSprites(unsigned int first);
    MenuScene(const MenuScene&);
    MenuScene& operator=(const MenuScene&);
};
