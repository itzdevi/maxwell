#include "mw_platform.h"

// TODO: make sure to remove once a proper path resolver is implemented
#include <linux/limits.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#ifdef _WIN32  // windows
#define MW_PLATFORM_GLFW
#elif defined(__linux__) && \
    !defined(__ANDROID)  // linux desktop TODO: implement wayland and fallback
                         // to glfw for x11
#define MW_PLATFORM_GLFW
#elif defined(__APPLE__)  // macos / ios
#define MW_PLATFORM_GLFW
#endif

#ifdef MW_PLATFORM_GLFW
#include "mw_shell_glfw.h"

void mw_platform_create_shell(mw_shell** shell, mw_shell_props props) {
  _mw_platform_create_shell_glfw(shell, props);
}

void mw_platform_destroy_shell(mw_shell* shell) {
  _mw_platform_destroy_shell_glfw(shell);
}

int mw_platform_should_close(mw_shell* shell) {
  return _mw_platform_should_close_glfw(shell);
}

void mw_platform_get_window_size(mw_shell* shell, int* width, int* height) {
  _mw_platform_get_window_size_glfw(shell, width, height);
}

int mw_platform_get_key(mw_shell* shell, int key) {
  return _mw_platform_get_key_glfw(shell, key);
}

double mw_platform_get_time(mw_shell* shell) {
  return _mw_platform_get_time_glfw(shell);
}

void mw_platform_update(mw_shell* shell) { _mw_platform_update_glfw(shell); }

const char** mw_platform_get_required_vulkan_extensions(int* count) {
  return _mw_platform_get_required_vulkan_extensions_glfw(count);
}

int32_t mw_platform_create_vulkan_surface(void* instance, void* surface,
                                          void* shell) {
  return _mw_platform_create_vulkan_surface_glfw(instance, surface, shell);
}

void mw_platform_get_cursor_position(mw_shell* shell, double* x, double* y) {
  _mw_platform_get_cursor_position_glfw(shell, x, y);
}

void mw_platform_set_cursor_mode(mw_shell* shell, int mode) {
  _mw_platform_set_cursor_mode_glfw(shell, mode);
}

void mw_platform_get_executable_path(mw_shell* shell, uint32_t* length,
                                     char* path) {
  // TODO: implement proper platform based path resolving
  char temp[PATH_MAX];
  *length = readlink("/proc/self/exe", temp, sizeof(temp) - 1);
  if (path != NULL) {
    temp[*length] = 0;
    strncpy(path, temp, *length);
  }
}

#endif
