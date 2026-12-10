#ifndef UTIL_H
#define UTIL_H

#define MTEXT_VERSION "0.0.1"
#define MTEXT_TAB_STOP 8

#define LENGTH(X) (sizeof(X) / sizeof(X[0]))

#define KCTRL(k) ((k) & 0x1f)
#define KALT(k) ((k) | 0x1000)

enum editorKey {
  KENTER = '\r',
  KTAB = '\t',
  KESC = '\x1b',
  KBACKSPACE = 127,
  KNONE = 10000,
};

typedef enum editorMode {
  MNORMAL = 1 << 0,
  MINSERT = 1 << 1,
  MVISUAL = 1 << 2,
} emode;

int getWindowSize(int *rows, int *cols);
int die(const char *s);

#endif // UTIL_H
