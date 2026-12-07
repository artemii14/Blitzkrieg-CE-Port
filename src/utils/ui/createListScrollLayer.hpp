#pragma once

#include <Geode/Geode.hpp>
#include <algorithm>

/// Geode v6's ScrollLayer sets anchorPoint {0.5, 0.5} with
/// ignoreAnchorPointForPosition(false), whereas Geode v5 positioned it from
/// its bottom-left corner. Creating a list through this helper keeps the
/// bottom-left positioning contract, gives m_contentLayer the exact viewport
/// width (setContentSize on ScrollLayer itself does not resize m_contentLayer),
/// and prevents ColumnLayout from squeezing rows horizontally.
inline geode::ScrollLayer *createListScrollLayer(
    cocos2d::CCSize const &viewport,
    cocos2d::CCPoint const &bottomLeft)
{
  const cocos2d::CCSize safeSize{
      std::max(1.f, viewport.width),
      std::max(1.f, viewport.height),
  };

  auto *scroll = geode::ScrollLayer::create(safeSize);
  if (!scroll)
    return nullptr;

  scroll->setContentSize(safeSize);
  scroll->ignoreAnchorPointForPosition(false);
  scroll->setAnchorPoint({0.f, 0.f});
  scroll->setPosition(bottomLeft);

  if (scroll->m_contentLayer)
  {
    scroll->m_contentLayer->ignoreAnchorPointForPosition(false);
    scroll->m_contentLayer->setAnchorPoint({0.f, 0.f});
    scroll->m_contentLayer->setContentSize(safeSize);
  }

  return scroll;
}
