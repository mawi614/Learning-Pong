#include <tchar.h>
#include "renderer.cpp"

global_variable bool running = true;

global_variable Render_State render_state;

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
            render_state.width = rect.right - rect.left;
            render_state.height = rect.bottom - rect.top;

            int buffer_size = render_state.width * render_state.height * sizeof(unsigned int);

            if(render_state.memory) VirtualFree(render_state.memory, 0, MEM_RELEASE); // We free the buffer memory if it's already allocated
            render_state.memory = VirtualAlloc(0, buffer_size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);

            // Filling in Bitmap Info struct
            render_state.bitmapinfo.bmiHeader.biSize = sizeof(render_state.bitmapinfo.bmiHeader);
            render_state.bitmapinfo.bmiHeader.biWidth = render_state.width;
            render_state.bitmapinfo.bmiHeader.biHeight = render_state.height;
            render_state.bitmapinfo.bmiHeader.biPlanes = 1;
            render_state.bitmapinfo.bmiHeader.biBitCount = 32;
            render_state.bitmapinfo.bmiHeader.biCompression = BI_RGB;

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

    // Create the device context (for drawing graphics to the window)
    HDC hdc = GetDC(window);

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
        //render_background(render_state);
        
        // Render        
        clear_screen(render_state, 0xff5500);
        draw_rect(render_state, 0, 0, .15f, .15f, 0xaaaaaa);
        
        // Copying our data from the buffer to the window buffer using the bitmap info
        StretchDIBits(hdc, 0, 0, render_state.width, render_state.height, 0, 0, render_state.width, render_state.height, render_state.memory, &render_state.bitmapinfo, DIB_RGB_COLORS, SRCCOPY);
    }  
    return 0;       
}