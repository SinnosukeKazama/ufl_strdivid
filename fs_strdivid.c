#include <unistd.h>
#include <stdlib.h>

//math
int	fs_max(int a, int b)
{
	if (a > b)
		return (a);
	return (b);
}

//string

void	fs_putchar(char c)
{
	write(1, &c, 1);
}
void	fs_putnum(int n)
{
		long int	ln;

			ln = (long int)n;
				if (ln < 0)
						{
									ln *= -1;
											fs_putchar('-');
												}
					if (ln < 10)
							fs_putchar(ln + '0');
						else
								{
											fs_putnum(ln / 10);
													fs_putnum(ln % 10);
														}
}
int	fs_strlen(char *s)
{
	int	i;

	i = -1;
	while (s[++i] != '\0');
	return (i);
}


void	fs_putstr(char	*s)
{
	int	i;

	i = -1;
	while (s[++i] != '\0')
		fs_putchar(s[i]);
	/*
	if (*s == '\0')
		return ;
	else
	{
		fs_putchar(s[0]);
		fs_putstr(&s[1]);
	}
	*/
}
void	fs_putstr_2d(int row, char **s_2d)
{
	int	i;

	i = -1;
	while (++i < row)
	fs_putstr(s_2d[i]);
}
/*
return: lenge of string untill end 
example:
str = "AAABXXX", end = 'B'
	return = 3
*/
int	fs_strlen_to(char end, char *str)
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

void	fs_strcpy(char *dest, char *src)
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
void	fs_strcpy_to(int endlen,char *dest, char *src)
{
	int	i;

	i = 0;
	while (src[i] != '\0' && i < endlen)
	{
		dest[i] = src[i];
		++i;
	}
}
//endまでコピーする。end含む。
void	fs_strcpy_charto(char end,char *dest,char *src)
{
	int	i;

	i = 0;
	while (src[i] != '\0')
	{
		dest[i] = src[i];
		++i;
		if (src[i] == end)
		{
			dest[i] = src[i];
			break;
		}
	}
}

void	fs_strcpy_2d(int row, char **dest, char **src)
{
	int	i;

	i = 0;
	while (i < row)
	{
		fs_strcpy(dest[i], src[i]);
		++i;
	}
}
void	fs_strcpy_2d_charto(char end, int row, char **dest, char **src)
{
	int	i;

	i = 0;
	while (i < row)
	{
		fs_strcpy_to(end, dest[i], src[i]);
		++i;
	}
}
//allocate
char	*fs_char_calloc(int en, char c)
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

char	**fs_char_calloc_2d(int row, int col, char c)
{
	char	**p;
	int	i;
	p = malloc(sizeof(char *) * row);//20251001：bugの原因。*抜け。
	if (!p)
		return (NULL);
	i = 0;
	while (i < row)
	{
		p[i] = fs_char_calloc(col, c);
		if (!p[i])
			return (NULL);
		++i;
	}
	return (p);
}
void	free_2d(int row, char ***p)
{
	int	i;

	i = 0;
	while (i < row)
	{
		free((*p)[i]);
		++i;
	}
	free(*p);
}
//第3引数は入力指定でなく出力用。よって０が代入されたint*を渡す。
char	**fs_strdivid(char *src, char end, int *row)
{
	char **dest;
	int i;
	int col;

	i = 0;
	*row = 1;
//col := bytesize of dest[i]'s array.
	col = 0;
//if src[0...] are end, skip untill not end.
	while (src[i] == end)
		++i;
	col = fs_strlen_to(end, &src[i]) + 2;
	dest = fs_char_calloc_2d(*row, col, '\0');
	if (!dest)
		return (NULL);

	fs_strcpy_to(col - 1, dest[0], &src[i]);
	while (src[i] != '\0')
	{
		if (src[i] == end)
		{
			char	**tmp;
			tmp = fs_char_calloc_2d(*row, col, '\0');
			if (!tmp)
			{
				fs_putstr("ERROR:tmp is null.");
				return (NULL);
			}
			fs_strcpy_2d(*row, tmp, dest);
			free_2d(*row,&dest);
			++*row;
			col = fs_max(col, fs_strlen_to(end, &src[i+1])+2);
			dest = fs_char_calloc_2d(*row,col, '\0');
			if (!dest)
			{
				fs_putstr("ERROR:dest is null.");
				return (NULL);
			}
			fs_strcpy_2d(*row-1 , dest, tmp);//bug?
			free_2d(*row - 1,&tmp);
			if (src[i + 1] == '\0')
				return (dest);
			fs_strcpy_charto(end, dest[*row - 1], &src[i+1]);
		}
		++i;
	}
	return (dest);
}

int main(void)
{
	char	*s = "A court in southern France has increased by a year the jail term of the only man who challenged his conviction for raping Gisèle Pelicot.The 72-year-old retired grandmother was drugged unconscious by her then-husband Dominique for over a decade and raped by dozens of men he recruited on the internet.Husamettin Dogan, 44, had argued he was innocent, despite graphic video footage shown in court of him penetrating a motionless Gisèle Pelicot.But the court of appeal in Nîmes rejected his argument and extended his original nine-year jail term to 10 years. He was convicted of aggravated rape last December, during a trial in which 50 other men were convicted.";
	int	row = 0;
	char	**d = fs_strdivid(s, ' ', &row);
	if (d == NULL)
	{
		fs_putstr("ERROR:d=null.\n");
		return (1);
	}
	
	int	i;
	
	i = 0;
	while (i < row)
	{
		fs_putchar('<');
		fs_putstr(d[i]);
		fs_putstr(">\n");
		++i;
	}
	
	return (0);
}
