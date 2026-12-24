#ifndef MW_PIPELINE_H
#define MW_PIPELINE_H

#include <mw_gpu.h>
#include <vulkan/vulkan.h>

#include "mw_renderer.h"
#include "mw_swapchain.h"

typedef struct mw_pipeline {
  VkPipeline pipeline;
  VkPipelineLayout layout;
} mw_pipeline;

void mw_renderer_create_pipeline(mw_renderer* renderer, uint32_t* shaders_ids,
                                 uint32_t shaders_count);
void mw_renderer_destroy_pipeline(mw_renderer* renderer);

#endif