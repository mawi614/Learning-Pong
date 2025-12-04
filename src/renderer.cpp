#include <windows.h>
#include "utils.cpp"

struct Render_State
{
    int height, width;
    void *memory;
    BITMAPINFO bitmapinfo; // Specifies the pixels layout
};

global_variable float render_scale = 0.01f;

internal void clear_screen(Render_State render_state, int hex_color)
{
    u32 *pixel = (u32 *)render_state.memory;
    for (int y = 0; y < render_state.height; y++)
    {
        for (int x = 0; x < render_state.width; x++)
        {
            *pixel++ = hex_color;
        }
    }
}

internal void draw_rect_pixels(Render_State render_state, int x_coord, int y_coord, int rect_width, int rect_height, int hex_color)
{
    x_coord = clamp(0, x_coord, render_state.width);
    rect_width = clamp(0, rect_width, render_state.width);
    y_coord = clamp(0, y_coord, render_state.height);
    rect_height = clamp(0, rect_height, render_state.height);

    for (int y = y_coord; y < rect_height; y++)
    {
        u32 *pixel = (u32 *)render_state.memory + x_coord + y * render_state.width;
        for (int x = x_coord; x < rect_width; x++)
        {
            if (x >= x_coord && x <= x_coord + rect_width && y >= y_coord && y <= y_coord + rect_height)
            {
                *pixel++ = hex_color;
            }
        }
    }
}

internal void draw_rect(Render_State render_state, float x, float y, float half_size_x, float half_size_y, u32 hex_color)
{
    // Scale relative units with window height
    x *= render_state.height * render_scale;
    y *= render_state.height * render_scale;
    half_size_x *= render_state.height * render_scale;
    half_size_y *= render_state.height * render_scale;

    x += render_state.width / 2.f;
    y += render_state.height / 2.f;

    // Change from normalized centered coordinates to pixels
    int x_coord = x - half_size_x;
    int y_coord = y - half_size_y;
    int rect_width = x + half_size_x;
    int rect_height = y + half_size_y;    

    draw_rect_pixels(render_state, x_coord, y_coord, rect_width, rect_height, hex_color);
}
