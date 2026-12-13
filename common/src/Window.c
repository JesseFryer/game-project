#include <common/WindowManager.h>

#include <GLFW/glfw3.h>

#include <stdlib.h>

/*
 * WindowManager
 */

typedef struct 
{
    GLFWwindow* windowHandle;
} _Window;

typedef struct
{
    _Window* root;
    _Window* freeRoot; 
    uint64_t capacity;
    uint64_t available;
} WindowPool;

typedef struct
{
    WindowPool windowPool;
} _WindowManger;

WindowManager window_manager_create()
{
    static _WindowManger* s_instance = nullptr;
    if (s_instance)
    {
        return (WindowManager) s_instance;
    }
    s_instance = malloc(sizeof(_WindowManger));
    return (WindowManager) s_instance;
}

void window_manager_startup(WindowManager windowManager)
{
    glfwInit();
}

void window_manager_shutdown(WindowManager windowManager)
{
    glfwTerminate();
}

void window_manager_destroy(WindowManager windowManager)
{
    free(windowManager);
}

/*
 * Input
 */

