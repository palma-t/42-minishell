/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pde-told <pde-told@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/09 13:44:00 by pde-told          #+#    #+#             */
/*   Updated: 2026/02/16 12:04:22 by pde-told         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SIGNALS_H
# define SIGNALS_H

void	init_signals(void);
void	parent_signals(void);
void	child_signals(void);
void	heredoc_signals(void);
void	signal_handler(int sig);
void	print_signals(int ret);

#endif