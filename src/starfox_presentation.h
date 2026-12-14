#ifndef STARFOX_PRESENTATION_H
#define STARFOX_PRESENTATION_H
#include "common_cpu_infra.h"
struct Ppu;
#ifdef __cplusplus
extern "C" {
#endif
void StarFoxPresentationCaptureLine(int line);
const struct Ppu *StarFoxPresentationPpu(void);
const uint8_t *StarFoxPresentationPublishedBg1(void);
unsigned StarFoxPresentationBrightness(int line);
int16_t StarFoxPresentationBg2ScrollX(int line);
void StarFoxPresentationRememberStock(void);
bool StarFoxPresentationIsWideWorld(bool source_current, bool controls,
                                    bool flight_scene);
/* BG1..BG4=0..3, math-enabled OBJ palettes=4, backdrop=5, other OBJ=6.
 * Returns false for a masked layer; pixels are BGRA before brightness.
 * x is a column of the native picture, `width` columns wide, which replaces
 * the original Super FX viewport; at 256 its side guards follow the nearest
 * viewport column. */
bool StarFoxPresentationApplyPixelEffects(uint8_t pixel[4], int x, int y,
                                         int width, unsigned layer);
/* The same effects for a pixel of the stock 256-column picture: x is the
 * hardware column, so its black side guards keep their own window state. */
bool StarFoxPresentationApplyStockPixelEffects(uint8_t pixel[4], int x, int y,
                                              unsigned layer);
void StarFoxPresentationApplyWorldEffects(uint8_t *pixels, size_t pitch,
                                         int width, int height);
void StarFoxPresentationApplyBrightness(const RtlEnhancedRendererFrame *frame,
                                       int stock_center);
#ifdef __cplusplus
}
#endif
#endif
