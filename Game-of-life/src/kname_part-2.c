/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   kname_part-2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: le-glitch <le-glitch@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 17:12:01 by le-glitch         #+#    #+#             */
/*   Updated: 2026/12/26 17:13:10 by le-glitch        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

static const char	*kname_fn(int k, char *buf)
{
	if (k >= KEY_F1 && k <= KEY_F12)
	{
		snprintf(buf, 16, "F%d", k - KEY_F1 + 1);
		return (buf);
	}
	snprintf(buf, 16, "#%d", k);
	return (buf);
}

static const char	*kname_alnum(int k, char *buf, bool azerty)
{
	if (k >= KEY_A && k <= KEY_Z)
	{
		if (azerty)
			buf[0] = kname_azerty_letter(k);
		else
			buf[0] = (char)('A' + (k - KEY_A));
		buf[1] = '\0';
		return (buf);
	}
	if (k >= KEY_ZERO && k <= KEY_NINE)
	{
		snprintf(buf, 16, "%d", k - KEY_ZERO);
		return (buf);
	}
	return (NULL);
}

const char	*kname(int k)
{
	static char	buf[16];
	const char	*r;
	bool		azerty;

	if (k == KEY_NULL)
		return ("NONE");
	azerty = kb_is_azerty_active();
	r = kname_alnum(k, buf, azerty);
	if (!r)
		r = kname_mod(k);
	if (!r)
		r = kname_sided_mod(k);
	if (!r)
		r = kname_arrow_and_pad(k);
	if (!r)
		r = kname_punct(k, buf, azerty);
	if (r)
		return (r);
	return (kname_fn(k, buf));
}
