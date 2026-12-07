#include "findStartposesFromCurrentLevel.hpp"

StartPosesResult findStartposesFromCurrentLevel()
{
  std::vector<float> m_2_1_percentages;
  std::vector<float> m_2_2_percentages;

  auto playLayer = PlayLayer::get();
  if (!playLayer || !playLayer->m_objects)
    return {m_2_1_percentages, m_2_2_percentages};

  const float levelLength = playLayer->m_levelLength;
  const float levelTime = playLayer->timeForPos({levelLength, 0.f}, 0.f, 0.f, true, 0.f);

  for (auto child : CCArrayExt<StartPosObject *>(playLayer->m_objects))
  {
    if (auto startPos = typeinfo_cast<StartPosObject *>(child))
    {
      const float startPosX = startPos->getPositionX();
      const float startPosPercentByPosX = levelLength > 0.f ? (startPosX / levelLength) * 100.f : 0.f;

      const float startPosTime = playLayer->timeForPos({startPosX, 0.f}, 0.f, 0.f, true, 0.f);
      const float startPosPercentByTime = levelTime > 0.f ? (startPosTime / levelTime) * 100.f : 0.f;

      m_2_1_percentages.push_back(startPosPercentByPosX);
      m_2_2_percentages.push_back(startPosPercentByTime);
    }
  }

  std::sort(m_2_1_percentages.begin(), m_2_1_percentages.end());
  std::sort(m_2_2_percentages.begin(), m_2_2_percentages.end());

  return {m_2_1_percentages, m_2_2_percentages};
}
