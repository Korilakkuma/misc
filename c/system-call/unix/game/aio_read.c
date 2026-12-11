#include <aio.h>
#include <curses.h>
#include <fcntl.h>
#include <stdio.h>
#include <signal.h>
#include <stdlib.h>
#include <sys/time.h>
#include <unistd.h>

#define TICKS_PER_SEC 50

struct Ball {
  int y_pos;
  int x_pos;

  int y_dir;
  int x_dir;

  int y_ticks;
  int x_ticks;

  int y_interval_ticks;
  int x_interval_ticks;

  char symbol;
};

struct aiocb keyboard_buffer;

static void setup(void);
static void setup_aio_buffer(void);
static void wrapup(void);

static int bounce_or_lose(volatile struct Ball *ball);
static void render_score(void);
static int hit(volatile struct Ball *ball);

static void set_ticker(int msec);

static void on_input(int sig);
static void on_alarm(int sig);

static volatile struct Ball ball;

static volatile sig_atomic_t racket = 6;

static volatile sig_atomic_t score = 0;

static volatile sig_atomic_t is_gameover = 0;

int main(void) {
  setup();
  setup_aio_buffer();

  aio_read(&keyboard_buffer);

  while (!is_gameover) {
    pause();
  }

  // if (is_gameover) {
  // }

  wrapup();

  return 0;
}

static void setup(void) {
  ball.y_pos = 10;
  ball.x_pos = 10;

  ball.y_dir = 1;
  ball.x_dir = 1;

  ball.y_ticks = 8;
  ball.x_ticks = 5;

  ball.y_interval_ticks = 8;
  ball.x_interval_ticks = 5;

  ball.symbol = 'O';

  initscr();
  noecho();
  crmode();

  for (int r = 5; r < 21; r++) {
    mvaddch(r,  9, '|');
  }

  for (int c = 9; c < 71; c++) {
    mvaddch(4,  c, '-');
    mvaddch(21, c, '-');
  }

  mvaddch(racket, 71, '|');

  mvaddch(ball.y_pos, ball.x_pos, ball.symbol);

  render_score();

  refresh();

  struct sigaction action_io;
  struct sigaction action_alarm;

  action_io.sa_handler = on_input;
  action_io.sa_flags   = 0;

  action_alarm.sa_handler = on_alarm;
  action_alarm.sa_flags   = 0;

  sigemptyset(&action_io.sa_mask);
  sigaction(SIGIO, &action_io, NULL);

  sigemptyset(&action_alarm.sa_mask);
  sigaction(SIGALRM, &action_alarm, NULL);

  set_ticker(1000 / TICKS_PER_SEC);
}

static void setup_aio_buffer(void) {
  static char input[1];

  keyboard_buffer.aio_fildes = 0;
  keyboard_buffer.aio_buf    = input;
  keyboard_buffer.aio_nbytes = 1;
  keyboard_buffer.aio_offset = 0;

  keyboard_buffer.aio_sigevent.sigev_notify = SIGEV_SIGNAL;
  keyboard_buffer.aio_sigevent.sigev_signo  = SIGIO;
}

static void wrapup(void) {
  set_ticker(0);
  endwin();
}

static void render_score(void) {
  char score_message[256];

  sprintf(score_message, "Score is %d\n", score);

  mvaddstr(5, 80, score_message);
  refresh();
}

static int hit(volatile struct Ball *ball) {
  if ((ball->x_pos == 70) && (ball->x_dir == 1)) {
    if (ball->y_pos == racket) {
      return 1;
    }

    if ((ball->y_pos - 1) == racket) {
      return 1;
    }

    if ((ball->y_pos + 1) == racket) {
      return 1;
    }

    return -1;
  }

  return 0;
}

static int bounce_or_lose(volatile struct Ball *ball) {
  int return_val = 0;

  if (ball->y_pos == 5) {
    ball->y_dir = 1;

    return_val = 1;
  }

  if (ball->y_pos == 20) {
    ball->y_dir = -1;

    return_val = -1;
  }

  if (ball->x_pos == 10) {
    ball->x_dir = 1;

    return_val = 1;
  }

  if (ball->x_pos == 70) {
    ball->x_dir = -1;

    return_val = -1;
  }

  return return_val;
}

static void set_ticker(int msec) {
  struct itimerval current_timer;;
  struct itimerval next_timer;

  time_t sec       = msec / 1000;
  suseconds_t usec = (msec % 1000) * 1000UL;

  next_timer.it_value.tv_sec  = sec;
  next_timer.it_value.tv_usec = usec;

  next_timer.it_interval.tv_sec  = sec;
  next_timer.it_interval.tv_usec = usec;

  getitimer(ITIMER_REAL, &current_timer);
  setitimer(ITIMER_REAL, &next_timer, &current_timer);
}

static void on_input(int sig) {
  char *chars = (char *)keyboard_buffer.aio_buf;

  if (aio_error(&keyboard_buffer) == -1) {
    perror("aio_read");
  }

  if (aio_return(&keyboard_buffer) == 1) {
    int ch = chars[0];

    if (ch == 'Q' || ch == EOF) {
      is_gameover = 1;
    } else {
      switch (ch) {
        case 'f': {
          --ball.x_interval_ticks;
          break;
        }

        case 's': {
          ++ball.x_interval_ticks;
          break;
        }

        case 'F': {
          --ball.y_interval_ticks;
          break;
        }

        case 'S': {
          ++ball.y_interval_ticks;
          break;
        }

        case 'j': {
          mvaddch(racket, 71, ' ');

          --racket;

          if (racket < 5) {
            racket = 5;
          }

          mvaddch(racket, 71, '|');

          break;
        }

        case 'k': {
          mvaddch(racket, 71, ' ');

          ++racket;

          if (racket > 20) {
            racket = 20;
          }

          mvaddch(racket, 71, '|');

          break;
        }
      }

      refresh();
    }
  }

  aio_read(&keyboard_buffer);
}

static void on_alarm(int sig) {
  int current_y = ball.y_pos;
  int current_x = ball.x_pos;

  int moved = 0;

  if ((ball.y_interval_ticks > 0) && (ball.y_ticks-- == 1)) {
    ball.y_pos  += ball.y_dir;
    ball.y_ticks = ball.y_interval_ticks;

    moved = 1;
  }

  if ((ball.x_interval_ticks > 0) && (ball.x_ticks-- == 1)) {
    ball.x_pos  += ball.x_dir;
    ball.x_ticks = ball.x_interval_ticks;

    moved = 1;
  }

  if (moved) {
    mvaddch(current_y, current_x, ' ');
    mvaddch(ball.y_pos, ball.x_pos, ball.symbol);

    int result = hit(&ball);

    if (result == -1) {
      is_gameover = 1;

      return;
    }

    if (result == 1) {
      ++score;

      render_score();
    }

    bounce_or_lose(&ball);

    move((LINES - 1), (COLS - 1));
    refresh();
  }
}
