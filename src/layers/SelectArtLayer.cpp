#include "Layers/SelectArtLayer.h"
#include "Delegates/SelectArtDelegate.h"
#include "Sprites/ButtonSprite.h"
#include "Cocos/CCMenuItemSpriteExtra.h"
#include "Editor/ObjectToolbox.h"
#include "Editor/EditorUI.h"

bool SelectArtLayer::init(SelectArtType type, int index) {
    if (!cocos2d::CCLayerColor::initWithColor(ccc4(0, 0, 0, 150))) {
        return false;
    }

    FLAlertLayer::incrementForcePrio();

    m_type = type;
    if (index != -1) {
        m_art = index;
    }

    int maxArt;
    if (type == SelectArtType::Background) {
        type = SelectArtType::Ground;
        if (m_art <= 0) {
            m_art = 1;
        }
        maxArt = 127;
    } else if (type == SelectArtType::Ground) {
        if (m_art <= 0) {
            m_art = 1;
        }
        maxArt = 41;
    } else {
        bool isMiddle = (type == SelectArtType::Middleground);
        type = SelectArtType::Background;
        if (isMiddle) {
            maxArt = 6;
        } else {
            maxArt = 6;
        }
    }
}
