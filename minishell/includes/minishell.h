/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amagomad <amagomad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/27 19:03:44 by amagomad          #+#    #+#             */
/*   Updated: 2025/01/27 19:03:46 by amagomad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <fcntl.h>
# include <stdarg.h>
# include <stdio.h>
# include <unistd.h>
# include <stdlib.h>
# include <limits.h>
# include <stdbool.h>
# include <signal.h>
# include <string.h>
# include <dirent.h>
# include <termios.h>
# include <errno.h>
# include <curses.h>
# include <term.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <sys/stat.h>
# include <sys/ioctl.h>
# include <readline/readline.h>
# include <readline/history.h>
# include "../lib/includes/libft.h"

# define INPUT		1	//"<"
# define HEREDOC	2	//"<<"
# define TRUNC		3	//">"
# define APPEND		4	//">>"
# define PIPE		5	//"|"
# define CMD		6
# define ARG		7

# define ERR_MALLOC	"malloc error\n"
# define ERR_PIPE	"pipe error\n"
# define ERR_FORK	"fork error\n"

# define EXT_MALLOC	1
# define EXT_PIPE	1
# define EXT_FORK	1

extern pid_t	g_pid_signal;

typedef struct s_token
{
	char			*str;
	int				type;
	bool			single_quote;
	bool			heredoc_delim;
	bool			quoted_delim;
	struct s_token	*next;
}	t_token;

typedef struct s_cmd
{
	bool			skip_cmd;
	int				infile;
	int				outfile;
	char			**args;	
	t_token			*redir_tokens;
	struct s_cmd	*next;
}	t_cmd;

typedef struct s_env
{
	char			*key;
	bool			equal;
	char			*value;
	struct s_env	*next;
}	t_env;

typedef struct s_all
{
	t_env	*env;
	t_cmd	*cmd;
	t_token	*token;
	int		exit_code;
	bool	parse_error;
	int		pipe[2];
}	t_all;

typedef struct s_execinfo
{
	int		*p_in;
	int		*p_out;
	char	**env_array;
	char	*cmd_path;
	int		first;
	int		last;
}	t_execinfo;

typedef struct s_parse_state
{
	bool	in_single_quote;
	bool	in_double_quote;
	bool	token_in_single_quote;
	bool	parse_error;
	bool	expect_cmd;
}	t_parse_state;

typedef struct s_expand
{
	char		*ns;
	int			i;
	const char	*str;
	t_env		*env;
	int			exit_code;
}	t_expand;

typedef struct s_redir_args
{
	t_cmd	**curr;
	t_cmd	**head_cmd;
	t_cmd	**prev;
	t_token	**tk;
	t_all	*all;
}	t_redir_args;

typedef struct s_proc_args
{
	t_token		**tk;
	t_cmd		**current;
	t_cmd		**head_cmd;
	t_cmd		**prev;
	t_all		*all;
}	t_proc_args;

typedef struct s_heredoc_ctx
{
	char	*delim;
	bool	do_expand;
	t_env	*env;
	int		exit_code;
}	t_heredoc_ctx;

typedef struct s_parse_ctx
{
	char			*line;
	bool			*pe;
	t_token			*head;
	t_token			*tail;
	char			*cur_str;
	bool			redir_encountered;
	t_parse_state	st;
}	t_parse_ctx;

	// exec/exec.c

bool	exec(t_all *all);
pid_t	run_pipeline_cmd(t_all *all, t_cmd *cmd, int i, int count);
char	*cmd_exec_prep(t_all *all, t_cmd *cmd, char ***env_array);
void	exec_child(t_all *all, t_cmd *cmd, t_execinfo info);

	// exec/exec_single.c

void	run_parent_process(t_all *all, pid_t pid);
bool	handle_builtin(t_all *all);
bool	handle_non_builtin(t_all *all);
bool	exec_single(t_all *all);

	// exec/exec_single_2.c

bool	setup_cmd_path_env(t_all *all, char **cmd_path, char ***env_array);
void	run_child_process(t_all *all, char *cmd_path, char **env_array);

	// exec/exec_pipe.c

bool	exec_pipeline(t_all *all, int count);

	// exec/exec_child.c

void	handle_pipe_input(t_execinfo *info);
void	handle_pipe_output(t_execinfo *info);
void	handle_infile(t_cmd *cmd);
int		handle_outfile(t_cmd *cmd);
void	restore_stdout(int saved_stdout);

	// exec/exec_utils.c

bool	is_builtin(char *cmd);
bool	builtin_exec(t_all *all);

	// exec/exec_utils_2.c

char	*find_command_path(char *cmd, t_env *env);

	// parse/parsing.c

t_cmd	*build_cmds(t_token *tokens, t_all *all);
void	parse_line(t_all *all, char *line);
bool	alloc_new_cmd_if_needed(t_redir_args *r);
bool	add_cmd_redir(t_redir_args *r);
bool	is_syntax_error_pipe(t_all *all, t_token *tk);

	// parse/parsing_quotes.c

t_token	*tokenize_with_quotes(char *line, bool *parse_error, \
	t_env *env, int exit_code);
char	*expand_vars_in_string(const char *str, t_env *env, int exit_code);
char	*append_char_local(char *s, char c);

	// parse/utils_parsing.c

void	change_envv(char **str, t_env *env);
void	env_key_to_val(char **str, int i, t_env *env);

	// handle/signals.c

void	handle_sigint(int sig);
bool	handle_ctrl_d(char *line);
void	init_signals(void);

	// handle/signals_2.c

void	handle_sigquit(int sig);
void	ignore_parent_signals(void);
void	default_child_signals(void);

	// handle/free.c

void	ft_free(t_all *all);
void	handle_cmd(t_cmd *cmd);
void	handle_env(t_env *env);
void	handle_token(t_token *token);
bool	handle_tabs(char **env_array, char *cmd_path);

	// handle/error.c

int		exit_error(t_all *all, char *what, char *why);

	// handle/redirections.c

bool	handle_redirections(t_cmd *cmd, t_env *env, int exit_code);
void	read_heredoc_lines(int write_end, t_heredoc_ctx *ctx);
bool	do_heredoc_for_token(t_cmd *cmd, t_token *delim_token, \
	t_env *env, int exit_code);

	// utils/utils.c

void	close_env_array(char **env_array);
void	ft_lstadd_back(t_env **list, t_env *new);
bool	is_ev_name_okay(char *str);
void	init_data(t_all *all, int ac, char **av, char **env);
void	copy_var_name(char **str_ptr, char *var_name);

	//utils/utils_2.c

bool	full_is_space(char c);
bool	handle_arg_tokens(t_redir_args *r, t_cmd *tmp_cmd);
t_token	*create_token_local(char *str, int type);
void	add_token_to_list(t_token **head, t_token **tail, t_token *newt);
void	finalize_current_token(t_token **h, t_token **t, \
		char **c, t_parse_state *st);

	//utils/utils_3.c

t_cmd	*create_new_command(void);
int		count_args(char **args);
bool	copy_old_args(char **dest, char **src, int count);
bool	duplicate_new_arg(char **dest, const char *arg, int index);
bool	add_argument_to_command(t_cmd *current, const char *arg);

	// utils_4.c

bool	add_cmd_arg(t_cmd *current, char *str);
bool	add_redirection_to_command(t_cmd *current, t_token *redir_token);
bool	check_heredoc_next_token(t_redir_args *r);
void	mark_heredoc_flags(t_token *tk);
bool	process_heredoc_redir(t_redir_args *r);

	// utils_5.c 

void	set_redir_args(t_redir_args *r, t_proc_args *p);
bool	process_pipe(t_proc_args *p);
bool	process_cmd(t_proc_args *p);
bool	process_arg(t_proc_args *p);
bool	process_redir(t_redir_args *r);

	// utils/utils_6.c

bool	handle_pipe_token(t_cmd **current, t_all *all, t_token *tk);
bool	handle_cmd_token(t_cmd **current, t_cmd **head_cmd, \
		t_cmd **prev, t_token *tk);
bool	handle_arg_token(t_cmd *current, t_token *tk);
bool	process_token(t_proc_args *p);

	// utils/utils_7.c

char	*expand_vars_in_string(const char *str, t_env *env, int exit_code);

	// utils/utils_8.c

char	*append_char_local(char *s, char c);

	// utils/utils_9.c

char	*remove_sentinels(char *str);
char	*get_env2(t_env *env, const char *name);
char	*g_expand_exitcode(char *ns, int *i, int exit_code);
void	replace_env_variables(t_env *env, t_token *head, int exit_code);

	// utils/utils_10.c

void	init_parse_ctx(t_parse_ctx *ctx, char *line, bool *pe);
bool	handle_single_quote(t_parse_ctx *ctx);
bool	handle_double_quote(t_parse_ctx *ctx);
bool	handle_quotes_content(t_parse_ctx *ctx);

	//utils/utils_11.c

bool	handle_spaces(t_parse_ctx *ctx);
bool	handle_pipe(t_parse_ctx *ctx);
bool	handle_redirection(t_parse_ctx *ctx);
bool	handle_regular_char(t_parse_ctx *ctx);
bool	check_unclosed_quotes(t_parse_ctx *ctx);

	// utils/env_utils.c

void	malloc_env(t_env **envp, char *line);
void	init_env(t_env **list, char **env);
char	**env_to_array(t_all *all);
char	*get_env_value(char *key, char **env);
char	*replace_env_vars(char *str, char **env);
void	init_node(t_env **new_node, char *env_str);
void	extract_key_value(t_env *node, char *env_str);

	// builtin

int		ft_env(t_all *all);
int		ft_pwd(void);
int		ft_echo(t_all **all);
int		ft_unset(t_all *all);
int		ft_cd(t_all *all);
int		ft_export(t_all *all);
int		ft_exit(t_all *all);

	// export_utils

t_env	**env_to_struct_array(t_env *env, int *size);
void	sort_env_array(t_env **array, int size);
void	print_exported(t_env **array, int size);
void	exec_noarg(t_all *all);
int		find_equal_sign(const char *s);

	// export_utils_2.c 

int		update_existing(t_env *env, char *k, char *v);
void	add_new_env_node(t_env **env, char *k, char *v);
void	add_or_update_env(t_env **env, char *k, char *v);
char	*get_env_key(const char *str);
char	*get_env_value2(const char *str);

	// cd_utils.c 

void	change_old_pwd(t_env *env, char *new);
void	change_pwd(t_env *env, char *new);
char	*get_home(t_env *env);
char	*handle_function(t_all *all);
char	*cd_home(t_all *all, char *old_pwd);

char	*append_char_local(char *s, char c);
char	*remove_sentinels(char *str);
char	*get_env2(t_env *env, const char *name);
char	*g_expand_exitcode(char *ns, int *i, int exit_code);
void	replace_env_variables(t_env *env, t_token *head, int exit_code);
t_token	*finish_tokenization(t_token **h, t_token **t, \
	char **c, t_parse_state *st);
t_token	*read_line_loop(char *line, bool *pe);
t_token	*tokenize_with_quotes(char *line, bool *parse_error, \
		t_env *env, int exit_code);

#endif
