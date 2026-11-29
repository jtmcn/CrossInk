#pragma once

#include <cstdint>

class GfxRenderer;

// Passed by value through the loader/reader handoff. Check only between loading
// stages, while the framebuffer is available and before painting page contents.
class BookLoadingFeedback {
  uint32_t startedAt = 0;
  bool pending = false;

 public:
  // Cached X4 Pro opens load the first page 0.6–1.1 s after start (2.0 SD logs);
  // the popup itself costs ~1.8 s, so only show it for genuinely slow opens.
  static constexpr uint32_t DELAY_MS = 2000;

  void start();
  void finish() { pending = false; }
  bool showIfPending(GfxRenderer& renderer);
  void showIndexing(GfxRenderer& renderer);
};
