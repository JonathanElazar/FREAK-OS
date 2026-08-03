void snake(void);
void function_two(void);
void draw_menu(void);

void main()
{
    // 1. Hide the hardware cursor
    __asm__ volatile("outb %%al, %%dx" ::"a"(0x0A), "d"(0x3D4));
    __asm__ volatile("outb %%al, %%dx" ::"a"(0x20), "d"(0x3D5));

    // Clear the screen for the splash screen
    volatile char *VIDEO_MEMORY = (volatile char *)0xB8000;
    for (int i = 0; i < 80 * 25 * 2; i += 2)
    {
        VIDEO_MEMORY[i] = ' ';
        VIDEO_MEMORY[i + 1] = 0x07;
    }

    // ================= CUSTOM SPLASH SCREEN =================
    char *splash_msg = "FREAK OS";
    int splash_offset = (12 * 80 + 36) * 2;
    for (int i = 0; splash_msg[i] != '\0'; i++)
    {
        VIDEO_MEMORY[splash_offset + (i * 2)] = splash_msg[i];
        VIDEO_MEMORY[splash_offset + (i * 2) + 1] = 0x0C; // Bright Red text
    }

    // Splash screen delay loop
    for (volatile int i = 0; i < 300; i++)
    {
        for (volatile int j = 0; j < 3000000; j++)
            ;
    }

    // Clear screen and draw menu for the first time
    draw_menu();

    // 2. FLUSH PORT 0x60
    unsigned char junk;
    __asm__ volatile("inb %%dx, %%al" : "=a"(junk) : "d"(0x60));

    while (1)
    {
        unsigned char status;
        __asm__ volatile("inb %%dx, %%al" : "=a"(status) : "d"(0x64));

        if (status & 0x01)
        {
            unsigned char scancode;
            __asm__ volatile("inb %%dx, %%al" : "=a"(scancode) : "d"(0x60));

            if ((scancode & 0x80) == 0)
            {
                if (scancode == 0x02)
                {
                    snake();
                    draw_menu(); // Re-draw menu when returning from snake!
                }
                else if (scancode == 0x03)
                {
                    function_two();
                    draw_menu(); // Re-draw menu when returning from function_two!
                }
            }
        }
    }
}

void draw_menu(void)
{
    volatile char *VIDEO_MEMORY = (volatile char *)0xB8000;

    // Clear the screen entirely
    for (int i = 0; i < 80 * 25 * 2; i += 2)
    {
        VIDEO_MEMORY[i] = ' ';
        VIDEO_MEMORY[i + 1] = 0x07;
    }

    // Render the menu text string
    char menu[] = "Press 1 for Snake, 2 for Brick Breaker";
    for (int i = 0; menu[i] != '\0'; i++)
    {
        VIDEO_MEMORY[(13 * 80 + 21) * 2 + (i * 2)] = menu[i];
        VIDEO_MEMORY[(13 * 80 + 21) * 2 + (i * 2) + 1] = 0x0A; // Bright Green text
    }
}

void snake(void)
{
    volatile char *VIDEO_MEMORY = (volatile char *)0xB8000;

    // Clear the screen for the game
    for (int i = 0; i < 80 * 25 * 2; i += 2)
    {
        VIDEO_MEMORY[i] = ' ';
        VIDEO_MEMORY[i + 1] = 0x07;
    }

    // Snake properties
    int snake_x[100];
    int snake_y[100];
    int snake_length = 4;

    int dir_x = 1;
    int dir_y = 0;

    for (int i = snake_length - 1; i > 0; i--)
    {
        snake_x[i] = 40 - i;
        snake_y[i] = 12;
    }

    // Food properties
    int food_x = 20;
    int food_y = 10;

    unsigned int pseudo_rand = 12345;
    int game_running = 1;

    while (game_running)
    {
        pseudo_rand += 7;

        // 1. NON-BLOCKING KEYBOARD INPUT
        unsigned char status;
        __asm__ volatile("inb %%dx, %%al" : "=a"(status) : "d"(0x64));

        if (status & 0x01)
        {
            unsigned char scancode;
            __asm__ volatile("inb %%dx, %%al" : "=a"(scancode) : "d"(0x60));

            if ((scancode & 0x80) == 0)
            {
                if ((scancode == 0x48 || scancode == 0x11) && dir_y == 0)
                {
                    dir_x = 0;
                    dir_y = -1;
                }
                else if ((scancode == 0x50 || scancode == 0x1F) && dir_y == 0)
                {
                    dir_x = 0;
                    dir_y = 1;
                }
                else if ((scancode == 0x4B || scancode == 0x1E) && dir_x == 0)
                {
                    dir_x = -1;
                    dir_y = 0;
                }
                else if ((scancode == 0x4D || scancode == 0x20) && dir_x == 0)
                {
                    dir_x = 1;
                    dir_y = 0;
                }
                else if (scancode == 0x01)
                {
                    game_running = 0;
                }
            }
        }

        // 2. SAVE THE TAIL POSITION BEFORE MOVING
        int old_tail_x = snake_x[snake_length - 1];
        int old_tail_y = snake_y[snake_length - 1];

        int tail_idx = (old_tail_y * 80 + old_tail_x) * 2;
        VIDEO_MEMORY[tail_idx] = ' ';

        // 3. UPDATE SNAKE BODY COORDINATES
        for (int i = snake_length - 1; i > 0; i--)
        {
            snake_x[i] = snake_x[i - 1];
            snake_y[i] = snake_y[i - 1];
        }

        snake_x[0] += dir_x;
        snake_y[0] += dir_y;

        // 4. COLLISION DETECTION
        if (snake_x[0] < 0 || snake_x[0] >= 80 || snake_y[0] < 0 || snake_y[0] >= 25)
        {
            game_running = 0;
        }
        for (int i = 1; i < snake_length; i++)
        {
            if (snake_x[0] == snake_x[i] && snake_y[0] == snake_y[i])
            {
                game_running = 0;
            }
        }

        // 5. FOOD COLLISION LOGIC
        if (snake_x[0] == food_x && snake_y[0] == food_y)
        {
            if (snake_length < 100)
            {
                snake_x[snake_length] = old_tail_x;
                snake_y[snake_length] = old_tail_y;
                snake_length++;
            }
            food_x = 1 + (pseudo_rand % 78);
            food_y = 1 + ((pseudo_rand / 3) % 23);
        }

        // 6. DRAW EVERYTHING
        int food_idx = (food_y * 80 + food_x) * 2;
        VIDEO_MEMORY[food_idx] = '*';
        VIDEO_MEMORY[food_idx + 1] = 0x0C;

        for (int i = 1; i < snake_length; i++)
        {
            int idx = (snake_y[i] * 80 + snake_x[i]) * 2;
            VIDEO_MEMORY[idx] = 'o';
            VIDEO_MEMORY[idx + 1] = 0x0A;
        }
        int head_idx = (snake_y[0] * 80 + snake_x[0]) * 2;
        VIDEO_MEMORY[head_idx] = 'O';
        VIDEO_MEMORY[head_idx + 1] = 0x0E;

        // 7. SPEED DELAY
        for (volatile int i = 0; i < 200; i++)
        {
            for (volatile int j = 0; j < 100000; j++)
                ;
        }
    }

    // Game Over Message
    char *msg = "GAME OVER! Press ESC to return to menu.";
    int offset = (12 * 80 + 20) * 2;
    for (int i = 0; msg[i] != '\0'; i++)
    {
        VIDEO_MEMORY[offset + (i * 2)] = msg[i];
        VIDEO_MEMORY[offset + (i * 2) + 1] = 0x0C;
    }

    // Wait explicitly for ESC (scancode 0x01) before going back to main
    int waiting_for_exit = 1;
    while (waiting_for_exit)
    {
        unsigned char status;
        __asm__ volatile("inb %%dx, %%al" : "=a"(status) : "d"(0x64));
        if (status & 0x01)
        {
            unsigned char scancode;
            __asm__ volatile("inb %%dx, %%al" : "=a"(scancode) : "d"(0x60));
            if (scancode == 0x01)
            {
                waiting_for_exit = 0;
            }
        }
    }
}

void function_two(void)
{
    volatile char *VIDEO_MEMORY = (volatile char *)0xB8000;

    // 1. CLEAR SCREEN FOR THE GAME
    for (int i = 0; i < 80 * 25 * 2; i += 2)
    {
        VIDEO_MEMORY[i] = ' ';
        VIDEO_MEMORY[i + 1] = 0x07;
    }

    // Game Variables
    int paddle_x = 37;          // Initial paddle X position (centered)
    const int paddle_y = 23;    // Paddle Y position fixed near the bottom
    const int paddle_width = 7; // Width of the paddle

    int ball_x = 40;  // Initial ball X
    int ball_y = 12;  // Initial ball Y
    int ball_dx = 1;  // Ball X direction (1 = right, -1 = left)
    int ball_dy = -1; // Ball Y direction (-1 = up, 1 = down)

    int score = 0;
    int game_running = 1;

    while (game_running)
    {
        // 2. NON-BLOCKING KEYBOARD INPUT (Polled multiple times per frame to keep paddle fast)
        for (int poll = 0; poll < 3; poll++)
        {
            unsigned char status;
            __asm__ volatile("inb %%dx, %%al" : "=a"(status) : "d"(0x64));

            if (status & 0x01)
            {
                unsigned char scancode;
                __asm__ volatile("inb %%dx, %%al" : "=a"(scancode) : "d"(0x60));

                if ((scancode & 0x80) == 0) // Key press
                {
                    // Move Left (Left Arrow or 'A') - Step size 2
                    if ((scancode == 0x4B || scancode == 0x1E) && paddle_x > 0)
                    {
                        for (int i = 0; i < paddle_width; i++)
                        {
                            VIDEO_MEMORY[(paddle_y * 80 + paddle_x + i) * 2] = ' ';
                        }
                        paddle_x -= 2;
                        if (paddle_x < 0)
                            paddle_x = 0;
                    }
                    // Move Right (Right Arrow or 'D') - Step size 2
                    else if ((scancode == 0x4D || scancode == 0x20) && (paddle_x + paddle_width < 80))
                    {
                        for (int i = 0; i < paddle_width; i++)
                        {
                            VIDEO_MEMORY[(paddle_y * 80 + paddle_x + i) * 2] = ' ';
                        }
                        paddle_x += 2;
                        if (paddle_x + paddle_width > 80)
                            paddle_x = 80 - paddle_width;
                    }
                    // Exit Game Loop early (ESC)
                    else if (scancode == 0x01)
                    {
                        game_running = 0;
                        break;
                    }
                }
            }
        }

        if (!game_running)
            break;

        // 3. ERASE OLD BALL POSITION
        VIDEO_MEMORY[(ball_y * 80 + ball_x) * 2] = ' ';

        // 4. MOVE BALL
        ball_x += ball_dx;
        ball_y += ball_dy;

        // 5. BALL COLLISION WITH WALLS
        if (ball_x <= 0)
        {
            ball_x = 0;
            ball_dx = 1;
        }
        else if (ball_x >= 79)
        {
            ball_x = 79;
            ball_dx = -1;
        }

        if (ball_y <= 0)
        {
            ball_y = 0;
            ball_dy = 1;
        }

        // 6. BALL COLLISION WITH PADDLE
        if (ball_y == paddle_y)
        {
            if (ball_x >= paddle_x && ball_x < (paddle_x + paddle_width))
            {
                ball_dy = -1;
                score++;
            }
        }

        // 7. BALL MISSES PADDLE (GAME OVER)
        if (ball_y >= 25)
        {
            game_running = 0;
        }

        // 8. RENDER PADDLE
        for (int i = 0; i < paddle_width; i++)
        {
            int p_idx = (paddle_y * 80 + (paddle_x + i)) * 2;
            VIDEO_MEMORY[p_idx] = '=';
            VIDEO_MEMORY[p_idx + 1] = 0x0E; // Bright Yellow paddle
        }

        // 9. RENDER BALL
        int b_idx = (ball_y * 80 + ball_x) * 2;
        VIDEO_MEMORY[b_idx] = 'O';
        VIDEO_MEMORY[b_idx + 1] = 0x0B; // Cyan ball

        // 10. SPEED DELAY (Increased back up so the ball moves slower while the paddle stays responsive)
        for (volatile int i = 0; i < 350; i++)
        {
            for (volatile int j = 0; j < 100000; j++)
                ;
        }
    }

    // 11. GAME OVER SCREEN
    char *msg = "GAME OVER! Press ESC to return to menu.";
    int offset = (12 * 80 + 20) * 2;
    for (int i = 0; msg[i] != '\0'; i++)
    {
        VIDEO_MEMORY[offset + (i * 2)] = msg[i];
        VIDEO_MEMORY[offset + (i * 2) + 1] = 0x0C;
    }

    // Explicitly wait for ESC key to leave
    int waiting_for_exit = 1;
    while (waiting_for_exit)
    {
        unsigned char status;
        __asm__ volatile("inb %%dx, %%al" : "=a"(status) : "d"(0x64));
        if (status & 0x01)
        {
            unsigned char scancode;
            __asm__ volatile("inb %%dx, %%al" : "=a"(scancode) : "d"(0x60));
            if (scancode == 0x01)
            {
                waiting_for_exit = 0;
            }
        }
    }
}