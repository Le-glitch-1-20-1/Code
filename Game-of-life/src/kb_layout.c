/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   kb_layout.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 17:06:16 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 17:08:43 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

static const char	*lookup_key_name(int k, const int *keys,
	const char *const *names, int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		if (keys[i] == k)
			return (names[i]);
		i++;
	}
	return (NULL);
}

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

static bool	env_matches_azerty(void)
{
	const char	*env;

	env = getenv("XKB_DEFAULT_LAYOUT");
	if (env && (strstr(env, "fr") || strstr(env, "be")))
		return (true);
	env = getenv("LC_ALL");
	if (!env || !env[0])
		env = getenv("LANG");
	if (env && (strstr(env, "fr_FR") || strstr(env, "fr_BE")))
		return (true);
	return (false);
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

bool	kb_is_azerty_active(void)
{
	if (g_kb_layout == KB_LAYOUT_AZERTY)
		return (true);
	if (g_kb_layout == KB_LAYOUT_QWERTY)
		return (false);
	if (env_matches_azerty())
		return (true);
	if (kb_layout_from_cmd("setxkbmap -query 2>/dev/null"))
		return (true);
	return (true);
}
