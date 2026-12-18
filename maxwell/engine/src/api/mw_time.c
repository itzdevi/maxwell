#include "api/mw_time.h"

#include <flecs.h>

#include "core/mw_engine_def.h"

mw_time mw_get_time(mw_ctx* ctx) {
  return (mw_time){.time = mw_platform_get_time(ctx->shell),
                   .delta_time = ecs_get_world_info(ctx->ecs)->delta_time};
}

mw_time mw_get_time_it(mw_iter* it) {
  return (mw_time){
      .time = mw_platform_get_time(((mw_ctx*)ecs_get_ctx(it->world))->shell),
      .delta_time = it->delta_time};
}