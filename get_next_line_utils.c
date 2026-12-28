/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kzin-min <kzin-min@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 03:41:29 by kzin-min          #+#    #+#             */
/*   Updated: 2026/12/29 05:00:18 by kzin-min         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

int	ft_strlen(char *s)
{
	int	len;

	if (!s || !*s)
		return (0);
	len = 0;
	while (s[len])
		len++;
	return (len);
}

// returns mem allocated `stash + buffer`.
// returns NULL on !stash, !buffer and out of mem.
// frees both.
char	*ft_strjoin_free(char *stash, char *buffer)
{
	char	*rtn;
	int		slen;
	int		blen;
	int		i;

	slen = ft_strlen(stash);
	blen = ft_strlen(buffer);
	rtn = malloc(slen + blen + 1);
	if (!rtn)
	{
		free(buffer);
		free(stash);
		return (NULL);
	}
	i = -1;
	while (++i < slen)
		rtn[i] = stash[i];
	i = -1;
	while (++i < blen)
		rtn[slen + i] = buffer[i];
	rtn[slen + blen] = '\0';
	free(buffer);
	free(stash);
	return (rtn);
}

char	*ft_chrstr(char *s, int c)
{
	if (!s || !*s)
		return (NULL);
	while (*s)
	{
		if (*s == (char)c)
			return (s);
		++s;
	}
	return (NULL);
}
