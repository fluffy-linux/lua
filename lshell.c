/*
** Commands run by the shell: os.execute and io.popen.  system() and popen()
** are called by a library of their own (lshellplugin.c), opened when the
** first command is to be run: it alone needs a shell.
** See Copyright Notice in lua.h
*/

#define lshell_c
#define LUA_LIB

#include "lprefix.h"

#include <dlfcn.h>
#include <stddef.h>

#include "lshell.h"


/* https://uapi-group.org/specifications/specs/elf_dlopen_metadata/ */
#define SHELL_NOTE "[{\"feature\":\"shell\"," \
  "\"description\":\"Run commands: os.execute and io.popen\"," \
  "\"priority\":\"recommended\",\"soname\":[\"liblua-shell.so\"]}]"
static const struct {
  unsigned int namesz, descsz, type;
  char vendor[4];
  char json[sizeof(SHELL_NOTE)];
} shell_note __attribute__((used, aligned(4), section(".note.dlopen"))) = {
  4, sizeof(SHELL_NOTE), 0x407c0c0a, "FDO", SHELL_NOTE
};


/* A function of that library; NULL, and dlerror() says why. */
void *luai_shellfunction (const char *name) {
  void *lib = dlopen("liblua-shell.so", RTLD_NOW);  /* stays open */
  return (lib == NULL) ? NULL : dlsym(lib, name);
}
