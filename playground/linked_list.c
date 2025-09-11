#include <stdio.h>
#include <readline/readline.h>
#include <stdlib.h>
#include <string.h>

typedef struct s_list_of_cats
{
	char					*name;
	struct s_list_of_cats	*next;
}	t_list_of_cats;


t_list_of_cats	*append(char *name, t_list_of_cats *cats)
{
	t_list_of_cats	*new_cat;
	t_list_of_cats	*first;

	first = cats;
	new_cat = malloc(sizeof(t_list_of_cats));
	new_cat->name = strdup(name);
	new_cat->next = NULL;
	if (!cats)
		return (new_cat);
	while (cats->next)
		cats = cats->next;
	cats->next = new_cat;
	return (first);
}

void	list_cats(t_list_of_cats *cats)
{
	while (cats->next)
	{
		printf("%s, ", cats->name);
		cats = cats->next;
	}
	printf("%s", cats->name);
}

t_list_of_cats	*remove_the_cat(t_list_of_cats *cats, t_list_of_cats *cat_next_to_tampere_cat)
{
	t_list_of_cats	*onnibus;
	
	onnibus = cat_next_to_tampere_cat->next;
	cat_next_to_tampere_cat->next = onnibus->next;
	free(onnibus);
	return (cats);
}

t_list_of_cats	*remove_first_cat(t_list_of_cats *cats)
{
	t_list_of_cats	*out;

	out = cats->next;
	free(cats);
	return (out);
}

void	which_cat_is_moving(t_list_of_cats *cats)
{
	char			*the_cat;
	t_list_of_cats	*find;

	the_cat = readline("\nWho's gonna move to Tampere? ");
	find = cats;
	while (find->next)
	{
		if (!strcmp(find->name, the_cat))
		{
			cats = remove_first_cat(cats);
			list_cats(cats);
			return ;
		}
		if (find->next && !strcmp(find->next->name, the_cat))
		{
			remove_the_cat(cats, find);
			list_cats(cats);
			return ;
		}
		if (find->next)
			find = find->next;
	}
	printf("There's no cat named %s! \n", the_cat);
	
}

int	main(void)
{
	char *the_line;
	t_list_of_cats *cats;

	cats = NULL;
	// cats->next = NULL;
	while (1)
	{
		the_line = readline("\n\nWhat is this cat called? ");
		if (!strcmp(the_line, "oh no"))
		{
			which_cat_is_moving(cats);
			continue ;
		}
		cats = append(the_line, cats);
		list_cats(cats);
	}
}

/*
* you need to compile with -lreadline
* */
