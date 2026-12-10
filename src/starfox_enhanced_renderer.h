#ifndef STARFOX_ENHANCED_RENDERER_H
#define STARFOX_ENHANCED_RENDERER_H

#include "common_cpu_infra.h"

RtlEnhancedRenderResult
StarFoxEnhancedRenderFrame(RtlEnhancedRendererFrame *frame);
void StarFoxNativeInitialize(void);
void StarFoxEnhancedPrepareSourceFrame(void);
void StarFoxEnhancedLatchSourceFrame(void);
void StarFoxEnhancedSaveRunaheadHistory(uint64_t master_clock, int frame);
void StarFoxEnhancedRestoreRunaheadHistory(uint64_t master_clock, int frame);
void StarFoxEnhancedResetHistory(void);

#endif
