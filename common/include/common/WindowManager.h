#pragma once

typedef struct _WindowManager* WindowManager;
typedef struct _Window*        Window;

WindowManager window_manager_create();
void          window_manager_startup(WindowManager windowManager);
void          window_manager_shutdown(WindowManager windowManager);
void          window_manager_destroy(WindowManager windowManager);

Window        window_manager_create_window(WindowManager windowManager);
Window        window_manager_destroy_window(WindowManager windowManager);

