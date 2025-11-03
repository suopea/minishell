/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_messages.h                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ssuopea <ssuopea@student.hive.fi>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 15:21:04 by ssuopea           #+#    #+#             */
/*   Updated: 2025/09/21 15:23:18 by ssuopea          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ERROR_MESSAGES_H
# define ERROR_MESSAGES_H

# define SYNTAX_EMPTY "say something"
# define SYNTAX_ONLY_OPERATORS "I have no words"
# define SYNTAX_START_PIPE "can't start with a pipe"
# define SYNTAX_END_PIPE "can't end with a pipe"
# define SYNTAX_TWO_PIPES "two pipes in a row"
# define SYNTAX_OPERATORS_ROW "two operatooooooors dun dun duu didi du twooooo \
ooo ... operators in a row"
# define SYNTAX_REDIRECT_TO_PIPE "can't redirect to a pipe"
# define SYNTAX_END_REDIRECT "bash has the patience to wait for your redirect, \
minishell doesn't"
# define SYNTAX_UNCLOSED "don't leave me hanging"

# define EXEC_NO_COMMAND "command not found"
#endif
