#include "util.h"

typedef union {
  int i;
  int cx;
} Arg;

typedef struct {
  emode mode;
  int key;
  void (*func)(const Arg *arg);
  Arg arg;
} keyBind;

// clang-format off
static const keyBind keys[] = {
    // /* mode          key             function        argument */
    // { MINSERT,   '\x1b',         setMode,        {.i = MNORMAL} },
    // { MNORMAL,   'i',            setMode,        {.i = MINSERT} },
    //
    // { MNORMAL,   'h',            moveCursor,     {.i = DIR_LEFT} },
    // { MNORMAL,   'j',            moveCursor,     {.i = DIR_DOWN} },
    // { MNORMAL,   'k',            moveCursor,     {.i = DIR_UP} },
    // { MNORMAL,   'l',            moveCursor,     {.i = DIR_RIGHT} },
    //
    // { MNORMAL | MINSERT,      CTRL_KEY('s'),  saveFile,       {0} },
    // { MNORMAL | MINSERT,      CTRL_KEY('q'),  quitEditor,     {0} },
    // { MINSERT,   ENTER_KEY,      insertNewline,  {0} },
    // { MINSERT,   BACKSPACE_KEY,  deleteChar,     {0} },
    // { MINSERT,   TAB_KEY,        insertTab,      {0} },
};
// clang-format on
