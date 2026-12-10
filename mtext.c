#define _DEFAULT_SOURCE
#define _BSD_SOURCE
#define _GNU_SOURCE

/*** includes ***/

#include "config.h"
#include "util.h"
#include <errno.h>
#include <fcntl.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <unistd.h>

/*** defines ***/

/*** data ***/

typedef struct window {
  int wx;
  int wy;
  int ww;
  int wh;
} window;

typedef struct tuiElements {
  int numrows;
  int numcols;
  window *sidebar;
  window *terminal;
  window *window1;
  window *window2;
  char *status;
} tui;

struct editorConfig {
  tui layout;
  char *filename;
  emode mode;
};

struct editorConfig E;

/*** file i/o ***/

void editorOpen(char *filename) {
  free(E.filename);
  E.filename = strdup(filename);

  FILE *fp = fopen(filename, "r");
  if (!fp)
    die("fopen");

  fclose(fp);
}

/*** terminal ***/

int editorReadKey() {
  int nread;
  unsigned char c;
  while ((nread = read(STDIN_FILENO, &c, 1)) != 1) {
    if (nread == -1 && errno != EAGAIN)
      die("read");
  }
  if (c == '\x1b') {
    unsigned char seq;

    if (read(STDIN_FILENO, &seq, 1) != 1)
      return KESC;

    if (seq == '[') {
      while (read(STDIN_FILENO, &seq, 1) == 1)
        if (seq >= '@' && seq <= '~')
          break;
      return KNONE;

    } else if (seq == 'O') {
      read(STDIN_FILENO, &seq, 1);
      return KNONE;
    }
    return KALT(seq);
  } else {
    return c;
  }
}

/*** input ***/

void editorProcessKeypress() {
  int key = editorReadKey();
  if (key == KNONE)
    return;

  for (size_t i = 0; i < LENGTH(keys); i++) {
    if ((keys[i].mode & E.mode) && keys[i].key == key) {
      keys[i].func(&keys[i].arg);
      return;
    }
  }
  if (E.mode == MINSERT && key >= 32 && key <= 126) {
    // editorInsertChar(key);
  }
}

/*** init ***/

void initEditor() {
  if (getWindowSize(&E.layout.numrows, &E.layout.numcols) == -1)
    die("getWindowSize");

  E.layout.sidebar->wx = 0;
  E.layout.sidebar->wy = 0;
  E.layout.sidebar->ww = 0;
  E.layout.sidebar->wh = 0;

  E.layout.terminal->wx = 0;
  E.layout.terminal->wy = 0;
  E.layout.terminal->ww = 0;
  E.layout.terminal->wh = 0;

  E.layout.window2->wx = 0;
  E.layout.window2->wy = 0;
  E.layout.window2->ww = 0;
  E.layout.window2->wh = 0;

  E.layout.window1->wx = 0;
  E.layout.window1->wy = 0;
  E.layout.window1->ww = E.layout.numcols;
  E.layout.window1->wh = E.layout.numrows;

  E.filename = NULL;
  E.mode = MNORMAL;
}

int main(int argc, char *argv[]) {
  initEditor();

  if (argc >= 2) {
    editorOpen(argv[1]);
  }

  while (1) {
  }

  return 0;
}
