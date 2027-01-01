# Lua built and installed as the release's makefiles do, with a shared
# library as BLFS's patch has it.  (makefile is the developers'.)
V= 5.4
R= 5.4.8
prefix= /usr/local
# where package.path and package.cpath begin; may have a "*"
LUA_ROOT= $(prefix)/
DEFS= -DLUA_COMPAT_5_3 -DLUA_USE_LINUX
CC= gcc -std=gnu99
CFLAGS= -O2 -Wall -Wextra

LIB_O= lapi.o lcode.o lctype.o ldebug.o ldo.o ldump.o lfunc.o lgc.o llex.o \
	lmem.o lobject.o lopcodes.o lparser.o lstate.o lstring.o ltable.o \
	ltm.o lundump.o lvm.o lzio.o lauxlib.o lbaselib.o lcorolib.o ldblib.o \
	liolib.o lmathlib.o loadlib.o loslib.o lshell.o lstrlib.o ltablib.o \
	lutf8lib.o linit.o

all: liblua.so liblua-shell.so lua luac lua.pc

liblua.so.$(V): $(LIB_O)
	$(CC) -shared -Wl,-soname,$@ $(LDFLAGS) -o $@ $(LIB_O) -lm

liblua.so: liblua.so.$(V)
	ln -sf liblua.so.$(V) $@

liblua-shell.so: lshellplugin.o
	$(CC) -shared $(LDFLAGS) -o $@ lshellplugin.o

lua: lua.o liblua.so
	$(CC) $(LDFLAGS) -o $@ lua.o -L. -llua

# (It uses functions that the library doesn't export.)
luac: luac.o $(LIB_O)
	$(CC) $(LDFLAGS) -o $@ luac.o $(LIB_O) -lm

%.o: %.c $(wildcard *.h)
	$(CC) $(CFLAGS) -fPIC $(DEFS) -DLUA_ROOT='"$(LUA_ROOT)"' -c -o $@ $<

lua.o: DEFS+= -DLUA_USE_READLINE -DLUA_READLINELIB='"libreadline.so.8"'

lua.pc:
	printf '%s\n' 'V=$(V)' 'R=$(R)' 'prefix=$(prefix)' \
		'INSTALL_BIN=$${prefix}/bin' 'INSTALL_INC=$${prefix}/include' \
		'INSTALL_LIB=$${prefix}/lib' \
		'INSTALL_LMOD=$${prefix}/share/lua/$${V}' \
		'INSTALL_CMOD=$${prefix}/lib/lua/$${V}' \
		'exec_prefix=$${prefix}' 'libdir=$${prefix}/lib' \
		'includedir=$${prefix}/include' '' 'Name: Lua' \
		'Description: An Extensible Extension Language' \
		'Version: $${R}' 'Libs: -L$${libdir} -llua -lm' \
		'Cflags: -I$${includedir}' > $@

install: all
	install -d $(DESTDIR)$(prefix)/bin $(DESTDIR)$(prefix)/include $(DESTDIR)$(prefix)/lib/pkgconfig
	install lua luac $(DESTDIR)$(prefix)/bin
	install -m 644 lua.h luaconf.h lualib.h lauxlib.h lua.hpp $(DESTDIR)$(prefix)/include
	install liblua.so.$(V) liblua-shell.so $(DESTDIR)$(prefix)/lib
	ln -sf liblua.so.$(V) $(DESTDIR)$(prefix)/lib/liblua.so
	install -m 644 lua.pc $(DESTDIR)$(prefix)/lib/pkgconfig

.PHONY: all install
