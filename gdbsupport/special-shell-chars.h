/* Characters that are treated as special by OS shells.

   Copyright (C) 2026 Free Software Foundation, Inc.

   This file is part of GDB.

   This program is free software; you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation; either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <http://www.gnu.org/licenses/>.  */

#ifndef GDBSUPPORT_SPECIAL_SHELL_CHARS_H
#define GDBSUPPORT_SPECIAL_SHELL_CHARS_H

static inline const char *
special_shell_characters (bool mingw32)
{
  static const char *special_shell_characters_choices[]
  {
    /* This holds all the characters considered special to the
       Windows shells.  */
    "\"!&*|[]{}<>?`~^=;, \t\n",
	/* This holds all the characters considered special to the
	   typical Unix shells.  We include `^' because the SunOS
	   /bin/sh treats it as a synonym for `|'.  */
    "\"!#$&*()\\|[]{}<>?'`~^; \t\n"
  };

 switch (mingw32)
    {
    case true:
      return special_shell_characters_choices[0];
    case false:
      return special_shell_characters_choices[1];
    }
}

#endif /* GDBSUPPORT_SPECIAL_SHELL_CHARS_H */
