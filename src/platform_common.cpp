struct Button_State
{
    bool is_down;
    bool changed;
};

enum 
{
    BUTTON_UP,
    BUTTON_DOWN,
    BUTTON_LEFT,
    BUTTON_RIGHT,
    BUTTON_W,
    BUTTON_S,
    BUTTON_ENTER,

    BUTTON_COUNT, // Amount of buttons we support
};

struct Input
{
    Button_State buttons[BUTTON_COUNT];
};
