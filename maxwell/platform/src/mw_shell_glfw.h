#ifndef MW_SHELL_GLFW_H
#define MW_SHELL_GLFW_H

#define GLFW_INCLUDE_NONE
#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

#include "mw_platform.h"

typedef struct mw_shell {
  GLFWwindow* handle;

  void (*mw_create_window_ptr)(mw_shell* window, mw_shell_props props);
} mw_shell;

void _mw_platform_create_shell_glfw(mw_shell** shell, mw_shell_props props);
void _mw_platform_destroy_shell_glfw(mw_shell* shell);
int _mw_platform_should_close_glfw(mw_shell* shell);
void _mw_platform_get_window_size_glfw(mw_shell* shell, int* width,
                                       int* height);
int _mw_platform_get_key_glfw(mw_shell* shell, int key);
double _mw_platform_get_time_glfw(mw_shell* shell);
void _mw_platform_update_glfw(mw_shell* shell);
const char** _mw_platform_get_required_vulkan_extensions_glfw(int* count);
VkResult _mw_platform_create_vulkan_surface_glfw(VkInstance* instance,
                                                 VkSurfaceKHR* surface,
                                                 mw_shell* shell);
void _mw_platform_get_cursor_position_glfw(mw_shell* shell, double* x,
                                           double* y);
void _mw_platform_set_cursor_mode_glfw(mw_shell* shell, int mode);

#endif