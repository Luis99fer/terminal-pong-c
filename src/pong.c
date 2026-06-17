#include <stdio.h>

#define WIDTH 80
#define HEIGHT 25

#define PADDLE_LENGTH 3
#define LEFT_PADDLE_X 1
#define RIGHT_PADDLE_X (WIDTH - 2)

#define WINNING_SCORE 21

#define EMPTY_CELL ' '
#define BALL_CELL 'o'
#define WALL_VERTICAL '|'
#define WALL_HORIZONTAL '-'

typedef struct {
    int x;
    int y;
    int dx;
    int dy;
} Ball;

typedef struct {
    int x;
    int y;
} Paddle;

typedef struct {
    Paddle left_paddle;
    Paddle right_paddle;
    Ball ball;
    int player_one_score;
    int player_two_score;
    int running;
} GameState;

void initialize_game(GameState *game);
void render_game(const GameState *game);
void render_cell(const GameState *game, int x, int y);
void print_controls(void);
void handle_input(GameState *game, char input);
void update_ball(GameState *game);
void reset_ball(GameState *game, int direction);
void clear_screen(void);
int is_paddle_cell(const Paddle *paddle, int x, int y);
int is_ball_cell(const Ball *ball, int x, int y);
int is_valid_input(char input);
int has_winner(const GameState *game);
void print_winner(const GameState *game);
char read_input(void);
void discard_remaining_input(void);

int main(void) {
    GameState game;

    initialize_game(&game);

    while (game.running) {
        clear_screen();
        render_game(&game);

        if (has_winner(&game)) {
            print_winner(&game);
            break;
        }

        print_controls();

        char input = read_input();

        if (!is_valid_input(input)) {
            printf("Invalid command. Please use one of the listed controls.\n");
            continue;
        }

        handle_input(&game, input);

        if (game.running) {
            update_ball(&game);
        }
    }

    return 0;
}

void initialize_game(GameState *game) {
    game->left_paddle.x = LEFT_PADDLE_X;
    game->left_paddle.y = HEIGHT / 2;

    game->right_paddle.x = RIGHT_PADDLE_X;
    game->right_paddle.y = HEIGHT / 2;

    game->ball.x = WIDTH / 2;
    game->ball.y = HEIGHT / 2;
    game->ball.dx = -1;
    game->ball.dy = 1;

    game->player_one_score = 0;
    game->player_two_score = 0;
    game->running = 1;
}

void clear_screen(void) {
    printf("\033[2J\033[H");
}

void render_game(const GameState *game) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            render_cell(game, x, y);
        }
        printf("\n");
    }
}

void render_cell(const GameState *game, int x, int y) {
    if (y == 0 || y == HEIGHT - 1) {
        putchar(WALL_HORIZONTAL);
    } else if (x == 0 || x == WIDTH - 1) {
        putchar(WALL_VERTICAL);
    } else if (x == WIDTH / 2 && y % 2 == 0) {
        putchar(WALL_VERTICAL);
    } else if (is_paddle_cell(&game->left_paddle, x, y)) {
        putchar(WALL_VERTICAL);
    } else if (is_paddle_cell(&game->right_paddle, x, y)) {
        putchar(WALL_VERTICAL);
    } else if (is_ball_cell(&game->ball, x, y)) {
        putchar(BALL_CELL);
    } else if (x == WIDTH / 4 && y == 1) {
        printf("%02d", game->player_one_score);
    } else if (x == WIDTH / 4 + 1 && y == 1) {
        return;
    } else if (x == 3 * WIDTH / 4 - 1 && y == 1) {
        printf("%02d", game->player_two_score);
    } else if (x == 3 * WIDTH / 4 && y == 1) {
        return;
    } else {
        putchar(EMPTY_CELL);
    }
}

int is_paddle_cell(const Paddle *paddle, int x, int y) {
    int paddle_top = paddle->y - PADDLE_LENGTH / 2;
    int paddle_bottom = paddle->y + PADDLE_LENGTH / 2;

    return x == paddle->x && y >= paddle_top && y <= paddle_bottom;
}

int is_ball_cell(const Ball *ball, int x, int y) {
    return x == ball->x && y == ball->y;
}

void print_controls(void) {
    printf("\nControls:\n");
    printf("  A/Z   - move left paddle up/down\n");
    printf("  K/M   - move right paddle up/down\n");
    printf("  Space - skip turn\n");
    printf("  Q     - quit\n");
    printf("\nEnter command: ");
}

char read_input(void) {
    char input = getchar();
    discard_remaining_input();
    return input;
}

void discard_remaining_input(void) {
    int character;

    while ((character = getchar()) != '\n' && character != EOF) {
    }
}

int is_valid_input(char input) {
    return input == 'a' || input == 'A' || input == 'z' || input == 'Z' || input == 'k' ||
           input == 'K' || input == 'm' || input == 'M' || input == ' ' || input == 'q' ||
           input == 'Q';
}

void handle_input(GameState *game, char input) {
    switch (input) {
        case 'a':
        case 'A':
            if (game->left_paddle.y - PADDLE_LENGTH / 2 > 1) {
                game->left_paddle.y--;
            }
            break;

        case 'z':
        case 'Z':
            if (game->left_paddle.y + PADDLE_LENGTH / 2 < HEIGHT - 2) {
                game->left_paddle.y++;
            }
            break;

        case 'k':
        case 'K':
            if (game->right_paddle.y - PADDLE_LENGTH / 2 > 1) {
                game->right_paddle.y--;
            }
            break;

        case 'm':
        case 'M':
            if (game->right_paddle.y + PADDLE_LENGTH / 2 < HEIGHT - 2) {
                game->right_paddle.y++;
            }
            break;

        case 'q':
        case 'Q':
            game->running = 0;
            break;

        case ' ':
        default:
            break;
    }
}

void update_ball(GameState *game) {
    game->ball.x += game->ball.dx;
    game->ball.y += game->ball.dy;

    if (game->ball.y <= 1) {
        game->ball.dy = 1;
        game->ball.y = 1;
    } else if (game->ball.y >= HEIGHT - 2) {
        game->ball.dy = -1;
        game->ball.y = HEIGHT - 2;
    }

    if (game->ball.x == game->left_paddle.x + 1 &&
        is_paddle_cell(&game->left_paddle, game->left_paddle.x, game->ball.y)) {
        game->ball.dx = 1;
    }

    if (game->ball.x == game->right_paddle.x - 1 &&
        is_paddle_cell(&game->right_paddle, game->right_paddle.x, game->ball.y)) {
        game->ball.dx = -1;
    }

    if (game->ball.x < 1) {
        game->player_two_score++;
        reset_ball(game, 1);
    }

    if (game->ball.x > WIDTH - 2) {
        game->player_one_score++;
        reset_ball(game, -1);
    }
}

void reset_ball(GameState *game, int direction) {
    game->ball.x = WIDTH / 2;
    game->ball.y = HEIGHT / 2;
    game->ball.dx = direction;
    game->ball.dy = 1;
}

int has_winner(const GameState *game) {
    return game->player_one_score >= WINNING_SCORE || game->player_two_score >= WINNING_SCORE;
}

void print_winner(const GameState *game) {
    if (game->player_one_score >= WINNING_SCORE) {
        printf("\nPlayer 1 wins!\n");
    } else if (game->player_two_score >= WINNING_SCORE) {
        printf("\nPlayer 2 wins!\n");
    }
}