#define _POSIX_C_SOURCE 200809L 
// this is posix stupidity in display ^

#include <stdio.h>
#include <ncurses.h>
#include <signal.h>
#include "types.h"

// global screen bounds
i32 rows, cols;

// screen coordinates
typedef struct {
  i32 x, y;
} pos2;

static void finish();
void check_text_bounds(pos2 *curr);
b8 in_box(pos2 *bounds);
static void on_sigint(i32 sig);

static volatile sig_atomic_t interrupted = 0;

int main(void) {

  // setup signal handling
  struct sigaction sa = {0};
  sa.sa_handler = on_sigint;
  sigemptyset(&sa.sa_mask);
  sa.sa_flags = 0;

  if((sigaction(SIGINT, &sa, NULL) == -1)) {
    error_exit("couldnt setup sigaction correctly");
  }
      
  // init settings
  initscr();
  keypad(stdscr, TRUE);
  timeout(100);
  box(stdscr, 0, 0);
  nonl();
  cbreak();
  echo();

  getmaxyx(stdscr, cols, rows);

  pos2 next_pos = {1,1};
  i32 chr_count = 0;

  mvprintw(cols-2, 1, "Width=%d, Height=%d", cols, rows);

  while(!interrupted) {
    i32 chr = getch();

    if(has_colors()) {
      start_color();
      init_pair(1, COLOR_GREEN, COLOR_BLACK);
      attron(COLOR_PAIR(1));
    }

    // NOTE :: can switch behaviour of keys out with (switch (chr) ...)
    if(chr == KEY_ENTER || chr == '\n' || chr == '\r') {
      next_pos.x = 1;
      next_pos.y += 1;
    }

    if(chr == KEY_BACKSPACE) {
      next_pos.x--;
      mvaddch(next_pos.y, next_pos.x, ' ');
    }

    // NOTE :: This is basically characters and letters
    if(chr >= 32 && chr <= 126) {
      mvaddch(next_pos.y, next_pos.x, chr);
      next_pos.x += 1;
    }

    if(chr == ('d' & 0x1f)) {
      next_pos.x++;
      mvaddch(next_pos.y, next_pos.x, ' ');
    }
   
    check_text_bounds(&next_pos);
    move(next_pos.y, next_pos.x);

    chr_count++;
    refresh();
  }

  // if I need goto-logic handling
 cleanup:
  finish();
}

// check if out of bounds
b8 in_bounds(pos2 *bounds) {
  return ((bounds->x > 0) && (bounds->x < cols) && (bounds->y > 0) && (bounds->y < cols));
}

// NOTE :: have based on actual border-width stuff
void check_text_bounds(pos2 *curr) {
  if(curr->x >= rows-1) {
    curr->x = 1;
    curr->y += 1;
  }

  if(curr->y >= cols-1) {
    curr->y = 1;
  }
}

static void on_sigint(i32 sig) {
  (void)sig;
  interrupted = 1;
}

static void finish() {

  if(has_colors()) {
    attroff(COLOR_PAIR(1));
  }

  endwin();
  exit(0);
}
