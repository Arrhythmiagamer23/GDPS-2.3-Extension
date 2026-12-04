#include <Geode/modify/LoadingLayer.hpp>

using namespace geode::prelude;

class $modify(LoadingLayer) {
    bool init(bool a1) {
        auto zipFilePath = Mod::get()->getResourcesDir() / "RandomPortals.zip";
        auto unzipDir = Mod::get()->getResourcesDir() / "RandomPortals";

        (void)geode::utils::file::Unzip::intoDir(zipFilePath, unzipDir);

        std::string unzipDirStr = std::string(unzipDir.string());

        CCFileUtils::get()->addTexturePack(CCTexturePack{
            .m_id = this->getID(),
            .m_paths = { unzipDirStr }
            });

        if (!LoadingLayer::init(a1)) return false;

        auto GM = GameManager::sharedState();

        if (!GM->getUGV("30")) {
            GM->setUGV("30", true);
        }

        return true;
    }
};

