#include <tchar.h>
#include "game.cpp"

global_variable bool running = true;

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
    ShowCursor(FALSE);
    // Create window class
    WNDCLASS window_class = {};
    window_class.style = CS_HREDRAW | CS_VREDRAW;
    window_class.lpszClassName = _T("Game Window");
    window_class.lpfnWndProc = window_callback;

    // Register class
    RegisterClass(&window_class);

    // Create the window
    HWND window = CreateWindow(window_class.lpszClassName, _T("Pong"), WS_OVERLAPPEDWINDOW | WS_VISIBLE, CW_USEDEFAULT, CW_USEDEFAULT, 1280, 720, 0, 0, hInstance, 0);
    {
        // Fullscreen
        SetWindowLong(window, GWL_STYLE, GetWindowLong(window, GWL_STYLE) & ~WS_OVERLAPPEDWINDOW);
        MONITORINFO mi = {sizeof(mi)};
        GetMonitorInfo(MonitorFromWindow(window, MONITOR_DEFAULTTOPRIMARY), &mi);
        SetWindowPos(window, HWND_TOP, mi.rcMonitor.left, mi.rcMonitor.top,
            mi.rcMonitor.right - mi.rcMonitor.left,
            mi.rcMonitor.bottom - mi.rcMonitor.top,
            SWP_NOOWNERZORDER | SWP_FRAMECHANGED);
    }
    // Create the device context (for drawing graphics to the window)
    HDC hdc = GetDC(window);

    // Creating input struct
    Input input = {};

    // // Query cpu cycles passed by beginning of frame
    float delta_time = 0.016666f;// Time it took to render the frame in seconds
    LARGE_INTEGER frame_begin_time;
    QueryPerformanceCounter(&frame_begin_time);

    // Query max cpu cycles per second
    float performance_frequency;
    {
        LARGE_INTEGER perf;
        QueryPerformanceFrequency(&perf);
        performance_frequency = perf.QuadPart;
    }

    // Game loop
    while (running)
    {
        // Input
        MSG message;

        // Resetting the input struct
        for (int i = 0; i < BUTTON_COUNT; i++)
        {
            input.buttons[i].changed = false;
        }
        
        while (PeekMessage(&message, window, 0, 0, PM_REMOVE))
        {
            switch (message.message)
            {
                // When a key is down, we register the actions into our input struct
                case WM_KEYUP:
                case WM_KEYDOWN:
                {
                    u32 vk_code = (u32)message.wParam;
                    bool is_down = ((message.lParam & (1 << 31)) == 0);

// Macro to have less code repetition
// This setup make the button press only                  
#define process_button(b, vk)\
case vk:\
{\
    input.buttons[b].changed = is_down != input.buttons[b].is_down;\
    input.buttons[b].is_down = is_down;\
}\
break;

                    switch (vk_code)
                    {
                        process_button(BUTTON_UP, VK_UP);
                        process_button(BUTTON_DOWN, VK_DOWN);
                        process_button(BUTTON_LEFT, VK_LEFT);
                        process_button(BUTTON_RIGHT, VK_RIGHT);
                        process_button(BUTTON_W, 'W');
                        process_button(BUTTON_S, 'S');
                        process_button(BUTTON_ENTER, VK_RETURN);
                    }
                }
                break;
                
                default:
                    TranslateMessage(&message);
                    DispatchMessage(&message);
                break;
            }            
        }                   

        // Simulation
        simulate_game(&input, delta_time);        
        
        // Copying our data from the buffer to the window buffer using the bitmap info
        StretchDIBits(hdc, 0, 0, render_state.width, render_state.height, 0, 0, render_state.width, render_state.height, render_state.memory, &render_state.bitmapinfo, DIB_RGB_COLORS, SRCCOPY);

        // Query cpu cycles passed by end of frame
        LARGE_INTEGER frame_end_time;
        QueryPerformanceCounter(&frame_end_time);

        // Caculate the frame time in seconds
        delta_time = (float)(frame_end_time.QuadPart - frame_begin_time.QuadPart) / performance_frequency;

        // Reset frame begin time
        frame_begin_time = frame_end_time;
    }  
    return 0;       
}