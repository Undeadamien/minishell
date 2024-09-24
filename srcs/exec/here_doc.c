/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   here_doc.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eviala <eviala@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/18 12:04:23 by eviala            #+#    #+#             */
/*   Updated: 2024/09/24 13:57:18 by eviala           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	handle_sigint_child(int signum)
{
	if (signum == SIGINT)
		exit(130);
}

static bool	read_heredoc(t_data *data, char *limiter, int fd)
{
	char *buf;

	signal(SIGINT, &handle_sigint_child);
	while (1)
	{
		buf = readline("\033[1;93mheredoc>\033[0m ");
		if (!buf)
		{
			ft_printf(2, "minishell: warning: here-document at line 1 delimited"
				" by end-of-file (wanted '%s')\n", limiter);
			break ;
		}
		if (ft_strncmp(limiter, buf, ft_strlen(limiter) + 1) == 0)
		{
			free(buf);
			break ;
		}
		if (!ft_expand(&buf, data))
		{
			free(buf);
			return (false);
		}
		ft_printf(fd, "%s\n", buf);
		free(buf);
	}
	return (true);
}

int	here_doc(t_data *data, char *limiter)
{
	int		status;

	int (fd) = open(".heredoc.tmp", O_CREAT | O_WRONLY | O_TRUNC, 0644);
	if (fd < 0)
		return (ft_error("Failed to create temp file"), -1);
	pid_t (pid) = fork();
	if (pid < 0)
		return (close(fd), -1);
	if (pid == 0)
	{
		if (!read_heredoc(data, limiter, fd))
		{
			close(fd);
			free_everything(data, "Erreur expand", 1);
		}
		close(fd);
		free_everything_heredoc(data, NULL, 0);
	}
	waitpid(pid, &status, 0);
	close(fd);
	g_signal = WEXITSTATUS(status);
	if (WIFEXITED(status) && WEXITSTATUS(status) != 0)
		return (unlink(".heredoc.tmp"), -1);
	fd = open(".heredoc.tmp", O_RDONLY);
	if (fd < 0)
		return (unlink(".heredoc.tmp"), -1);
	unlink(".heredoc.tmp");
	return (fd);
}
