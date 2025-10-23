#include "engine.h"
#include "game.h"
#include <stdlib.h>
#include <stdio.h>
#include <conio.h>
#include <windows.h>
#include <time.h>

int UPS = 2;

enum Keys {
	KEY_UP = 119,
	KEY_DOWN = 115,
	KEY_LEFT = 97,
	KEY_RIGHT = 100,
	KEY_ESCAPE = 27,
	KEY_NONE = 0
};

enum Keys current_key = KEY_NONE;

void start_loop() {
	configure_terminal();
	init_game();
	
	while(true) {
		clock_t start_clock = clock();
		
		check_input();
		if(current_key == KEY_ESCAPE) break;
		
		int result;
		switch(current_key) {
			case KEY_DOWN:
				result = game_step(DIR_DOWN);
				break;
			case KEY_UP:
				result = game_step(DIR_UP);
				break;
			case KEY_LEFT:
				result = game_step(DIR_LEFT);
				break;
			case KEY_RIGHT:
				result = game_step(DIR_RIGHT);
				break;
			default:
				result = game_step(0);
		}
		if(result == -1)
			restart_game();
		
		game_draw();
		
		clock_t end_clock = clock();
		
		double time_passed_ms = (double)(end_clock - start_clock) / CLOCKS_PER_SEC * 1000;
		wait_residual_time(time_passed_ms);
	}
}

void wait_residual_time(double time_passed_ms) {
	double target_time_ms = 1000 / UPS;
	double residual_time_ms = target_time_ms - time_passed_ms;
	if (residual_time_ms > 0) Sleep(residual_time_ms);
}

void check_input() {
	while(_kbhit())
		current_key = _getch();
}

void restart_game() {
	puts("GAME OVER");
	puts("PRESS ENTER TO CONTINUE");
	getchar();
	start_loop();
}

void configure_terminal() {
	#ifdef _WIN32
    DWORD con_mode;
    HANDLE h_out = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_CURSOR_INFO cur_info;
	
	GetConsoleCursorInfo(h_out, &cur_info);
    cur_info.bVisible = FALSE;
    SetConsoleCursorInfo(h_out, &cur_info);
	
    GetConsoleMode(h_out, &con_mode);
    con_mode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(h_out, con_mode);
    #endif
}