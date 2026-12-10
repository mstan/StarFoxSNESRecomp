#ifndef SNESRECOMP_SUPERFX_STARFOX_RASTER_H
#define SNESRECOMP_SUPERFX_STARFOX_RASTER_H

#include "superfx_starfox_render.h"

/* Borrowed data from this title's decoded-image cache. The C++ hook consumes
 * assets::Shape/RomImage; this C boundary keeps library types and cache
 * ownership out of the title's C hook bodies. */
typedef struct SuperFxStarFoxRasterAssets {
  const void *shape;
  const void *rom;
} SuperFxStarFoxRasterAssets;

typedef bool SuperFxStarFoxRasterLookup(
    void *context, const SuperFx *core, const SuperFxStarFoxObject *object,
    SuperFxStarFoxRasterAssets *assets);

typedef enum SuperFxStarFoxRasterDecline {
  kSuperFxRasterReady,
  kSuperFxRasterUnsupportedService,
  kSuperFxRasterTargetLayout,
  kSuperFxRasterAssets,
  kSuperFxRasterPointData,
  kSuperFxRasterVisibilityData,
  kSuperFxRasterFaceOutput,
  kSuperFxRasterFaceTiming,
  kSuperFxRasterTexture,
  kSuperFxRasterSmooth,
  kSuperFxRasterExpanded,
  kSuperFxRasterObjectTiming,
  kSuperFxRasterAllocation,
  kSuperFxRasterDeclineCount
} SuperFxStarFoxRasterDecline;

typedef struct SuperFxStarFoxRaster {
  SuperFxStarFoxRasterLookup *lookup;
  void *context;
  SuperFxStarFoxRasterDecline last_decline;
  uint64_t declined[kSuperFxRasterDeclineCount];
} SuperFxStarFoxRaster;

/* Title-owned whole selected object service using the indexed renderer.
 * Unsupported selected services or an incomplete original-operation model
 * decline the WHOLE preparation before engine publication. */
bool superfx_starfox_raster_object(
    void *raster, SuperFxSemanticOutput *out, SuperFxSemanticTiming *timing,
    SuperFxViewSemanticStage stage, const SuperFxStarFoxObject *object);

#endif
