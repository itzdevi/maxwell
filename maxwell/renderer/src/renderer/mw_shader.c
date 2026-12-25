#include "mw_shader.h"

#include <mw_core.h>
#include <stdlib.h>

#include "core/mw_renderer_def.h"

mw_shader_registry mw_renderer_create_shader_registry() {
  mw_shader_registry registry = {};

  registry.shaders = NULL;
  registry.count = 0;
  registry.size = 0;

  return registry;
}

void mw_renderer_destroy_shader_registry(mw_renderer* renderer,
                                         mw_shader_registry registry) {
  for (size_t i = 0; i < registry.count; i++) {
    vkDestroyShaderModule(renderer->gpu.device.device,
                          registry.shaders[i].module, NULL);
  }

  free(registry.shaders);
}

mw_shader mw_renderer_get_shader(mw_shader_registry registry, uint32_t id) {
  MW_ASSERT(id < registry.count);
  return registry.shaders[id];
}

VkShaderModule create_shader_module(VkDevice device, const char* code,
                                    unsigned int size) {
  VkShaderModuleCreateInfo createInfo = {0};
  createInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
  createInfo.codeSize = size;
  createInfo.pCode = (unsigned int*)code;

  VkShaderModule shaderModule;
  MW_ASSERT(vkCreateShaderModule(device, &createInfo, NULL, &shaderModule) ==
            VK_SUCCESS);
  return shaderModule;
}

VkShaderStageFlagBits translate_maxwell_to_vulkan_shader_stage(
    mw_shader_stage stage) {
  switch (stage) {
    case MW_VERTEX_SHADER:
      return VK_SHADER_STAGE_VERTEX_BIT;
    case MW_FRAGMENT_SHADER:
      return VK_SHADER_STAGE_FRAGMENT_BIT;
  }

  return -1;
}

mw_shader create_shader(mw_renderer* renderer, char* path,
                        mw_shader_stage stage) {
  uint32_t size = 0;
  char* code = mw_read_file(path, &size);

  MW_ASSERT(size % 4 == 0);

  VkShaderModule module =
      create_shader_module(renderer->gpu.device.device, code, size);

  mw_shader shader = {0};
  shader.entry = "main";
  shader.module = module;
  shader.stage = translate_maxwell_to_vulkan_shader_stage(stage);

  free(code);
  return shader;
}

uint32_t mw_renderer_add_shader(mw_renderer* renderer, char* path,
                                mw_shader_stage stage) {
  mw_shader_registry* registry = &(renderer)->shader_registry;
  if (registry->count == registry->size) {
    if ((*registry).count == 0) {
      registry->shaders = realloc(registry->shaders, sizeof(mw_shader));
      registry->size = 1;
    } else {
      registry->shaders =
          realloc(registry->shaders, sizeof(mw_shader) * registry->size * 2);
      registry->size *= 2;
    }
  }

  registry->shaders[registry->count] = create_shader(renderer, path, stage);

  return registry->count++;
}