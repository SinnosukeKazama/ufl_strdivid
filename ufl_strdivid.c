#include <unistd.h>
#include <stdlib.h>

//math
int	ufl_max(int a, int b)
{
	if (a > b)
		return (a);
	return (b);
}

//string

int	ufl_strlen(char *s)
{
	int	i;

	i = -1;
	while (s[++i] != '\0');
	return (i);
}

void	ufl_putchar(char c)
{
	write(1, &c, 1);
}

void	ufl_putstr(char	*s)
{
	if (*s == '\0')
		return ;
	else
	{
		ufl_putchar(s[0]);
		ufl_putstr(&s[1]);
	}
}
/*
return: lenge of string untill end 
example:
str = "AAABXXX", end = 'B'
	return = 3
*/
int	ufl_strlen_to(char end, char *str)
{
	int	i;

	i = 0;
	while (str[i] != '\0')
	{
		++i;
		if (str[i] == end)
			break;
	}
	return(i);
}

void	ufl_strcpy(char *dest, char *src)
{
	int	i;

	i = 0;
	while (src[i] != '\0')
	{
		dest[i] = src[i];
		++i;
	}
}
//src[len - 1]までコピー
void	ufl_strcpy_to(int len,char *dest, char *src)
{
	int	i;

	i = 0;
	while (src[i] != '\0' && i < len)
	{
		dest[i] = src[i];
		++i;
	}
}
void	ufl_strcpy_2d(int row, char **dest, char **src)
{
	int	i;

	i = 0;
	while (i < row)
	{
		ufl_strcpy(dest[i], src[i]);
		++i;
	}
}
//allocate
char	*ufl_char_calloc(int en, char c)
{
	char	*p;
	int	i;

	p = malloc(sizeof(char) * en);
	if (!p)
		return (NULL);
	i = -1;
	while (++i < en)
	p[i] = c;
	return (p);
}

char	**ufl_char_calloc_2d(int row, int col, char c)
{
	char	**p;
	int	i;
	p = malloc(sizeof(char) * row);
	if (!p)
		return (NULL);
	i = 0;
	while (i < row)
	{
		p[i] = ufl_char_calloc(col, c);
		if (!p)
			return (NULL);
		++i;
	}
	return (p);
}
void	free_2d(int row, char **p)
{
	int	i;

	i = 0;
	while (i < row)
	{
		free(p[i]);
		++i;
	}
	free(p);
}

char	**ufl_strdivid(char *src, char end)
{
	char **dest;
	int i;
	int row;
	int col;

	i = 0;
	row = 1;
//col := bytesize of dest[i]'s array.
	col = 0;
//if src[0...] are end, skip untill not end.
	while (src[i] == end)
		++i;
	col = ufl_strlen_to(end, &src[i]) + 2;
	dest = ufl_char_calloc_2d(row, col, '\0');
	if (!dest)
		return (NULL);

	ufl_strcpy_to(col - 1, dest[0], &src[i]);
	while (src[i] != '\0')
	{
		if (src[i] == end)
		{
			char	**tmp;
			tmp = ufl_char_calloc_2d(row, col, '\0');
			ufl_strcpy_2d(row, tmp, dest);
			free_2d(row, dest);
			++row;
			col = ufl_max(col, ufl_strlen_to(end, &src[i+1])+2);
			dest = ufl_char_calloc_2d(row,col, '\0');
			ufl_strcpy_2d(row - 1 , dest, tmp);
			free_2d(row - 1,tmp);
			if (src[i + 1] == '\0')
				return (dest);
			ufl_strcpy_to(col -1, dest[row - 1], &src[i+1]);
		}
		++i;
	}
	return (dest);
}
/*for test.
int main(void)
{
	char	*s = "xxxIxAMxMAN.";
	
	char	**d = ufl_strdivid(s, 'x');
	int	i;

	i = 0;
	while (i < 3)
	{
		ufl_putchar('<');
		ufl_putstr(d[i]);
		ufl_putstr(">\n");
		++i;
	}
	return (0);
}*/
