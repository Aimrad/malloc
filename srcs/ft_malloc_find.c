/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_malloc_find.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gtoure <gtoure@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 11:30:01 by gtoure            #+#    #+#             */
/*   Updated: 2026/12/22 11:30:02 by gtoure           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_malloc.h"

static t_bloc	*find_in_small_zone(void *ptr, t_zone *zone)
{
	t_bloc	*block;
	char	*zone_end;
	char	*user_ptr;

	block = (t_bloc *)((char *)zone + sizeof(t_zone));
	zone_end = (char *)zone + zone->size;
	while ((char *)block < zone_end)
	{
		user_ptr = (char *)block + sizeof(t_bloc);
		if (!block->is_free && user_ptr == (char *)ptr)
			return (block);
		if (block->size < sizeof(t_bloc)
			|| (char *)block + block->size > zone_end)
			return (NULL);
		block = (t_bloc *)((char *)block + block->size);
	}
	return (NULL);
}

static t_bloc	*find_in_zone(void *ptr, t_zone *zone)
{
	t_bloc	*block;
	char	*user_ptr;

	block = (t_bloc *)((char *)zone + sizeof(t_zone));
	if (zone->type != LARGE)
		return (find_in_small_zone(ptr, zone));
	user_ptr = (char *)block + sizeof(t_bloc);
	if (!block->is_free && user_ptr == (char *)ptr)
		return (block);
	return (NULL);
}

t_bloc	*find_bloc_in_zones(void *ptr, t_zone **found_zone)
{
	t_zone	*zone;
	t_bloc	*block;

	zone = g_zone;
	*found_zone = NULL;
	while (zone)
	{
		block = find_in_zone(ptr, zone);
		if (block)
		{
			*found_zone = zone;
			return (block);
		}
		zone = zone->next;
	}
	return (NULL);
}