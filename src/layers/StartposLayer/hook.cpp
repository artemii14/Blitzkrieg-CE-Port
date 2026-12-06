#include "./index.hpp"
#include <Geode/modify/LevelSearchLayer.hpp>

class $modify(MyLevelSearchLayer, LevelSearchLayer)
{
    bool init(int type)
    {
        if (!LevelSearchLayer::init(type))
            return false;

        auto filterMenu = this->getChildByIDRecursive("other-filter-menu");
        if (!filterMenu || filterMenu->getChildByID("startpos-button"_spr))
            return true;

        auto startposBtnSpr = CircleButtonSprite::createWithSprite("startpos-button.png"_spr);
        if (!startposBtnSpr)
            return true;

        startposBtnSpr->setScale(0.8f);
        auto startposBtn = CCMenuItemSpriteExtra::create(startposBtnSpr, this, menu_selector(MyLevelSearchLayer::onStartposBtn));
        if (!startposBtn)
            return true;

        startposBtn->setID("startpos-button"_spr);
        filterMenu->addChild(startposBtn);
        filterMenu->updateLayout();

        return true;
    }

    void onStartposBtn(CCObject *sender)
    {
        CCDirector::get()->pushScene(CCTransitionFade::create(0.5f, BlitzStartPosLayer::scene()));
    }
};