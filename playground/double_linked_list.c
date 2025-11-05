#include <readline/readline.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct s_cat
{
	char			*name;
	struct s_cat	*prev;
	struct s_cat	*next;
}					t_cat;

t_cat	*find_last(t_cat *cats)
{
	if (!cats)
		return (cats);
	while (cats->next)
		cats = cats->next;
	return (cats);
}

t_cat	*find_first(t_cat *cats)
{
	if (!cats)
		return (cats);
	while (cats->prev)
		cats = cats->prev;
	return (cats);
}

t_cat	*append(char *name, t_cat *cats)
{
	t_cat	*new_cat;

	new_cat = malloc(sizeof(t_cat));
	new_cat->name = strdup(name);
	new_cat->next = NULL;
	if (!cats)
	{
		new_cat->prev = NULL;
		return (new_cat);
	}
	cats = find_last(cats);
	cats->next = new_cat;
	new_cat->prev = cats;
	return (find_first(cats));
}

void	list_cats(t_cat *cats)
{
	cats = find_first(cats);
	if (!cats)
	{
		printf("no cats :<\n");
		return ;
	}
	while (cats->next)
	{
		printf("%s, ", cats->name);
		cats = cats->next;
	}
	printf("%s", cats->name);
}

t_cat	*find_the_cat(t_cat *cats, char *name)
{
	if (0 == strcmp(cats->name, name))
		return (cats);
	cats = find_first(cats);
	while (cats)
	{
		if (0 == strcmp(cats->name, name))
			return (cats);
		cats = cats->next;
	}
	return (NULL);
}

t_cat	*free_the_lonely_cat(t_cat *cat)
{
	free(cat);
	cat = NULL;
	return (cat);
}

t_cat	*free_the_first_cat(t_cat *cat)
{
	t_cat	*train;

	train = cat;
	cat->next->prev = NULL;
	cat = cat->next;
	free(train);
	train = NULL;
	return (cat);
}

t_cat	*free_the_middle_cat(t_cat *cat)
{
	t_cat	*train;

	train = cat;
	cat->prev->next = train->next;
	cat->next->prev = train->prev;
	cat = cat->prev;
	cat = find_first(cat);
	free(train);
	train = NULL;
	return (cat);
}

t_cat	*free_the_last_cat(t_cat *cat)
{
	t_cat	*train;

	train = cat;
	cat->prev->next = NULL;
	cat = cat->prev;
	free(train);
	train = NULL;
	return (cat);
}

t_cat	*let_the_cat_go(t_cat *cat)
{
	if (!cat->prev && !cat->next)
		return (free_the_lonely_cat(cat));
	if (cat->prev && cat->next)
		return (free_the_middle_cat(cat));
	if (!cat->prev)
		return (free_the_first_cat(cat));
	else if (!cat->next)
		return (free_the_last_cat(cat));
	return (NULL);
}

t_cat	*which_cat_is_going(t_cat *cats)
{
	char	*going;

	going = readline("Who's going? ");
	if (!find_the_cat(cats, going))
	{
		printf("There's no such cat! \n");
		return (cats);
	}
	cats = let_the_cat_go(find_the_cat(cats, going));
	list_cats(cats);
	return (cats);
}

int	main(void)
{
	char	*the_line;
	t_cat	*cats;

	cats = NULL;
	while (1)
	{
		the_line = readline("\n\nWhat is this cat called? ");
		if (!strcmp(the_line, "go play"))
		{
			cats = which_cat_is_going(cats);
			continue ;
		}
		cats = append(the_line, cats);
		list_cats(cats);
	}
}

/*
 * you need to compile with -lreadline
 * */
