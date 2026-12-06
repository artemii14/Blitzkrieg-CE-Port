#include "./index.hpp"

bool BlitzLevelInfoLayer::init(GJGameLevel *level, bool challenge)
{
    if (!LevelInfoLayer::init(level, challenge))
        return false;

    if (!level)
        return true;

    auto practiceModeBar = this->getChildByIDRecursive("practice-mode-bar");
    auto practiceModeLabel = this->getChildByIDRecursive("practice-mode-label");
    auto practiceModePercentage = this->getChildByIDRecursive("practice-mode-percentage");

    if (auto menu = this->getChildByIDRecursive("left-side-menu"))
    {
        if (!menu->getChildByID("startpos-btn"_spr))
        {
            auto startPosSprite = CircleButtonSprite::createWithSprite("startpos-button.png"_spr);
            if (startPosSprite)
            {
                auto startposBtn = CCMenuItemSpriteExtra::create(
                    startPosSprite, this, menu_selector(BlitzLevelInfoLayer::onOpenStartPos));
                if (startposBtn)
                {
                    startposBtn->setID("startpos-btn"_spr);
                    startPosSprite->setVisible(false);
                    startposBtn->setVisible(false);

                    m_fields->m_startPosSprite = startPosSprite;
                    m_fields->m_startposBtn = startposBtn;

                    menu->addChild(startposBtn);
                    menu->updateLayout();
                }
            }
        }
    }

    std::string levelId = level->m_levelID ? utils::numToString(level->m_levelID.value()) : utils::numToString(EditorIDs::getID(level));
    replacePracticeBarWithProgression(levelId, practiceModeBar, practiceModeLabel, practiceModePercentage);
    loadStartPosLevel();

    return true;
}

void BlitzLevelInfoLayer::loadStartPosLevel()
{
    if (!m_level)
        return;

    auto levelId = m_level->m_levelID;
    std::string reqUrl = fmt::format("{}/levels/originalId:{}", API_URL, levelId.value());

    m_fields->m_listener.spawn(web::WebRequest().get(reqUrl),
                               [this](web::WebResponse value)
                               {
                                   if (!value.ok())
                                   {
                                       log::warn("Error while loading levels: {}", value.errorMessage());
                                       return;
                                   }

                                   auto data = value.json();
                                   if (data.isErr())
                                   {
                                       log::warn("Invalid startpos level JSON: {}", data.unwrapErr());
                                       return;
                                   }

                                   auto res = data.unwrap().as<StartPosLevel>();
                                   if (res.isErr())
                                   {
                                       log::warn("Parse error: {}", res.unwrapErr());
                                       return;
                                   }

                                   auto resUnwraped = res.unwrap();
                                   if (resUnwraped.originalId > 0)
                                   {
                                       delete m_fields->m_startposLevel;
                                       m_fields->m_startposLevel = new StartPosLevel(resUnwraped);

                                       if (m_fields->m_startPosSprite)
                                           m_fields->m_startPosSprite->setVisible(true);
                                       if (m_fields->m_startposBtn)
                                           m_fields->m_startposBtn->setVisible(true);

                                       if (auto menu = this->getChildByIDRecursive("left-side-menu"))
                                           menu->updateLayout();
                                   }
                               });
}

void BlitzLevelInfoLayer::onOpenStartPos(CCObject *sender)
{
    if (!m_fields->m_startposLevel || m_fields->m_startposLevel->levelId <= 0)
        return;

    auto levelBrowserLayer = LevelBrowserLayer::create(GJSearchObject::create(
        SearchType::Search,
        fmt::format("{}", m_fields->m_startposLevel->levelId)));
    if (!levelBrowserLayer)
        return;

    auto scene = CCScene::create();
    scene->addChild(levelBrowserLayer);
    CCDirector::sharedDirector()->pushScene(CCTransitionFade::create(.5f, scene));
}
