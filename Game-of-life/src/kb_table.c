/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   kb_table.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 17:09:02 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 21:59:17 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

t_kb_display_layout	g_kb_layout = KB_LAYOUT_AUTO;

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
