/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kzin-min <kzin-min@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/09 02:52:29 by kzin-min          #+#    #+#             */
/*   Updated: 2026/12/29 05:00:03 by kzin-min         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <stdlib.h>
# include <unistd.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 23
# endif

// === Main ======
char	*get_next_line(int fd);

// === Helpers ===
char	*ft_chrstr(char *s, int c);
int		ft_strlen(char *s);
char	*ft_strjoin_free(char *stash, char *buffer);

#endif