#ifndef MW_SHADER_H
#define MW_SHADER_H

#include <stdint.h>
#include <vulkan/vulkan.h>

#include "mw_renderer.h"

typedef struct mw_shader {
  VkShaderModule module;
  VkShaderStageFlagBits stage;
  char* entry;
} mw_shader;

typedef struct mw_shader_registry {
  mw_shader* shaders;
  uint32_t count;
  uint32_t size;
} mw_shader_registry;

mw_shader_registry mw_renderer_create_shader_registry();
void mw_renderer_destroy_shader_registry(mw_renderer* renderer,
                                         mw_shader_registry registry);
mw_shader mw_renderer_get_shader(mw_shader_registry registry, uint32_t id);

#endif