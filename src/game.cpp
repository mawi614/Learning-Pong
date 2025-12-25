// We define these macros to work more easily with input
#define is_down(b) input->buttons[b].is_down
#define pressed(b) (input->buttons[b].is_down && input->buttons[b].changed)
#define released(b) (!input->buttons[b].is_down && input->buttons[b].changed)

// Common variables
float player_half_size_x = 2.5f, player_half_size_y = 12.f;// Paddle dimensions
// player_1 variables
float player_1_pos = 0.f;// position
float player_1_vel = 0.f;// velocity

// player_2 variables
float player_2_pos = 0.f;// position
float player_2_vel = 0.f;// velocity

// Ball variables
float ball_initial_vel = 75.f;
float ball_pos_x, ball_pos_y, ball_vel_x = ball_initial_vel, ball_vel_y;
float ball_half_size = 1.f;

// Arena dimensions
float arena_half_size_x = 85, arena_half_size_y = 45;

// Score variables
int player_1_score, player_2_score;

internal void simulate_player(float *position, float *velocity, float acceleration, float dt)
{
    // Apply friction
    acceleration -= *velocity * 10.f;    

    // Compute player movement physics and 1d arena collision
    *position = *position + *velocity * dt + acceleration * dt * dt * .5f;
    *velocity = *velocity + acceleration * dt;

    if(*position + player_half_size_y > arena_half_size_y)// Colliding with arena top
    {
        // Stop the player and set his speed to 0
        *position = arena_half_size_y - player_half_size_y;
        *velocity = 0.f;
    } else if(*position - player_half_size_y < -arena_half_size_y)// Colliding with arena bottom
    {
        // Stop the player and set his speed to 0
        *position = - arena_half_size_y + player_half_size_y;
        *velocity = 0.f;
    }
}

internal bool aabb_vs_aabb(
    float p1x, float p1y, float hs1x, float hs1y,
    float p2x, float p2y, float hs2x, float hs2y
)
{
    return (
        p1x + hs1x > p2x - hs2x &&
        p1x - hs1x < p2x + hs2x &&
        p1y + hs1y > p2y - hs2y &&
        p1y + hs1y < p2y + hs2y
    );
}

// Our game logic goes here
internal void simulate_game(Render_State render_state, Input * input, float dt)
{
    // Player and adversary accleration in units per second
    float player_1_acc = 0.f;// acceleration
    float player_2_acc = 0.f;

    // Render backgorund       
    clear_screen(render_state, 0xff5500);
    draw_rect(render_state, 0, 0, arena_half_size_x, arena_half_size_y, 0xffaa33);// arena

    // Controls for player_1 and adversary
#if 0
    if(is_down(BUTTON_UP)) {player_1_acc += 2000;}
    if(is_down(BUTTON_DOWN)) {player_1_acc -= 2000;}
#else
    //if(ball_pos_y > player_1_pos + 2.f) player_1_acc += 1000;
    //if(ball_pos_y < player_1_pos - 2.f) player_1_acc -= 1000;
    player_1_acc = (ball_pos_y - player_1_pos) * 100.f;
    if(player_1_acc > 1000.f) player_1_acc = 1000.f;
    if(player_1_acc < -1000.f) player_1_acc = -1000.f;
#endif
    if(is_down(BUTTON_W)) {player_2_acc += 2000;}
    if(is_down(BUTTON_S)) {player_2_acc -= 2000;}

    simulate_player(&player_1_pos, &player_1_vel, player_1_acc, dt);
    simulate_player(&player_2_pos, &player_2_vel, player_2_acc, dt);

    // Simulate ball
    {
        // Compute ball movement
        ball_pos_x += ball_vel_x * dt;
        ball_pos_y += ball_vel_y * dt;    

        // Compute ball aabb collision
        // Against player_1
        if(aabb_vs_aabb(ball_pos_x, ball_pos_y, ball_half_size, ball_half_size, 80.f,
            player_1_pos, player_half_size_x, player_half_size_y))
        {
            ball_pos_x = 80 - player_half_size_x - ball_half_size;// Set position to edge of paddle
            ball_vel_x *= -1;// Invert velocity
            
            // Ball inherits the player_1 paddle's upward speed and influenced by hit position
            ball_vel_y = player_1_vel * .75 + (ball_pos_y - player_1_pos) * 2.f;
        }
        // Against player_2
        else if(aabb_vs_aabb(ball_pos_x, ball_pos_y, ball_half_size, ball_half_size, -80.f,
            player_2_pos, player_half_size_x, player_half_size_y))
        {
            ball_pos_x = -80 + player_half_size_x + ball_half_size;// Set position to edge of paddle
            ball_vel_x *= -1;// Invert velocity
            // Ball inherits the player_1 paddle's upward speed and influenced by hit position
            ball_vel_y = player_2_vel * .75 + (ball_pos_y - player_2_pos) * 2.f;
        }
        // Against arena top and bottom bounds
        if(ball_pos_y + ball_half_size > arena_half_size_y)
        {
            ball_pos_y = arena_half_size_y - ball_half_size;
            ball_vel_y *= -1;
        }
        else if(ball_pos_y - ball_half_size < -arena_half_size_y)
        {
            ball_pos_y = -arena_half_size_y + ball_half_size;
            ball_vel_y *= -1;
        }
        // Against arena right and left bounds
        if(ball_pos_x + ball_half_size > arena_half_size_x)
        {
            ball_pos_x = 0.f;
            ball_pos_y = 0.f;
            ball_vel_x *= -1;
            ball_vel_y = 0.f;
            player_1_score++;// Add score
        }
        else if(ball_pos_x - ball_half_size < -arena_half_size_x)
        {
            ball_pos_x = 0.f;
            ball_pos_y = 0.f;
            ball_vel_x *= -1;
            ball_vel_y = 0.f;
            player_2_score++;// Add score
        }
    }
    // Rendering score points
    draw_number(render_state ,player_1_score, -10, 40, 1.f, 0xbbffbb);
    draw_number(render_state ,player_2_score, 10, 40, 1.f, 0xbbffbb);

    // Ball
    draw_rect(render_state, ball_pos_x, ball_pos_y, ball_half_size, ball_half_size, 0xaaaaaa);

    // player_1 bar
    draw_rect(render_state, 80, player_1_pos, player_half_size_x, player_half_size_y, 0xff000000);

    // player_2 bar
    draw_rect(render_state, -80, player_2_pos, player_half_size_x, player_half_size_y, 0xff000000);
}