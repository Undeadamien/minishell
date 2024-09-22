/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils3.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eviala <eviala@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/22 13:31:52 by eviala            #+#    #+#             */
/*   Updated: 2024/09/22 13:31:53 by eviala           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishel.h"

int	ft_retrieve_last_arg(t_data *data)
{
	ft_printf(2, "nice ?\n");
	char (*value) = NULL;
	if (!data || !data->cmd)
		return (0);
	t_cmd *(curr) = ft_cmd_last(data->cmd);
	int(i) = 0;
	while (curr->cmd_param[i] && curr->cmd_param[i + 1])
		i++;
	if (i == 0 && curr->path)
		value = ft_strjoin("_=", curr->path);
	else
		value = ft_strjoin("_=", curr->cmd_param[i]);
	if (!value)
		return (0);
	ft_printf(2, "value : %s\n", value);
	ft_export_one(&data->env, &data->export, value);
	free(value);
	return (1);
}
