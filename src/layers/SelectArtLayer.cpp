#include <Geode/Geode.hpp>
#include <Geode/modify/SelectArtLayer.hpp>

using namespace geode::prelude;

class $modify(MySelectArtLayer, SelectArtLayer) {
    bool init(SelectArtType type, int index) {
        if (!SelectArtLayer::init(type, index)) {
            return false;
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
                maxArt = 11;
            }
        }
    }
};
