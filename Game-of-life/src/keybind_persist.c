/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   keybind_persist.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 18:25:08 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/24 23:06:24 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "raylib.h"
#include "keybind_persist.h"
#include "ui.h"

static bool	is_sided_modifier_key(int key)
{
	return (key == KEY_LEFT_CONTROL || key == KEY_RIGHT_CONTROL
		|| key == KEY_LEFT_SHIFT || key == KEY_RIGHT_SHIFT
		|| key == KEY_LEFT_ALT || key == KEY_RIGHT_ALT
		|| key == KEY_LEFT_SUPER || key == KEY_RIGHT_SUPER);
}

void	build_keys_path(char *dst, size_t cap)
{
	const char	*dir;

	dir = GetApplicationDirectory();
	if (dir && dir[0])
		snprintf(dst, cap, "%skeys.cfg", dir);
	else
		snprintf(dst, cap, "keys.cfg");
}

bool	keybind_save_persistent(const t_key_config *cfg)
{
	char	path[512];

	if (!cfg)
		return (false);
	build_keys_path(path, sizeof(path));
	save_key_config(path, (t_key_config *)cfg);
	save_key_config("keys.cfg", (t_key_config *)cfg);
	return (true);
}

int	keybind_capture_step(t_key_config *cfg, int *wait_idx)
{
	int	key;
	int	offset;

	if (!cfg || !wait_idx || *wait_idx < 0 || *wait_idx >= KB_N)
		return (0);
	offset = kb_table_offset(*wait_idx);
	if (offset < 0 || IsKeyPressed(KEY_ESCAPE))
	{
		*wait_idx = -1;
		return (-1);
	}
	key = GetKeyPressed();
	if (offset == (int)offsetof(t_key_config, mod_save))
	{
		if (key <= 0 || !is_sided_modifier_key(key))
			return (0);
	}
	else if (key <= 0 || key == KEY_ESCAPE)
		return (0);
	*kb_field(cfg, offset) = key;
	*wait_idx = -1;
	keybind_save_persistent(cfg);
	return (1);
}

bool	kb_uses_ctrl(int offset)
{
	if (offset == (int)offsetof(t_key_config, undo))
		return (true);
	if (offset == (int)offsetof(t_key_config, copy))
		return (true);
	if (offset == (int)offsetof(t_key_config, paste))
		return (true);
	if (offset == (int)offsetof(t_key_config, clear_zone))
		return (true);
	return (false);
}

int	keybind_find_conflict(const t_key_config *cfg, int idx)
{
	int	target_key;
	int	off_a;
	int	i;
	int	off_b;

	if (!cfg || idx < 0 || idx >= KB_N)
		return (-1);
	off_a = kb_table_offset(idx);
	if (off_a < 0 || off_a == (int)offsetof(t_key_config, mod_save))
		return (-1);
	target_key = *kb_field((t_key_config *)cfg, off_a);
	if (target_key <= 0)
		return (-1);
	i = -1;
	while (++i < KB_N)
	{
		off_b = kb_table_offset(i);
		if (i != idx && off_b >= 0
			&& off_b != (int)offsetof(t_key_config, mod_save)
			&& kb_uses_ctrl(off_b) == kb_uses_ctrl(off_a)
			&& *kb_field((t_key_config *)cfg, off_b) == target_key)
			return (i);
	}
	return (-1);
}

void	keybind_reset_defaults(t_key_config *cfg)
{
	if (!cfg)
		return ;
	*cfg = default_key_config();
	keybind_save_persistent(cfg);
}

bool	keybind_uses_ctrl_offset(int offset)
{
	return (kb_uses_ctrl(offset));
}
