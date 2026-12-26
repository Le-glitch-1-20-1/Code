/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   kb_api.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 17:01:40 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 17:03:48 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

static bool	is_sided_modifier_key(int key)
{
	return (key == KEY_LEFT_CONTROL || key == KEY_RIGHT_CONTROL
		|| key == KEY_LEFT_SHIFT || key == KEY_RIGHT_SHIFT
		|| key == KEY_LEFT_ALT || key == KEY_RIGHT_ALT
		|| key == KEY_LEFT_SUPER || key == KEY_RIGHT_SUPER);
}

static void	build_keys_path(char *dst, size_t cap)
{
	const char	*dir;

	dir = GetApplicationDirectory();
	if (dir && dir[0])
		snprintf(dst, cap, "%skeys.cfg", dir);
	else
		snprintf(dst, cap, "keys.cfg");
}

static bool	keybind_save_persistent(const t_key_config *cfg)
{
	char	path[512];

	if (!cfg)
		return (false);
	build_keys_path(path, sizeof(path));
	save_key_config(path, (t_key_config *)cfg);
	save_key_config("keys.cfg", (t_key_config *)cfg);
	return (true);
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
