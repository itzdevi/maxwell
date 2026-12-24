#include "mw_context.h"

#include <mw_core.h>

#include "core/mw_engine_def.h"
#include "core/mw_engine_renderer.h"
#include "ecs/mw_ecs.h"
#include "ecs/mw_mesh_renderer.h"
#include "ecs/mw_transform.h"

#ifdef _WIN32
#define PATH_SEP '\\'
#else
#define PATH_SEP '/'
#endif

void update_mouse_position_data(mw_ctx* ctx) {
  ctx->last_cursor_x = ctx->cursor_x;
  ctx->last_cursor_y = ctx->cursor_y;

  mw_platform_get_cursor_position(ctx->shell, &ctx->cursor_x, &ctx->cursor_y);
}

void chop_executable_name(char* path) {
  char* last_slash = strrchr(path, PATH_SEP);
  if (last_slash != NULL) {
    last_slash[1] = '\0';
  }
}

mw_ctx* mw_engine_create(mw_engine_info info) {
  mw_ctx* ctx = malloc(sizeof(mw_ctx));

  ctx->cursor_x = -1;
  ctx->cursor_y = -1;
  ctx->last_cursor_x = -1;
  ctx->last_cursor_y = -1;

  mw_platform_create_shell(&ctx->shell, (mw_shell_props){.width = info.size[0],
                                                         .height = info.size[1],
                                                         .title = info.title});

  mw_engine_init_ecs(ctx);

  MW_ASSERT(info.exec_relative_assets_path != NULL);
  MW_ASSERT(strlen(info.exec_relative_assets_path) > 0);

  uint32_t pathLength;
  mw_platform_get_executable_path(ctx->shell, &pathLength, NULL);
  char execPath[pathLength];
  mw_platform_get_executable_path(ctx->shell, &pathLength, execPath);
  chop_executable_name(execPath);

  ctx->absolute_assets_path =
      malloc(strlen(execPath) + strlen(info.exec_relative_assets_path));
  strcpy(ctx->absolute_assets_path, execPath);
  strcat(ctx->absolute_assets_path, info.exec_relative_assets_path);

  mw_engine_create_renderer(ctx, info);

  mw_renderer_add_shader(ctx->renderer,
                         "sandbox/assets/shaders/"
                         "vert.spv",
                         MW_VERTEX_SHADER);

  mw_renderer_add_shader(ctx->renderer, "sandbox/assets/shaders/frag.spv",
                         MW_FRAGMENT_SHADER);

  return ctx;
}

void mw_engine_run(mw_ctx* ctx) {
  mw_engine_renderer_finalize(ctx);

  double lastTime = mw_platform_get_time(ctx->shell);
  while (!mw_platform_should_close(ctx->shell)) {
    double currTime = mw_platform_get_time(ctx->shell);
    double dt = currTime - lastTime;
    lastTime = currTime;

    mw_platform_update(ctx->shell);

    update_mouse_position_data(ctx);
    mw_engine_ecs_update(ctx, dt);

    mw_engine_renderer_draw(ctx);
  }
}

void mw_engine_destroy(mw_ctx* ctx) {
  mw_engine_destroy_renderer(ctx);
  mw_platform_destroy_shell(ctx->shell);
  ecs_fini(ctx->ecs);
  free(ctx->absolute_assets_path);
  free(ctx);
}
