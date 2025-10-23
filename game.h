enum Direction {
	DIR_UP,
	DIR_DOWN,
	DIR_LEFT,
	DIR_RIGHT
};

typedef struct {
	int x;
	int y;
} Point;

typedef struct SnakeElement SnakeElement;
struct SnakeElement{
	Point position;
	enum Direction direction;
	SnakeElement* next;
};

typedef struct {
	SnakeElement* head;
	int length;
	enum Direction prev_tail_direction;
} Snake;

typedef struct {
	Point apple_position;
	Snake snake;
	int apples_eaten;
} Game;

int game_step(enum Direction direction);
void game_draw();
void create_snake(Point position);
void move_snake(enum Direction direction);
void eat_apple();
void grow_snake();
void init_game();
void create_apple();
bool is_snake_on_position(Point position);
bool is_body_on_position(Point position);
char get_symbol(Point position);
bool is_equal(Point position1, Point position2);
bool is_opposite_directions(enum Direction direction1, enum Direction direction2);
bool is_game_over();
void delete_snake();