#ifndef SNESRECOMP_SUPERFX_STARFOX_RENDER_H
#define SNESRECOMP_SUPERFX_STARFOX_RENDER_H

#include "snes/superfx.h"
#include "superfx_semantic_timing.h"

/* Components of the whole retail RenderObjects semantic provider. These
 * operate only on its private result. They neither select native execution
 * nor publish output; admission and complete timing must succeed first. */
bool superfx_starfox_render_inputs(SuperFxSemanticOutput *out,
                                  SuperFxRenderTimingInputs *inputs);
bool superfx_starfox_clear_bitmap_tail(SuperFxSemanticOutput *out);
bool superfx_starfox_update_particles(SuperFxSemanticOutput *out,
                                    SuperFxParticleTimingCounts *counts);
void superfx_starfox_shadow_pass(SuperFxSemanticOutput *out, bool shadow);
void superfx_starfox_begin_hud(SuperFxSemanticOutput *out);

typedef struct SuperFxStarFoxProgramSpan {
  uint32_t pc24, size;
  uint8_t sha256[32];
} SuperFxStarFoxProgramSpan;

typedef struct SuperFxStarFoxProgram {
  const SuperFxStarFoxProgramSpan *spans;
  uint32_t span_count;
  /* Set only when the supplied spans cover every reachable supported callee.
   * An incomplete declaration cannot enable partial native ownership. */
  bool complete;
} SuperFxStarFoxProgram;

typedef struct SuperFxStarFoxObject {
  uint16_t address, shape, colour_pointer;
  uint16_t selected_shape, base_size, points, faces, service_pc;
  uint8_t data_bank, shift;
  uint8_t flags, rotation[3];
  int16_t x, y, z;
  uint8_t explosion, animation, colour_frame, depth_offset;
  int8_t texture_x, texture_y;
  int16_t world_matrix[9];
  int16_t vanish_x, vanish_y;
  uint16_t depth_colours, depth_thresholds;
  uint16_t particle_unique;
  uint8_t particle_amount, particle_life, particle_kind;
  bool shadow;
} SuperFxStarFoxObject;

/* This title-owned provider handles ordered records/wrapper/admission. The
 * indexed renderer's data-facing whole-object hook consumes its composed
 * record/material/LOD/cull work and must complete the entire
 * selected8456object orCCA8sprite service through its actual return. Text and
 * particle objects retain their separately classified whole-service entry. */
typedef bool SuperFxStarFoxObjectService(
    void *context, SuperFxSemanticOutput *out, SuperFxSemanticTiming *timing,
    SuperFxViewSemanticStage stage, const SuperFxStarFoxObject *object);

typedef enum SuperFxStarFoxDecline {
  kSuperFxStarFoxReady = 0,
  kSuperFxStarFoxNotFreshEntry,
  kSuperFxStarFoxIncompleteProgram,
  kSuperFxStarFoxProgramChanged,
  kSuperFxStarFoxCacheChanged,
  kSuperFxStarFoxVisibleRamDuringJob,
  kSuperFxStarFoxPrivateAllocation,
  kSuperFxStarFoxUnsupportedRecords,
  kSuperFxStarFoxMissingObjectBody,
  kSuperFxStarFoxIncompleteTiming,
  kSuperFxStarFoxSubmitFailed,
  kSuperFxStarFoxDeclineCount,
} SuperFxStarFoxDecline;

typedef struct SuperFxStarFoxProvider {
  const SuperFxStarFoxProgram *program;
  SuperFxStarFoxObjectService *object_service;
  void *context;
  SuperFxStarFoxDecline last_decline;
  uint64_t attempted, submitted, declined[kSuperFxStarFoxDeclineCount];
  uint64_t authoritative_submitted, replay_submitted;
} SuperFxStarFoxProvider;

/* Title program callback, independent of presentation settings/harness.
 * Register through the engine's generic provider seam; publication remains
 * transactional until EVERY selected operation and logical stop is ready. */
void superfx_starfox_render_provider(SuperFx *fx, void *provider);

#endif
