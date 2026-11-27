#include <Geode/Geode.hpp>
#include <Geode/modify/GameManager.hpp>

using namespace geode::prelude;

class $modify(MyGameManager, GameManager) {
    void GameManager::loadBackground(int index)
    {
        int bgID = index;
        if (bgID <= 0) bgID = 1;
        else if (bgID > 127) bgID = 127;
    
        if (bgID != m_loadedBgID)
        {
            if (m_loadedBgID > 0)
            {
                cocos2d::CCString* str = cocos2d::CCString::createWithFormat("game_bg_%02d_001.png", m_loadedBgID);
                cocos2d::CCTextureCache::sharedTextureCache()->removeTextureForKey(str->getCString());
            }
        
            cocos2d::CCString* str = cocos2d::CCString::createWithFormat("game_bg_%02d_001.png", bgID);
            cocos2d::CCTextureCache::sharedTextureCache()->addImage(str->getCString());
            m_loadedBgID = bgID;
        }
    }

    void GameManager::loadBackgroundAsync(int index)
    {
        int bgID = index;
        if (bgID <= 0) bgID = 1;
        else if (bgID > 127) bgID = 127;
    
        if (!m_loadingBG && bgID != m_loadedBgID)
        {
            m_loadingBG = (void*)true;
        
            cocos2d::CCString* str = cocos2d::CCString::createWithFormat("game_bg_%02d_001.png", bgID);
            cocos2d::CCTextureCache::sharedTextureCache()->addImageAsync(
                str->getCString(),
                this,
                cocos2d::callfuncO_selector(GameManager::finishedLoadingBGAsync),
                bgID,
                kCCTexture2DPixelFormat_RGBA8888
            );
        }
    }

    void GameManager::finishedLoadingBGAsync(cocos2d::CCObject* obj)
    {
        m_loadingBG = nullptr;
    
        if (obj && m_gameLayer)
        {
            int tag = obj->getTag();
            m_gameLayer->asyncBGLoaded(tag);
        }
    
        if (m_loadedBgID > 0)
        {
            cocos2d::CCString* str = cocos2d::CCString::createWithFormat("game_bg_%02d_001.png", m_loadedBgID);
            cocos2d::CCTextureCache::sharedTextureCache()->removeTextureForKey(str->getCString());
        }
    
        if (obj)
        {
            m_loadedBgID = obj->getTag();
        }
    }

    void GameManager::loadGround(int index)
    {
        int groundID = index;
        if (groundID <= 0) groundID = 1;
        else if (groundID > 41) groundID = 41;
    
        if (groundID != m_loadedGroundID)
        {
            if (m_loadedGroundID > 0)
            {
                cocos2d::CCString* str = cocos2d::CCString::createWithFormat("groundSquare_%02d_001.png", m_loadedGroundID);
                cocos2d::CCTextureCache::sharedTextureCache()->removeTextureForKey(str->getCString());
            
                if (groundHasSecondaryColor(m_loadedGroundID))
                {
                    cocos2d::CCString* str2 = cocos2d::CCString::createWithFormat("groundSquare_%02d_2_001.png", m_loadedGroundID);
                    cocos2d::CCTextureCache::sharedTextureCache()->removeTextureForKey(str2->getCString());
                }
            }
        
            cocos2d::CCString* str = cocos2d::CCString::createWithFormat("groundSquare_%02d_001.png", groundID);
            cocos2d::CCTextureCache::sharedTextureCache()->addImage(str->getCString());
        
            if (groundHasSecondaryColor(groundID))
            {
                cocos2d::CCString* str2 = cocos2d::CCString::createWithFormat("groundSquare_%02d_2_001.png", groundID);
                cocos2d::CCTextureCache::sharedTextureCache()->addImage(str2->getCString());
            }
        
            m_loadedGroundID = groundID;
        }
    }

    void GameManager::loadFont(int index)
    {
        int fontID = index;
        if (fontID > 72) fontID = 72;
        if (fontID < 0) fontID = 0;
    
        if (fontID != m_loadedFont)
        {
            if (m_loadedFont > 0)
            {
                cocos2d::CCString* str = cocos2d::CCString::createWithFormat("gjFont%02d.png", m_loadedFont);
                cocos2d::CCTextureCache::sharedTextureCache()->removeTextureForKey(str->getCString());
            }
        
            if (fontID > 0)
            {
                cocos2d::CCString* str = cocos2d::CCString::createWithFormat("gjFont%02d.png", fontID);
                cocos2d::CCTextureCache::sharedTextureCache()->addImage(str->getCString());
            }
        
            m_loadedFont = fontID;
        }
    }

    const char* GameManager::getFontFile(int index)
    {
        int fontID = index;
        if (fontID < 0) fontID = 0;
        else if (fontID > 72) fontID = 72;
    
        loadFont(fontID);
    
        if (fontID > 0)
        {
            cocos2d::CCString* str = cocos2d::CCString::createWithFormat("gjFont%02d.fnt", fontID);
            return str->getCString();
        }
    
        return "bigFont.fnt";
    }

    const char* GameManager::getFontTexture(int index)
    {
        int fontID = index;
        if (fontID < 0) fontID = 0;
        else if (fontID > 72) fontID = 72;
    
        loadFont(fontID);
    
        if (fontID > 0)
        {
            cocos2d::CCString* str = cocos2d::CCString::createWithFormat("gjFont%02d.png", fontID);
            return str->getCString();
        }
    
        return "bigFont.png";
    }

    void GameManager::loadMiddleground(int index)
    {
        int mgID = index;
        if (mgID > 6) mgID = 6;
        if (mgID < 0) mgID = 0;
    
        if (m_loadedMG != mgID)
        {
            if (m_loadedMG > 0)
            {
                cocos2d::CCString* str = cocos2d::CCString::createWithFormat("fg_%02d_001.png", m_loadedMG);
                cocos2d::CCTextureCache::sharedTextureCache()->removeTextureForKey(str->getCString());
            
                cocos2d::CCString* str2 = cocos2d::CCString::createWithFormat("fg_%02d_2_001.png", m_loadedMG);
                cocos2d::CCTextureCache::sharedTextureCache()->removeTextureForKey(str2->getCString());
            }
        
            if (mgID > 0)
            {
                cocos2d::CCString* str = cocos2d::CCString::createWithFormat("fg_%02d_001.png", mgID);
                cocos2d::CCTextureCache::sharedTextureCache()->addImage(str->getCString());
            
                cocos2d::CCString* str2 = cocos2d::CCString::createWithFormat("fg_%02d_2_001.png", mgID);
                cocos2d::CCTextureCache::sharedTextureCache()->addImage(str2->getCString());
            }
        
            m_loadedMG = mgID;
        }
    }

    void GameManager::loadMiddlegroundAsync(int index)
    {
        int mgID = index;
        if (mgID <= 0) mgID = 1;
        else if (mgID > 6) mgID = 6;
    
        if (!m_loadingG1 && mgID != m_loadedMG)
        {
            m_finishedLoadingMG1 = false;
            m_finishedLoadingMG2 = false;
            m_loadingG1 = (void*)true;
        
            cocos2d::CCString* str = cocos2d::CCString::createWithFormat("fg_%02d_001.png", mgID);
            cocos2d::CCTextureCache::sharedTextureCache()->addImageAsync(
                str->getCString(),
                this,
                cocos2d::callfuncO_selector(GameManager::finishedLoadingMGAsync1),
                mgID,
                kCCTexture2DPixelFormat_RGBA8888
            );
        
            cocos2d::CCString* str2 = cocos2d::CCString::createWithFormat("fg_%02d_2_001.png", mgID);
            cocos2d::CCTextureCache::sharedTextureCache()->addImageAsync(
                str2->getCString(),
                this,
                cocos2d::callfuncO_selector(GameManager::finishedLoadingMGAsync2),
                mgID,
                kCCTexture2DPixelFormat_RGBA8888
            );
        }
    }

    void GameManager::finishedLoadingMGAsync1(cocos2d::CCObject* obj)
    {
        m_finishedLoadingMG1 = true;
        if (m_finishedLoadingMG2)
        {
            finishedLoadingMGAsync(obj->getTag());
        }
    }

    void GameManager::finishedLoadingMGAsync2(cocos2d::CCObject* obj)
    {
        m_finishedLoadingMG2 = true;
        if (m_finishedLoadingMG1)
        {
            finishedLoadingMGAsync(obj->getTag());
        }
    }

    void GameManager::finishedLoadingMGAsync(int index)
    {
        m_loadingG1 = nullptr;
    
        if (m_gameLayer)
        {
            m_gameLayer->asyncMGLoaded(index);
        }
    
        if (m_loadedMG > 0)
        {
            cocos2d::CCString* str = cocos2d::CCString::createWithFormat("fg_%02d_001.png", m_loadedMG);
            cocos2d::CCTextureCache::sharedTextureCache()->removeTextureForKey(str->getCString());
        
            cocos2d::CCString* str2 = cocos2d::CCString::createWithFormat("fg_%02d_2_001.png", m_loadedMG);
            cocos2d::CCTextureCache::sharedTextureCache()->removeTextureForKey(str2->getCString());
        }
    
        m_loadedMG = index;
    }

    const char* GameManager::getBGTexture(int index)
    {
        int bgID = index;
        if (bgID <= 0) bgID = 1;
        else if (bgID > 127) bgID = 127;
    
        loadBackground(bgID);
        cocos2d::CCString* str = cocos2d::CCString::createWithFormat("game_bg_%02d_001.png", bgID);
        return str->getCString();
    }

    const char* GameManager::getGTexture(int index)
    {
        int groundID = index;
        if (groundID <= 0) groundID = 1;
        else if (groundID > 41) groundID = 41;
    
        loadGround(groundID);
        cocos2d::CCString* str = cocos2d::CCString::createWithFormat("groundSquare_%02d_001.png", groundID);
        return str->getCString();
    }

    const char* GameManager::getMGTexture(int index)
    {
        int mgID = index;
        if (mgID <= 0) mgID = 1;
        else if (mgID > 6) mgID = 6;
    
        loadMiddleground(mgID);
        cocos2d::CCString* str = cocos2d::CCString::createWithFormat("fg_%02d_001.png", mgID);
        return str->getCString();
    }

    void GameManager::loadGroundAsync(int index)
    {
        int groundID = index;
        if (groundID <= 0) groundID = 1;
        else if (groundID > 41) groundID = 41;
    
        if (!m_loadingG && groundID != m_loadedGroundID)
        {
            m_loadingG = (void*)true;
            m_finishedLoadingG1 = false;
            m_finishedLoadingG2 = !groundHasSecondaryColor(groundID);
        
            cocos2d::CCString* str = cocos2d::CCString::createWithFormat("groundSquare_%02d_001.png", groundID);
            cocos2d::CCTextureCache::sharedTextureCache()->addImageAsync(
                str->getCString(),
                this,
                cocos2d::callfuncO_selector(GameManager::finishedLoadingGAsync1),
                groundID,
                kCCTexture2DPixelFormat_RGBA8888
            );
        
            if (groundHasSecondaryColor(groundID))
            {
                cocos2d::CCString* str2 = cocos2d::CCString::createWithFormat("groundSquare_%02d_2_001.png", groundID);
                cocos2d::CCTextureCache::sharedTextureCache()->addImageAsync(
                    str2->getCString(),
                    this,
                    cocos2d::callfuncO_selector(GameManager::finishedLoadingGAsync2),
                    groundID,
                    kCCTexture2DPixelFormat_RGBA8888
                );
            }
        }
    }
};
