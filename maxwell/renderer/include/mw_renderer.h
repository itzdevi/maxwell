#ifndef MW_RENDERER_H
#define MW_RENDERER_H

#include <cglm/cglm.h>
#include <mw_gpu.h>

#include "mw_renderer_vertex.h"

typedef int32_t (*mw_renderer_surface_creator)(void* instance, void* surface,
                                               void* shell);

typedef struct mw_renderer_config {
  char* title;
  vec2 framebuffer_size;
  const char** extensions;
  uint32_t extension_count;
  mw_renderer_surface_creator surface_creator;
  void* window;
} mw_renderer_config;

typedef struct mw_draw_item {
  uint32_t mesh_index;
  mat4 transform;
  mat4 view;
  mat4 proj;
  vec3 viewPos;
} mw_draw_item;

typedef enum mw_shader_stage {
  MW_VERTEX_SHADER,
  MW_FRAGMENT_SHADER,
} mw_shader_stage;

typedef struct mw_renderer mw_renderer;

mw_renderer* mw_renderer_create(mw_renderer_config config);
void mw_renderer_start(mw_renderer* renderer);
void mw_renderer_submit_meshes(mw_renderer* renderer);
void mw_renderer_destroy(mw_renderer* renderer);
void mw_renderer_draw_frame(mw_renderer* renderer);
void mw_renderer_wait_for_idle(mw_renderer* renderer);
void mw_renderer_set_framebuffer_size(mw_renderer* renderer, vec2 size);
void mw_renderer_push_draw_item(mw_renderer* renderer,
                                mw_draw_item render_pass);
uint32_t mw_renderer_add_mesh(mw_renderer* renderer, mw_vertex* vertices,
                              uint32_t vertices_count, uint32_t* indices,
                              uint32_t indices_count);
uint32_t mw_renderer_add_shader(mw_renderer* renderer, char* path,
                                mw_shader_stage stage);

#endif