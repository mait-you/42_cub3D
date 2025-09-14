/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_allocate.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mait-you <mait-you@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/26 16:34:35 by mait-you          #+#    #+#             */
/*   Updated: 2025/09/14 10:56:23 by mait-you         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_ALLOCATE_H
# define FT_ALLOCATE_H

# include <unistd.h>
# include <stdlib.h>

# undef ERR_MALLOC_FAILED
# define ERR_MALLOC_FAILED ": \e[1;33mALLOCATION\e[90m: malloc failed\e[0m\n"

typedef struct s_program			t_program;
typedef struct s_allocation_node	t_allocation_node;
typedef enum e_action				t_action;

struct s_allocation_node
{
	void				*ptr;
	t_allocation_node	*next;
};

enum e_action
{
	INIT,
	ALLOCATE,
	FREE_ALL,
	FREE_ONE,
	ADD_TO_TRACK,
};

void	*ft_allocate(size_t size, t_action action, void *ptr);

void	*allocate_ptr(t_program *prog, t_allocation_node **head, size_t size);
void	*free_all(t_allocation_node **head);
void	*free_specific(t_allocation_node **head, void *ptr);
void	*add_to_tracking(t_program *prog, t_allocation_node **head, void *ptr);

void	*ft_memset_sa(void *b, int c, size_t len);
void	*ft_calloc_sa(size_t size);
void	ft_putstr_fd_sa(char *s, int fd);

int		cleanup_exit(t_program *prog, int exit_code);

#endif
