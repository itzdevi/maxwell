#include "mw_shell_glfw.h"

#include "mw_core.h"

#include <stdio.h>

void getErrorCallback(int errorCode, const char* desc) {
  printf("GLFW error code %d: %s\n", errorCode, desc);
}

void _mw_platform_create_shell_glfw(mw_shell** shell, mw_shell_props props) {
  *shell = (mw_shell*)malloc(sizeof(mw_shell));

#ifdef __linux__
  if (getenv("ENABLE_VULKAN_RENDERDOC_CAPTURE") != NULL ||
      getenv("RENDERDOC_CAPFILE") != NULL)
    glfwInitHint(GLFW_PLATFORM, GLFW_PLATFORM_X11);
#endif

  MW_ASSERT(glfwInit());

  glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);

  glfwSetErrorCallback(getErrorCallback);

  (*shell)->handle =
      glfwCreateWindow(props.width, props.height, props.title, NULL, NULL);

  if ((*shell)->handle == NULL) {
    printf("Failed to create GLFW window. Exiting");
    glfwTerminate();
    exit(1);
  }

  glfwSetTime(0);
}

void _mw_platform_destroy_shell_glfw(mw_shell* shell) {
  glfwDestroyWindow(shell->handle);
  free(shell);
}

int _mw_platform_should_close_glfw(mw_shell* shell) {
  return glfwWindowShouldClose(shell->handle);
}

void _mw_platform_get_window_size_glfw(mw_shell* shell, int* width,
                                       int* height) {
  glfwGetWindowSize(shell->handle, width, height);
}

int _mw_platform_get_key_glfw(mw_shell* shell, int key) {
  return glfwGetKey(shell->handle, key);
}

double _mw_platform_get_time_glfw(mw_shell* shell) { return glfwGetTime(); }

void _mw_platform_update_glfw(mw_shell* shell) { glfwPollEvents(); }

const char** _mw_platform_get_required_vulkan_extensions_glfw(int* count) {
  return glfwGetRequiredInstanceExtensions(count);
}

VkResult _mw_platform_create_vulkan_surface_glfw(VkInstance* instance,
                                                 VkSurfaceKHR* surface,
                                                 mw_shell* shell) {
  return glfwCreateWindowSurface(*instance, shell->handle, NULL, surface);
}

void _mw_platform_get_cursor_position_glfw(mw_shell* shell, double* x,
                                           double* y) {
  glfwGetCursorPos(shell->handle, x, y);
}

void _mw_platform_set_cursor_mode_glfw(mw_shell* shell, int mode) {
  glfwSetInputMode(shell->handle, GLFW_CURSOR, mode);
}