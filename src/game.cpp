// We define these macros to work more easily with input
#define is_down(b) input->buttons[b].is_down
#define pressed(b) (input->buttons[b].is_down && input->buttons[b].changed)
#define released(b) (!input->buttons[b].is_down && input->buttons[b].changed)

float player_pos_x = 0.f;
float player_pos_y = 0.f;

// Our game logic goes here
internal void simulate_game(Render_State render_state, Input * input, float dt)
{
    // Player speed in units per second
    float speed = 50.0f;

    // If the up arrow is down, draw rect
        if(is_down(BUTTON_UP)) {player_pos_y += speed * dt;}
        if(is_down(BUTTON_DOWN)) {player_pos_y -= speed * dt;}
        if(is_down(BUTTON_RIGHT)) {player_pos_x += speed * dt;}
        if(is_down(BUTTON_LEFT)) {player_pos_x -= speed * dt;}

        draw_rect(render_state, player_pos_x, player_pos_y, 15, 15, 0xaaaaaa);
}