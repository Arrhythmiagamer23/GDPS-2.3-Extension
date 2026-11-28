#include <Geode/Geode.hpp>
#include <Geode/modify/SelectArtLayer.hpp>

using namespace geode::prelude;

class $modify(MySelectArtLayer, SelectArtLayer) {
    struct Fields {
        int m_page = 0;
        int m_maxArt = 0;
        int m_itemsPerPage = 18; // 6 columns x 3 rows (adjust to fit your sprites)
        CCMenu* m_artMenu = nullptr;
        CCMenuItemSpriteExtra* m_prevBtn = nullptr;
        CCMenuItemSpriteExtra* m_nextBtn = nullptr;
        CCLabelBMFont* m_pageLabel = nullptr;
    };

    bool init(SelectArtType type, int index) {
        if (!SelectArtLayer::init(type, index)) {
            return false;
        }

        auto fields = m_fields.self();

        // 1. Set your custom max counts per SelectArtType
        if (type == SelectArtType::Background) {
            fields->m_maxArt = 191;
            fields->m_itemsPerPage = 18; // 6x3 grid
        } else if (type == SelectArtType::Ground) {
            fields->m_maxArt = 42;
            fields->m_itemsPerPage = 15; // 5x3 grid
        } else if (type == SelectArtType::Middleground) {
            fields->m_maxArt = 6;
            fields->m_itemsPerPage = 6;
        } else {
            fields->m_maxArt = 11;
            fields->m_itemsPerPage = 12;
        }

        // Start on the page containing the currently selected art
        int currentArt = std::max(1, m_art);
        fields->m_page = (currentArt - 1) / fields->m_itemsPerPage;

        // 2. Hide or remove the vanilla art buttons so they don't overlap
        // Note: In 2.2091, check the node tree with DevTools to confirm whether
        // the art buttons live in m_buttonMenu or a separate child CCMenu.
        if (m_buttonMenu) {
            for (auto* child : CCArrayExt<CCNode*>(m_buttonMenu->getChildren())) {
                // Keep the close/OK button (usually at the bottom or tagged), hide art icons
                if (child->getPositionY() > 60.f) {
                    child->setVisible(false);
                }
            }
        }

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        // 3. Create our paged art menu
        fields->m_artMenu = CCMenu::create();
        fields->m_artMenu->setPosition(winSize / 2);
        fields->m_artMenu->setID("paged-art-menu"_spr);
        this->addChild(fields->m_artMenu, 10);

        // 4. Create Left / Right navigation arrows
        auto navMenu = CCMenu::create();
        navMenu->setPosition(winSize / 2);
        navMenu->setID("page-nav-menu"_spr);
        this->addChild(navMenu, 11);

        auto prevSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
        fields->m_prevBtn = CCMenuItemSpriteExtra::create(
            prevSpr, this, menu_selector(MySelectArtLayer::onPageLeft)
        );
        fields->m_prevBtn->setPosition({-210.f, 0.f});
        navMenu->addChild(fields->m_prevBtn);

        auto nextSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
        nextSpr->setFlipX(true);
        fields->m_nextBtn = CCMenuItemSpriteExtra::create(
            nextSpr, this, menu_selector(MySelectArtLayer::onPageRight)
        );
        fields->m_nextBtn->setPosition({210.f, 0.f});
        navMenu->addChild(fields->m_nextBtn);

        // Optional page indicator label
        fields->m_pageLabel = CCLabelBMFont::create("", "goldFont.fnt");
        fields->m_pageLabel->setScale(0.55f);
        fields->m_pageLabel->setPosition({winSize.width / 2, winSize.height / 2 + 105.f});
        this->addChild(fields->m_pageLabel, 11);

        this->loadPage(fields->m_page);
        return true;
    }

    void loadPage(int page) {
        auto fields = m_fields.self();
        int totalPages = (fields->m_maxArt + fields->m_itemsPerPage - 1) / fields->m_itemsPerPage;
        fields->m_page = std::clamp(page, 0, std::max(0, totalPages - 1));

        fields->m_artMenu->removeAllChildrenWithCleanup(true);

        int startId = fields->m_page * fields->m_itemsPerPage + 1;
        int endId = std::min(startId + fields->m_itemsPerPage - 1, fields->m_maxArt);

        int cols = (m_type == SelectArtType::Background) ? 6 : 5;
        float spacingX = (m_type == SelectArtType::Background) ? 58.f : 68.f;
        float spacingY = 58.f;

        int idx = 0;
        for (int id = startId; id <= endId; ++id) {
            auto spr = createArtPreview(m_type, id);
            auto btn = CCMenuItemSpriteExtra::create(
                spr, this, menu_selector(MySelectArtLayer::onCustomSelectArt)
            );
            btn->setTag(id);

            int row = idx / cols;
            int col = idx % cols;
            float x = (col - (cols - 1) / 2.0f) * spacingX;
            float y = (1.0f - row) * spacingY; // Centers 3 rows vertically around 0
            btn->setPosition({x, y});

            // Highlight currently selected art
            if (id == m_art) {
                btn->setColor({150, 255, 150});
            }

            fields->m_artMenu->addChild(btn);
            idx++;
        }

        // Update arrow visibility and page text
        fields->m_prevBtn->setVisible(fields->m_page > 0);
        fields->m_nextBtn->setVisible(fields->m_page < totalPages - 1);
        fields->m_pageLabel->setString(
            fmt::format("Page {} / {}", fields->m_page + 1, totalPages).c_str()
        );
    }

    CCNode* createArtPreview(SelectArtType type, int id) {
        // Format sprite names according to your GDPS asset naming convention
        std::string frameName;
        if (type == SelectArtType::Background) {
            frameName = fmt::format("bgIcon_{:02}_001.png", id);
        } else if (type == SelectArtType::Ground) {
            frameName = fmt::format("gIcon_{:02}_001.png", id);
        } else if (type == SelectArtType::Middleground) {
            frameName = fmt::format("mgIcon_{:02}_001.png", id);
        } else {
            frameName = fmt::format("fgIcon_{:02}_001.png", id);
        }

        auto spr = CCSprite::createWithSpriteFrameName(frameName.c_str());
        if (!spr) {
            // Fallback placeholder if a custom icon frame is missing
            spr = CCSprite::createWithSpriteFrameName("GJ_button_04.png");
            auto lbl = CCLabelBMFont::create(std::to_string(id).c_str(), "bigFont.fnt");
            lbl->setScale(0.5f);
            lbl->setPosition(spr->getContentSize() / 2);
            spr->addChild(lbl);
        }
        return spr;
    }

    void onCustomSelectArt(CCObject* sender) {
        int selectedId = sender->getTag();
        m_art = selectedId;

        // Forward to vanilla selection handler if available, or close after updating
        // Note: Calling SelectArtLayer::selectArt(sender) works if the sender tag matches what vanilla expects
        this->selectArt(sender);
        this->loadPage(m_fields->m_page); // Refresh selection highlight
    }

    void onPageLeft(CCObject*) {
        this->loadPage(m_fields->m_page - 1);
    }

    void onPageRight(CCObject*) {
        this->loadPage(m_fields->m_page + 1);
    }
};
