#pragma once

#include <Geode/Geode.hpp>
class DefaultButtonSprite : public cocos2d::CCNode {
protected:
    geode::Ref<geode::NineSlice> m_background;
    geode::Ref<geode::Label> m_label;

    bool init(
        std::string const& text,
        std::string const& font,
        float width,
        float height,
        std::string const& texture
    );

public:
    static DefaultButtonSprite* create(
        std::string const& text,
        std::string const& font,
        float width,
        float height,
        std::string const& texture
    );
};