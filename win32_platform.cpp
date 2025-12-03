#include <windows.h>
#include <tchar.h>

bool running = true;
void *buffer_memory;
int buffer_width;
int buffer_height;

/// @brief Callback function, used by windows to send messages regarding the window and 
/// where we process these messages as well.
LRESULT CALLBACK window_callback(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    LRESULT result = 0;
    switch (uMsg)
    {
        // Window closed or destroyed
        case WM_CLOSE:
        case WM_DESTROY:
        {
            running = false;
        }break;

        // Window resized
        case WM_SIZE:
        {
            // We calculate the new window dimensions and allocate a buffer with
            // the right size
            RECT rect;
            GetClientRect(hwnd, &rect);
            buffer_width = rect.right - rect.left;
            buffer_height = rect.bottom - rect.top;

            int buffer_size = buffer_width * buffer_height * sizeof(unsigned int);

            if(buffer_memory) VirtualFree(buffer_memory, 0, MEM_RELEASE); // We free the buffer memory if it's already allocated
            buffer_memory = VirtualAlloc(0, buffer_size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
        }break;
    
    default:
        result = DefWindowProc(hwnd, uMsg, wParam, lParam);
    }
    return result;
}

/// @brief Windows platform specific code.
int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd)
{
    // Create window class
    WNDCLASS window_class = {};
    window_class.style = CS_HREDRAW | CS_VREDRAW;
    window_class.lpszClassName = _T("Game Window");
    window_class.lpfnWndProc = window_callback;

    // Register class
    RegisterClass(&window_class);

    // Create the window
    HWND window = CreateWindow(window_class.lpszClassName, _T("Pong"), WS_OVERLAPPEDWINDOW | WS_VISIBLE, CW_USEDEFAULT, CW_USEDEFAULT, 1280, 720, 0, 0, hInstance, 0);

    // Game loop
    while (running)
    {
        // Input
        MSG message;
        while (PeekMessage(&message, window, 0, 0, PM_REMOVE))
        {
            TranslateMessage(&message);
            DispatchMessage(&message);
        }
        

        // Simulation

        // Render
    }
    
    //return 0;
}