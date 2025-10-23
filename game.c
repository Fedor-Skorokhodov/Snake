#include "game.h"
#include <stdlib.h>
#include <time.h>
#include <stdio.h>

char SYMBOL_EMPTY = '.';
char SYMBOL_HORIZONTAL_WALL = '_';
char SYMBOL_VERTICAL_WALL = '|';
char SYMBOL_APPLE = 3;
char SYMBOL_HEAD_UP = 30;
char SYMBOL_HEAD_DOWN = 31;
char SYMBOL_HEAD_LEFT = 17;
char SYMBOL_HEAD_RIGHT = 16;
char SYMBOL_SNAKE_BODY = 'O';

int FIELD_SIZE = 10;
Game game;

void init_game() {
	puts("\x1b[2J"); // Erase entire screen
	srand(time(NULL));
	game.apples_eaten = 0;
	Point start_postion = {4, 4};
	create_snake(start_postion);
	create_apple();
}

void create_snake(Point position) {
	Snake snake;
	snake.length = 1;
	
	SnakeElement* head = (SnakeElement*)malloc(sizeof(SnakeElement));
	head->position = position;
	head->direction = DIR_RIGHT;
	head->next = NULL;
	
	snake.head = head;
	game.snake = snake;
}

void create_apple() {
	Point position;
	do {
		int x = rand() % (FIELD_SIZE);
		int y = rand() % (FIELD_SIZE);
		position.x = x;
		position.y = y;
	}
	while(is_snake_on_position(position));
	
	game.apple_position = position;
}

int game_step(enum Direction direction) {
	move_snake(direction);
	
	if(is_game_over()) {
		delete_snake();
		return -1;	
	}
		
	if(is_equal(game.snake.head->position, game.apple_position))
		eat_apple();
	return 0;
}

void move_snake(enum Direction direction) {
	if(direction > 3 | direction < 0)
		direction = game.snake.head->direction;
	if(is_opposite_directions(direction, game.snake.head->direction))
		direction = game.snake.head->direction;
	
	SnakeElement* current_element = game.snake.head;
	enum Direction prev_direction;
	
	while(current_element != NULL) {
		prev_direction = current_element->direction;
		current_element->direction = direction;
		
		switch(direction) {
		case DIR_DOWN:
			current_element->position.y += 1;
			break;
		case DIR_UP:
			current_element->position.y += -1;
			break;
		case DIR_LEFT:
			current_element->position.x += -1;
			break;
		case DIR_RIGHT:
			current_element->position.x += 1;
			break;
		}
		
		direction = prev_direction;
		current_element = current_element->next;
	}
	
	game.snake.prev_tail_direction = prev_direction;
}

void eat_apple() {
	game.apples_eaten += 1;
	grow_snake();
	create_apple();
}

void grow_snake() {
	SnakeElement* new_element = (SnakeElement*)malloc(sizeof(SnakeElement));
	new_element->direction = game.snake.prev_tail_direction;
	new_element->next = NULL;
	
	Point tail_position;
	SnakeElement* tail = game.snake.head;
	while(true) {
		tail_position = tail->position;
		if(tail->next == NULL)
			break;
		tail = tail->next;
	}
	
	switch(tail->direction) {
		case DIR_DOWN:
			new_element->position.y = tail_position.y - 1;
			new_element->position.x = tail_position.x;
			break;
		case DIR_UP:
			new_element->position.y = tail_position.y + 1;
			new_element->position.x = tail_position.x;
			break;
		case DIR_LEFT:
			new_element->position.x = tail_position.x + 1;
			new_element->position.y = tail_position.y;
			break;
		case DIR_RIGHT:
			new_element->position.x = tail_position.x - 1;
			new_element->position.y = tail_position.y;
			break;
	}
	tail->next = new_element;
}

void game_draw() {
	fputs("\x1b[H", stdout); // Set cursor to begining
	//Drawing FIELD_SIZE rows + 2 borders
	for(int i = -1; i < FIELD_SIZE+1; i++) {
		char row[FIELD_SIZE+3]; // + 2 borders + /0
		row[0] = SYMBOL_VERTICAL_WALL;
		
		for(int j = 1; j < FIELD_SIZE+1; j++) {
			if(i == -1 | i == FIELD_SIZE)
				row[j] = SYMBOL_HORIZONTAL_WALL;
			else {
				Point position = {j-1, i};
				row[j] = get_symbol(position);
			}
		}
		
		row[FIELD_SIZE+1] = SYMBOL_VERTICAL_WALL;
		row[FIELD_SIZE+2] = '\0';
		puts(row);
	}
	
	puts("\n");
	printf("APPLES EATEN - %i\n", game.apples_eaten);
}

char get_symbol(Point position) {
	if(is_equal(position, game.apple_position))
		return SYMBOL_APPLE;
	if(!is_snake_on_position(position))
		return SYMBOL_EMPTY;
	if(is_equal(position, game.snake.head->position)) {
		switch(game.snake.head->direction) {
			case DIR_UP:
				return SYMBOL_HEAD_UP;
			case DIR_DOWN:
				return SYMBOL_HEAD_DOWN;
			case DIR_LEFT:
				return SYMBOL_HEAD_LEFT;
			case DIR_RIGHT:
				return SYMBOL_HEAD_RIGHT;
		}
	}
	return SYMBOL_SNAKE_BODY;	
}

bool is_snake_on_position(Point position) {
	if(is_equal(position, game.snake.head->position))
		return true;
	return is_body_on_position(position);
}

bool is_body_on_position(Point position) {
	SnakeElement* body_element = game.snake.head->next;
	while(body_element != NULL) {
		if(is_equal(position, body_element->position))
			return true;
		body_element = body_element->next;
	}
	return false;
}

bool is_equal(Point position1, Point position2) {
	return position1.x == position2.x & position1.y == position2.y;
}

bool is_opposite_directions(enum Direction direction1, enum Direction direction2) {
	if(direction1 == DIR_UP & direction2 == DIR_DOWN) return true;
	if(direction1 == DIR_DOWN & direction2 == DIR_UP) return true;
	if(direction1 == DIR_LEFT & direction2 == DIR_RIGHT) return true;
	if(direction1 == DIR_RIGHT & direction2 == DIR_LEFT) return true;
	return false;
}

bool is_game_over() {
	if(game.snake.head->position.x < 0 | game.snake.head->position.x >= FIELD_SIZE |
	game.snake.head->position.y < 0 | game.snake.head->position.y >= FIELD_SIZE)
		return true;
	if(is_body_on_position(game.snake.head->position))
		return true;
	return false;
}

void delete_snake() {
	SnakeElement* current_element = game.snake.head;
	SnakeElement* next_element;
	do {
		next_element = current_element->next;
		free(current_element);
		current_element = next_element;
	}
	while (next_element != NULL);
	game.snake.head = NULL;
}