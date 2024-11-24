#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <unistd.h>

int		ft_printf(const char *format, ...);
int		pf_putchar(char c);
int		pf_putstr(char *str);
int		pf_putnbr(long n);
void	pf_puthex(char c, int *count, unsigned long n);
void	pf_putadr(void *adr, int *count);

#endif