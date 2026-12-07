#include "./index.hpp"

void BlitzEndLevelLayer::customSetup()
{
    EndLevelLayer::customSetup();

    auto hideLayerMenu = this->getChildByIDRecursive("hide-layer-menu");
    if (!hideLayerMenu || hideLayerMenu->getChildByID("blitzkrieg-button"_spr))
        return;

    auto logoSpr = CCSprite::create("logo-circle.png"_spr);
    if (!logoSpr)
        return;

    logoSpr->setOpacity(255 * .5f);
    auto modBtn = CCMenuItemExt::createSpriteExtra(logoSpr, [this](auto)
                                                   { onPopup(); });
    if (!modBtn)
        return;

    modBtn->setScale(0.8f);
    modBtn->m_baseScale = modBtn->getScale();
    modBtn->setID("blitzkrieg-button"_spr);

    m_fields->m_logoSpr = logoSpr;
    m_fields->m_modBtn = modBtn;

    hideLayerMenu->addChild(modBtn);
    hideLayerMenu->updateLayout();
}

void BlitzEndLevelLayer::onPopup()
{
    auto playLayer = m_playLayer ? m_playLayer : PlayLayer::get();
    if (!playLayer || !playLayer->m_level)
        return;

    if (auto popup = BlitzkriegPopup::create(playLayer->m_level))
        popup->show();
}
