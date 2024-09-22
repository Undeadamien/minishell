/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils3.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eviala <eviala@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/22 13:31:52 by eviala            #+#    #+#             */
/*   Updated: 2024/09/22 14:13:37 by dtrala           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_export_last_arg(t_data *data)
{
	char (*value) = NULL;
	if (!data || !data->token)
		return (0);
	t_token *(curr) = ft_token_last(&data->token);
	value = ft_strjoin("_=", curr->str);
	if (!value)
		return (0);
	ft_printf(1, "export_last_arg: %s\n", value);
	ft_export_one(&data->env, &data->export, value);
	free(value);
	return (1);
}

int	ft_export_last_cmd(t_data *data)
{
	char (*value) = NULL;
	if (!data || !data->cmd)
		return (0);
	t_cmd *(curr) = ft_cmd_last(&data->cmd);
	value = ft_strjoin("_=", curr->path);
	if (!value)
		return (0);
	ft_printf(1, "export_last_cmd: %s\n", value);
	ft_export_one(&data->env, &data->export, value);
	free(value);
	return (1);
}
