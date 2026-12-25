/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   keybind_persist.h                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 18:25:08 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/25 11:11:51 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef KEYBIND_PERSIST_H
# define KEYBIND_PERSIST_H

# include "main.h"
# include "config.h"
# include "ui.h"

bool	keybind_save_persistent(const t_key_config *cfg);
int		keybind_capture_step(t_key_config *cfg, int *wait_idx);
int		keybind_find_conflict(const t_key_config *cfg, int idx);
void	keybind_reset_defaults(t_key_config *cfg);
bool	keybind_uses_ctrl_offset(int offset);
bool	is_sided_modifier_key(int key);

#endif
