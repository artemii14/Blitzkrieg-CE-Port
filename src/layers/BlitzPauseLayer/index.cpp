#include "./index.hpp"

void BlitzPauseLayer::customSetup()
{
    PauseLayer::customSetup();

    auto playLayer = PlayLayer::get();
    if (!playLayer || !playLayer->m_level)
        return;

    auto level = playLayer->m_level;

    // geode.node-ids places "left-button-menu" inside "main-layer", and other
    // mods (e.g. Eclipse Menu) may rearrange or remove it before/after us.
    if (auto leftMenu = this->getChildByIDRecursive("left-button-menu"))
    {
        if (!leftMenu->getChildByID("blitzkrieg-button"_spr))
        {
            if (auto modCircleLogo = CCSprite::create("logo-circle.png"_spr))
            {
                auto modBtn = CCMenuItemExt::createSpriteExtra(modCircleLogo, [this](auto)
                                                               { onPopup(); });
                if (modBtn)
                {
                    modBtn->setScale(0.8f);
                    modBtn->m_baseScale = modBtn->getScale();
                    modBtn->setID("blitzkrieg-button"_spr);
                    leftMenu->addChild(modBtn);
                    leftMenu->updateLayout();
                }
            }
        }
    }

    // Legacy pause progress IDs first; GD 2.2091 uses a unified progress bar by default.
    auto practiceModeBar = this->getChildByIDRecursive("practice-progress-bar");
    auto practiceModeLabel = this->getChildByIDRecursive("practice-mode-label");
    auto practiceModePercentage = this->getChildByIDRecursive("practice-progress-label");

    if (!practiceModeBar)
        practiceModeBar = this->getChildByIDRecursive("progress-bar");
    if (!practiceModeLabel)
        practiceModeLabel = this->getChildByIDRecursive("mode-label");
    if (!practiceModePercentage)
        practiceModePercentage = this->getChildByIDRecursive("progress-label");

    std::string levelId = level->m_levelID ? geode::utils::numToString(level->m_levelID.value()) : geode::utils::numToString(EditorIDs::getID(level));
    replacePracticeBarWithProgression(levelId, practiceModeBar, practiceModeLabel, practiceModePercentage);
}

void BlitzPauseLayer::onQuit(CCObject *sender)
{
    m_fields->m_listener.destroy();
    PauseLayer::onQuit(sender);
}

void BlitzPauseLayer::onPopup()
{
    auto playLayer = PlayLayer::get();
    if (!playLayer || !playLayer->m_level)
        return;

    if (auto popup = BlitzkriegPopup::create(playLayer->m_level))
        popup->show();
}
