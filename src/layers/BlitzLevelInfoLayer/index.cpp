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

    std::string levelId = level->m_levelID ? utils::numToString(level->m_levelID.value()) : utils::numToString(EditorIDs::getID(level));
    replacePracticeBarWithProgression(levelId, practiceModeBar, practiceModeLabel, practiceModePercentage);

    return true;
}
