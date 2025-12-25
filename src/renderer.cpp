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

internal void draw_number(Render_State render_state, int number, float x, float y, float size, u32 color)
{
    float half_size = size * .5f;

    bool drew_number = false;
    while(number || !drew_number)
    {
        drew_number = true;
        int digit = number % 10;
        number = number / 10;
        switch(digit)
        {
            case 0:
            {
                draw_rect(render_state , x - size, y, half_size, 2.5f * size, color);
                draw_rect(render_state , x + size, y, half_size, 2.5f * size, color);
                draw_rect(render_state , x, y + size * 2.f, half_size, half_size, color);
                draw_rect(render_state , x, y - size * 2.f, half_size, half_size, color);
                x -= size * 4.f;
            } break;

            case 1:
            {
                draw_rect(render_state, x + size, y, half_size, 2.5f * size, color);
                x -= size * 2.f;
            } break;

            case 2:
            {
                draw_rect(render_state, x, y + size * 2.f, 1.5f * size, half_size, color);
                draw_rect(render_state, x, y, 1.5f * size, half_size, color);
                draw_rect(render_state, x, y - size * 2.f, 1.5f * size, half_size, color);
                draw_rect(render_state, x + size, y + size, half_size, half_size, color);
                draw_rect(render_state, x - size, y - size, half_size, half_size, color);
                x -= size * 4.f;
            } break;

            case 3:
            {
                draw_rect(render_state, x - half_size, y + size * 2.f, size, half_size, color);
                draw_rect(render_state, x - half_size, y, size, half_size, color);
                draw_rect(render_state, x - half_size, y - size * 2.f, size, half_size, color);
                draw_rect(render_state, x + size, y, half_size, 2.5f * size, color);
                x -= size * 4.f;
            } break;

            case 4:
            {
                draw_rect(render_state, x + size, y, half_size, 2.5f * size, color);
                draw_rect(render_state, x - size, y + size, half_size, 1.5f * size, color);
                draw_rect(render_state, x, y, half_size, half_size, color);
                x -= size * 4.f;
            } break;

            case 5:
            {
                draw_rect(render_state, x, y + size * 2.f, 1.5f * size, half_size, color);
                draw_rect(render_state, x, y, 1.5f * size, half_size, color);
                draw_rect(render_state, x, y - size * 2.f, 1.5f * size, half_size, color);
                draw_rect(render_state, x - size, y + size, half_size, half_size, color);
                draw_rect(render_state, x + size, y - size, half_size, half_size, color);
                x -= size * 4.f;
            } break;

            case 6:
            {
                draw_rect(render_state, x + half_size, y + size * 2.f, size, half_size, color);
                draw_rect(render_state, x + half_size, y, size, half_size, color);
                draw_rect(render_state, x + half_size, y - size * 2.f, size, half_size, color);
                draw_rect(render_state, x - size, y, half_size, 2.5f * size, color);
                draw_rect(render_state, x + size, y - size, half_size, half_size, color);
                x -= size * 4.f;
            } break;

            case 7:
            {
                draw_rect(render_state, x + size, y, half_size,size * 2.5f, color);
                draw_rect(render_state, x - half_size, y + size * 2.f, size, half_size, color);
                x -= size * 4.f;
            } break;

            case 8:
            {
                draw_rect(render_state, x - size, y, half_size, size * 2.5f, color);
                draw_rect(render_state, x + size, y, half_size, size * 2.5f, color);
                draw_rect(render_state, x, y + size * 2.f, half_size, half_size, color);
                draw_rect(render_state, x, y - size * 2.f, half_size, half_size, color);
                draw_rect(render_state, x, y, size, half_size, color);
                x -= size * 4.f;
            } break;

            case 9:
            {
                draw_rect(render_state, x - half_size, y + size * 2.f, size, half_size, color);
                draw_rect(render_state, x - half_size, y, size, half_size, color);
                draw_rect(render_state, x - half_size, y - size * 2.f, size, half_size, color);
                draw_rect(render_state, x + size, y, half_size, 2.5f * size, color);
                draw_rect(render_state, x - size, y + size, half_size, half_size, color);
                x -= size * 4.f;
            } break;
        }
    }
}

