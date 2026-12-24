#ifndef MW_PLATFORM_H
#define MW_PLATFORM_H

#include <stdint.h>

#include "mw_platform_defs.h"

typedef struct mw_shell_props {
  const char* title;
  const uint32_t width;
  const uint32_t height;
} mw_shell_props;

typedef struct mw_shell mw_shell;

void mw_platform_create_shell(mw_shell** shell, mw_shell_props props);
void mw_platform_destroy_shell(mw_shell* shell);
int mw_platform_should_close(mw_shell* shell);
void mw_platform_get_window_size(mw_shell* shell, int* width, int* height);
int mw_platform_get_key(mw_shell* shell, int key);
double mw_platform_get_time(mw_shell* shell);
void mw_platform_update(mw_shell* shell);
const char** mw_platform_get_required_vulkan_extensions(int* count);
int32_t mw_platform_create_vulkan_surface(void* instance, void* surface,
                                          void* shell);
void mw_platform_get_cursor_position(mw_shell* shell, double* x, double* y);
void mw_platform_set_cursor_mode(mw_shell* shell, int mode);
void mw_platform_get_executable_path(mw_shell* shell, uint32_t* length,
                                     char* path);

#endif
