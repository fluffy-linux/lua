/*
** liblua-shell.so, which luai_shellfunction (lshell.c) opens
** See Copyright Notice in lua.h
*/

#include <stdio.h>
#include <stdlib.h>

int lua_shell_system (const char *cmd) {
  return system(cmd);
}

FILE *lua_shell_popen (const char *cmd, const char *mode) {
  return popen(cmd, mode);
}
