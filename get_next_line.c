/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kzin-min <kzin-min@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 02:55:12 by kzin-min          #+#    #+#             */
/*   Updated: 2026/12/29 05:00:31 by kzin-min         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

// - grows the stash for large buffer sizes.
static char	*read_to_stash(int fd, char *stash, size_t size)
{
	char	*buf;
	ssize_t	n;

	while (!ft_chrstr(stash, '\n'))
	{
		buf = malloc(size + 1);
		n = read(fd, buf, size);
		if (n < 0)
		{
			free(buf);
			free(stash);
			return (NULL);
		}
		if (n == 0)
		{
			free(buf);
			break ;
		}
		buf[n] = '\0';
		stash = ft_strjoin_free(stash, buf);
		if (!stash)
			break ;
		size *= 2;
	}
	return (stash);
}

// - returns mem allocated line.
// - loop until I find the first \n.
static char	*extract_line(char *stash)
{
	char	*rtn;
	int		len;
	int		i;

	len = 0;
	while (stash[len] && stash[len] != '\n')
		++len;
	if (stash[len] == '\n')
		++len;
	rtn = malloc(len + 1);
	if (!rtn)
		return (NULL);
	i = -1;
	while (++i < len)
		rtn[i] = stash[i];
	rtn[len] = '\0';
	return (rtn);
}

// - find \n in stash.
// - if there is nothing at or after \n free the stash, return NULL.
// - else, get strlen after \n and malloc it.
// - put the rest into the new rtn and free the old stash.
static char	*move_stash(char *stash)
{
	char	*nl;
	char	*rtn;
	int		i;

	nl = ft_chrstr(stash, '\n');
	if (!nl || *(nl + 1) == '\0')
	{
		free(stash);
		return (NULL);
	}
	++nl;
	rtn = malloc(ft_strlen(nl) + 1);
	if (!rtn)
	{
		free(stash);
		return (NULL);
	}
	i = -1;
	while (nl[++i])
		rtn[i] = nl[i];
	rtn[i] = '\0';
	free(stash);
	return (rtn);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	stash = read_to_stash(fd, stash, BUFFER_SIZE);
	if (!stash)
		return (NULL);
	line = extract_line(stash);
	if (!line)
	{
		free(stash);
		stash = NULL;
		return (NULL);
	}
	stash = move_stash(stash);
	return (line);
}
