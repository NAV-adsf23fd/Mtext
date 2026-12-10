#define _DEFAULT_SOURCE
#define _BSD_SOURCE
#define _GNU_SOURCE

/*** includes ***/

#include "util.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*** defines ***/

#define MTEXT_VERSION "0.0.1"
#define MTEXT_TAB_STOP 8
#define MTEXT_QUIT_TIMES 3

#define CTRL_KEY(k) ((k) & 0x1f)

typedef enum editorMode {
  NORMAL,
  INSERT,
  VISUAL,
} emode;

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
  E.mode = NORMAL;
}

int main(int argc, char *argv[]) {
  initEditor();

  if (argc >= 2) {
    editorOpen(argv[1]);
  }

  return 0;
}
