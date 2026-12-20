#include "DefaultButtonSprite.hpp"

using namespace geode::prelude;

DefaultButtonSprite* DefaultButtonSprite::create(std::string const& text, std::string const& font, float width, float height, std::string const& texture) {
    auto ret = new DefaultButtonSprite();

    if (ret && ret->init(text, font, width, height, texture)) {
        ret->autorelease();
        return ret;
    }

    CC_SAFE_DELETE(ret);
    return nullptr;
}

bool DefaultButtonSprite::init(std::string const& text, std::string const& font, float width, float height, std::string const& texture) {
    if (!CCNode::init()) {
        return false;
    }

    this->setContentSize({width, height});

    m_background = NineSlice::create(texture);
    if (!m_background) {
        return false;
    }

    m_background->setContentSize({ width, height });
    m_background->setPosition({width / 2.f, height / 2.f});
    this->addChild(m_background);

    m_label = Label::create(text, font);
    if (!m_label) {
        return false;
    }

    auto labelSize = m_label->getContentSize();

    float scaleX = (width - 12.f) / labelSize.width;
    float scaleY = (height - 4.f) / labelSize.height;

    m_label->setScale(std::min({ 1.f, scaleX, scaleY }));
    m_label->setPosition({ width / 2.f, height / 2.f + 2.f});

    this->addChild(m_label);

    return true;
}