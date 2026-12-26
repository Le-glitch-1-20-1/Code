/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   kb_api-2.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 17:05:17 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 17:06:04 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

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
