#include <Geode/modify/EndLevelLayer.hpp>

#include "../../popups/BlitzkriegPopup/index.hpp"
#include "../../utils/selectJsonFile.hpp"

using namespace geode::prelude;

class $modify(BlitzEndLevelLayer, EndLevelLayer)
{
    struct Fields
    {
        CCSprite *m_logoSpr = nullptr;
        CCMenuItemSpriteExtra *m_modBtn = nullptr;
    };

private:
    void onPopup();

public:
    void customSetup();

    void onHideLayer(CCObject *sender)
    {
        EndLevelLayer::onHideLayer(sender);
        if (m_fields->m_modBtn)
            m_fields->m_modBtn->setVisible(!m_hidden);
    }
};
