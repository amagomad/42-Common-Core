/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   char.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amagomad <amagomad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/23 19:00:57 by amagomad          #+#    #+#             */
/*   Updated: 2025/01/26 19:47:22 by amagomad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CHAR_H
# define CHAR_H

# include <stdlib.h>
# include <stdbool.h>

char			*ft_substr(const char *s, unsigned int start, size_t len);
char			*ft_strcpy(char *dest, const char *src);
char			*ft_strjoin(const char *s1, const char *s2);
char			*ft_strtrim(char const *s1, char const *set);
char			*ft_substr(const char *s, unsigned int start, size_t len);
int				ft_strcmp(const char *s1, const char *s2);
char			*ft_strchr(const char *str, int c);
int				ft_charinstr(const char *s, int c);
char			*append_char(char *old_str, char c);
char			*ft_strdup(const char *s);
size_t			ft_strlcat(char *dest, const char *src, size_t size);
size_t			ft_strlcpy(char *dest, const char *src, size_t size);
unsigned int	ft_strlen(char *str);
int				ft_strncmp(const char *str1, const char *str2, size_t n);
char			*ft_strnstr(const char *big, const char *little, size_t len);
char			*ft_strrchr(const char *str, int c);
void			ft_striteri(char *s, void (*f)(unsigned int, char *));
char			*ft_strmapi(char const *s, char (*f)(unsigned int, char));
char			**ft_split(const char *s, char c);
int				ft_tolower(int c);
int				ft_toupper(int c);
char			*ft_strjoin_free(char *s1, char *s2, \
	bool free_s1, bool free_s2);

#endif