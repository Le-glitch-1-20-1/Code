/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ui_keybinds-1.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/17 07:20:27 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/24 23:45:36 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ui.h"

typedef enum e_kb_display_layout
{
	KB_LAYOUT_AUTO = 0,
	KB_LAYOUT_QWERTY,
	KB_LAYOUT_AZERTY
}	t_kb_display_layout;

static t_kb_display_layout	g_kb_layout = KB_LAYOUT_AUTO;

const t_kb_entry	g_kb_table[] = {
{NULL, "Navigation", -1},
{"Pan View - Up", NULL, (int)offsetof(t_key_config, pan_up)},
{"Pan View - Down", NULL, (int)offsetof(t_key_config, pan_down)},
{"Pan View - Left", NULL, (int)offsetof(t_key_config, pan_left)},
{"Pan View - Right", NULL, (int)offsetof(t_key_config, pan_right)},
{NULL, "Simulation", -1},
{"Play / Pause", NULL, (int)offsetof(t_key_config, toggle_play)},
{"Step Forward", NULL, (int)offsetof(t_key_config, step_once)},
{"Clear Grid", NULL, (int)offsetof(t_key_config, clear)},
{"Speed +", NULL, (int)offsetof(t_key_config, speed_up)},
{"Speed -", NULL, (int)offsetof(t_key_config, speed_down)},
{NULL, "Tools", -1},
{"Random Fill", NULL, (int)offsetof(t_key_config, random)},
{"Rotate Pattern", NULL, (int)offsetof(t_key_config, rotate)},
{"Undo", NULL, (int)offsetof(t_key_config, undo)},
{"Copy Zone", NULL, (int)offsetof(t_key_config, copy)},
{"Clear Zone", NULL, (int)offsetof(t_key_config, clear_zone)},
{"Paste", NULL, (int)offsetof(t_key_config, paste)},
{NULL, "View", -1},
{"Center View", NULL, (int)offsetof(t_key_config, center_view)},
{"Grid on/off", NULL, (int)offsetof(t_key_config, toggle_grid)},
{"HUD on/off", NULL, (int)offsetof(t_key_config, toggle_hud)},
{"Chunk Debug on/off", NULL,
	(int)offsetof(t_key_config, toggle_chunk_debug)},
{"Next Theme", NULL, (int)offsetof(t_key_config, next_theme)},
{NULL, "Files", -1},
{"Save Zone", NULL, (int)offsetof(t_key_config, save)},
{"Load RLE", NULL, (int)offsetof(t_key_config, load)},
};

static bool	kb_layout_from_cmd(const char *cmd)
{
	FILE	*fp;
	char	line[256];
	bool	found;

	fp = popen(cmd, "r");
	if (!fp)
		return (false);
	found = false;
	while (fgets(line, sizeof(line), fp))
	{
		if (strstr(line, "layout:")
			&& (strstr(line, "fr") || strstr(line, "be")))
		{
			found = true;
			break ;
		}
	}
	pclose(fp);
	return (found);
}

static bool	kb_is_azerty_active(void)
{
	const char	*env;

	if (g_kb_layout == KB_LAYOUT_AZERTY)
		return (true);
	if (g_kb_layout == KB_LAYOUT_QWERTY)
		return (false);
	env = getenv("XKB_DEFAULT_LAYOUT");
	if (env && (strstr(env, "fr") || strstr(env, "be")))
		return (true);
	env = getenv("LC_ALL");
	if (!env || !env[0])
		env = getenv("LANG");
	if (env && (strstr(env, "fr_FR") || strstr(env, "fr_BE")))
		return (true);
	if (kb_layout_from_cmd("setxkbmap -query 2>/dev/null"))
		return (true);
	return (true);
}

static char	kname_azerty_letter(int k)
{
	if (k == KEY_Q)
		return ('A');
	if (k == KEY_W)
		return ('Z');
	if (k == KEY_A)
		return ('Q');
	if (k == KEY_Z)
		return ('W');
	return ((char)('A' + (k - KEY_A)));
}

const t_kb_entry	*kb_table_at(int idx)
{
	if (idx < 0 || idx >= KB_N)
		return (NULL);
	return (&g_kb_table[idx]);
}

int	kb_table_offset(int idx)
{
	if (idx < 0 || idx >= KB_N)
		return (-1);
	return (g_kb_table[idx].offset);
}

int	*kb_field(t_key_config *cfg, int offset)
{
	return ((int *)((char *)cfg + offset));
}

const char	*kname_mod(int k)
{
	if (k == KEY_SPACE)
		return ("SPACE");
	if (k == KEY_ESCAPE)
		return ("ESC");
	if (k == KEY_ENTER || k == KEY_KP_ENTER)
		return ("ENTER");
	if (k == KEY_TAB)
		return ("TAB");
	if (k == KEY_BACKSPACE)
		return ("BKSP");
	if (k == KEY_INSERT)
		return ("INS");
	if (k == KEY_DELETE)
		return ("DEL");
	if (k == KEY_HOME)
		return ("HOME");
	if (k == KEY_END)
		return ("END");
	if (k == KEY_PAGE_UP)
		return ("PGUP");
	if (k == KEY_PAGE_DOWN)
		return ("PGDN");
	if (k == KEY_CAPS_LOCK)
		return ("CAPS");
	if (k == KEY_SCROLL_LOCK)
		return ("SCRLK");
	if (k == KEY_NUM_LOCK)
		return ("NUMLK");
	if (k == KEY_PRINT_SCREEN)
		return ("PRTSC");
	if (k == KEY_PAUSE)
		return ("PAUSE");
	if (k == KEY_MENU)
		return ("MENU");
	return (NULL);
}

static const char	*kname_sided_mod(int k)
{
	if (k == KEY_LEFT_SHIFT)
		return ("L-SHIFT");
	if (k == KEY_RIGHT_SHIFT)
		return ("R-SHIFT");
	if (k == KEY_LEFT_CONTROL)
		return ("L-CTRL");
	if (k == KEY_RIGHT_CONTROL)
		return ("R-CTRL");
	if (k == KEY_LEFT_ALT)
		return ("L-ALT");
	if (k == KEY_RIGHT_ALT)
		return ("R-ALT");
	if (k == KEY_LEFT_SUPER)
		return ("L-SUPER");
	if (k == KEY_RIGHT_SUPER)
		return ("R-SUPER");
	return (NULL);
}

static const char	*kname_arrow_and_pad(int k)
{
	if (k == KEY_UP)
		return ("UP");
	if (k == KEY_DOWN)
		return ("DOWN");
	if (k == KEY_LEFT)
		return ("LEFT");
	if (k == KEY_RIGHT)
		return ("RIGHT");
	if (k == KEY_KP_ADD)
		return ("KP+");
	if (k == KEY_KP_SUBTRACT)
		return ("KP-");
	if (k == KEY_KP_MULTIPLY)
		return ("KP*");
	if (k == KEY_KP_DIVIDE)
		return ("KP/");
	if (k == KEY_KP_DECIMAL)
		return ("KP.");
	if (k == KEY_KP_EQUAL)
		return ("KP=");
	return (NULL);
}

static const char	*kname_punct(int k, char *buf, bool azerty)
{
	if (azerty && k == KEY_SEMICOLON)
		return ("M");
	if (azerty && k == KEY_M)
		return (",");
	if (k == KEY_APOSTROPHE)
		return ("'");
	if (k == KEY_COMMA)
		return (",");
	if (k == KEY_MINUS)
		return ("-");
	if (k == KEY_PERIOD)
		return (".");
	if (k == KEY_SLASH)
		return ("/");
	if (k == KEY_SEMICOLON)
		return (";");
	if (k == KEY_EQUAL)
		return ("=");
	if (k == KEY_LEFT_BRACKET)
		return ("[");
	if (k == KEY_BACKSLASH)
		return ("\\");
	if (k == KEY_RIGHT_BRACKET)
		return ("]");
	if (k == KEY_GRAVE)
		return ("`");
	if (k >= KEY_KP_0 && k <= KEY_KP_9)
	{
		snprintf(buf, 16, "KP%d", k - KEY_KP_0);
		return (buf);
	}
	return (NULL);
}

const char	*kname_fn(int k, char *buf)
{
	if (k >= KEY_F1 && k <= KEY_F12)
	{
		snprintf(buf, 16, "F%d", k - KEY_F1 + 1);
		return (buf);
	}
	snprintf(buf, 16, "#%d", k);
	return (buf);
}

const char	*kname(int k)
{
	static char	buf[16];
	const char	*r;
	bool		azerty;

	if (k == KEY_NULL)
		return ("NONE");
	azerty = kb_is_azerty_active();
	if (k >= KEY_A && k <= KEY_Z)
	{
		if (azerty)
			buf[0] = kname_azerty_letter(k);
		else
			buf[0] = (char)('A' + (k - KEY_A));
		buf[1] = 0;
		return (buf);
	}
	if (k >= KEY_ZERO && k <= KEY_NINE)
	{
		snprintf(buf, 16, "%d", k - KEY_ZERO);
		return (buf);
	}
	r = kname_mod(k);
	if (r)
		return (r);
	r = kname_sided_mod(k);
	if (r)
		return (r);
	r = kname_arrow_and_pad(k);
	if (r)
		return (r);
	r = kname_punct(k, buf, azerty);
	if (r)
		return (r);
	return (kname_fn(k, buf));
}
