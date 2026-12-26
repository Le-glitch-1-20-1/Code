/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   kname_part-1.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 17:10:03 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 17:11:45 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

static const char	*kname_mod(int k)
{
	static const int			keys[] = {KEY_SPACE, KEY_ESCAPE, KEY_ENTER,
		KEY_KP_ENTER, KEY_TAB, KEY_BACKSPACE, KEY_INSERT, KEY_DELETE,
		KEY_HOME, KEY_END, KEY_PAGE_UP, KEY_PAGE_DOWN, KEY_CAPS_LOCK,
		KEY_SCROLL_LOCK, KEY_NUM_LOCK, KEY_PRINT_SCREEN, KEY_PAUSE, KEY_MENU};
	static const char *const	names[] = {"SPACE", "ESC", "ENTER", "ENTER",
		"TAB", "BKSP", "INS", "DEL", "HOME", "END", "PGUP", "PGDN", "CAPS",
		"SCRLK", "NUMLK", "PRTSC", "PAUSE", "MENU"};

	return (lookup_key_name(k, keys, names,
			(int)(sizeof(keys) / sizeof(keys[0]))));
}

static const char	*kname_sided_mod(int k)
{
	static const int			keys[] = {KEY_LEFT_SHIFT, KEY_RIGHT_SHIFT,
		KEY_LEFT_CONTROL, KEY_RIGHT_CONTROL, KEY_LEFT_ALT, KEY_RIGHT_ALT,
		KEY_LEFT_SUPER, KEY_RIGHT_SUPER};
	static const char *const	names[] = {"L-SHIFT", "R-SHIFT", "L-CTRL",
		"R-CTRL", "L-ALT", "R-ALT", "L-SUPER", "R-SUPER"};

	return (lookup_key_name(k, keys, names,
			(int)(sizeof(keys) / sizeof(keys[0]))));
}

static const char	*kname_arrow_and_pad(int k)
{
	static const int			keys[] = {KEY_UP, KEY_DOWN, KEY_LEFT,
		KEY_RIGHT, KEY_KP_ADD, KEY_KP_SUBTRACT, KEY_KP_MULTIPLY,
		KEY_KP_DIVIDE, KEY_KP_DECIMAL, KEY_KP_EQUAL};
	static const char *const	names[] = {"UP", "DOWN", "LEFT", "RIGHT",
		"KP+", "KP-", "KP*", "KP/", "KP.", "KP="};

	return (lookup_key_name(k, keys, names,
			(int)(sizeof(keys) / sizeof(keys[0]))));
}

static const char	*kname_punct_sym(int k, bool azerty)
{
	static const int			keys[] = {KEY_APOSTROPHE, KEY_COMMA, KEY_MINUS,
		KEY_PERIOD, KEY_SLASH, KEY_SEMICOLON, KEY_EQUAL, KEY_LEFT_BRACKET,
		KEY_BACKSLASH, KEY_RIGHT_BRACKET, KEY_GRAVE};
	static const char *const	names[] = {"'", ",", "-", ".", "/", ";",
		"=", "[", "\\", "]", "`"};

	if (azerty && k == KEY_SEMICOLON)
		return ("M");
	if (azerty && k == KEY_M)
		return (",");
	return (lookup_key_name(k, keys, names,
			(int)(sizeof(keys) / sizeof(keys[0]))));
}

const char	*kname_punct(int k, char *buf, bool azerty)
{
	const char	*sym;

	sym = kname_punct_sym(k, azerty);
	if (sym)
		return (sym);
	if (k >= KEY_KP_0 && k <= KEY_KP_9)
	{
		snprintf(buf, 16, "KP%d", k - KEY_KP_0);
		return (buf);
	}
	return (NULL);
}
