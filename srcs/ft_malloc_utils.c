/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_malloc_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gtoure <gtoure@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 11:29:48 by gtoure            #+#    #+#             */
/*   Updated: 2026/12/22 11:29:49 by gtoure           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_malloc.h"

bool check_size_overflow(size_t first, size_t second)
{
	size_t left = SIZE_MAX - first;
	if (second > left)
		return false;
	return true;
}

size_t get_data_size(t_type type)
{
	if (type == TINY)
		return 100 * (TINY_MAX + sizeof(t_bloc));
	return 100 * (SMALL_MAX + sizeof(t_bloc));
}

static size_t round_up_size(size_t size)
{
	size_t max = _Alignof(max_align_t);
	size_t	left_for_round_up;

	if (size % max != 0)
	{
		left_for_round_up = max - (size % max);
		if (!check_size_overflow(size, left_for_round_up))
			return 0;
		else
			size += left_for_round_up;
	}
	return size;
}

t_bloc *split_block(t_bloc *bloc, size_t size)
{
	size_t aligned_size = round_up_size(size);

	if (!check_size_overflow(aligned_size, sizeof(t_bloc)))
	return NULL;

	size_t total_occupied = aligned_size + sizeof(t_bloc);

	if (bloc->size - total_occupied <= sizeof(t_bloc))
	{
		bloc->is_free = 0;
		bloc->requested_size = size;
		return NULL;
	}
	t_bloc *new_free_bloc = (t_bloc *)((char *)bloc + total_occupied);
	new_free_bloc->is_free = 1;
	new_free_bloc->size = bloc->size - total_occupied;
	new_free_bloc->requested_size = 0;
	bloc->is_free = 0;
	bloc->size = total_occupied;
	bloc->requested_size = size;
	return new_free_bloc;
}

void insert_bloc(t_zone *zone, t_bloc *insert)
{
	t_bloc *curr = zone->free_list;
	t_bloc *prev = NULL;

	if (!curr)
	{
		zone->free_list = insert;
		insert->next = NULL;
		return ;
	}
	while (curr && (uintptr_t)insert > (uintptr_t)curr)
	{
		prev = curr;
		curr = curr->next;
	}
	if (prev == NULL)
	{
		insert->next = zone->free_list;
		zone->free_list = insert;
	}
	else
	{
		insert->next = curr;
		prev->next = insert;
	}
}

static t_bloc *find_in_zone(t_zone *zone, size_t size)
{
	t_bloc *prev = NULL;
	t_bloc *curr = zone->free_list;

	if (!check_size_overflow(size, sizeof(t_bloc)))
		return NULL;

	while (curr)
	{
		if (curr->is_free && curr->size >= size + sizeof(t_bloc))
		{
			if (prev)
				prev->next = curr->next;
			else
				zone->free_list = curr->next;
			return curr;
		}
		prev = curr;
		curr = curr->next;
	}
	return NULL;
}

t_bloc *find_free_space(size_t size)
{
	t_zone*	curr_zone = g_zone;
	t_bloc*	block = NULL;
	t_bloc*	new_free = NULL;
	t_type	zone_type = get_zone_type(size);

	while (curr_zone)
	{
		if (curr_zone->type == zone_type)
		{
			block = find_in_zone(curr_zone, size);

			if (block)
			{
				new_free = split_block(block, size);

				if (new_free)
					insert_bloc(curr_zone, new_free);
				return block;
			}
		}
		curr_zone = curr_zone->next;
	}
	return NULL;
}
