#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include <sys/socket.h>
#include <sys/select.h>
#include <netinet/in.h>

enum			{ MAX_CLIENTS=1024, BUF_SIZE=999999 };

typedef struct	{ int id; int len; char buf[BUF_SIZE]; } t_client;

t_client		clients[MAX_CLIENTS];

fd_set			active, selectfds;

int				nxtid=-1, servfd=-1, maxfd=0;

void	err_msg(int code)
{
	if (code == 0) write(2, "Wrong number of arguments\n", 26);
	else write(2, "Fatal error\n", 12);
	exit(1);
}

void	ft_close(int *fd)
{
	if (*fd < 0) return;
	close(*fd); *fd=-1;
}

void	send_all(int fd, char *msg, int len)
{
	int i = -1;
	while (++i <= maxfd)
	{
		if (i == fd || i == servfd) continue;
		if (FD_ISSET(i, &active)) send(i, msg, len, 0);
	}
}

void	accept_new_client()
{
	int fd = accept(servfd, 0, 0);
	if (fd < 0 || fd >= MAX_CLIENTS) { ft_close(&fd); return; }

	FD_SET(fd, &active);
	if (fd > maxfd) maxfd = fd;

	clients[fd].id	= ++nxtid;
	clients[fd].len	= 0;

	char msg[60];
	int  len = sprintf(msg, "server: client %d just arrived\n", nxtid);
	send_all(fd, msg, len);
}

void	disc_client(int fd)
{
	FD_CLR(fd, &active);

	char msg[60];
	int  len = sprintf(msg, "server: client %d just left\n", clients[fd].id);
	send_all(fd, msg, len);

	clients[fd].id	= -1;
	clients[fd].len	= 0;
	ft_close(&fd);

	while (maxfd > 0 && !FD_ISSET(maxfd, &active)) --maxfd;
}

void	handle_msg(int fd)
{
	t_client	*c	= &clients[fd];

	char *msg = c->buf, *nl = 0;
	c->buf[c->len] = 0;

	char prfx[20];
	int  prfxlen = sprintf(prfx, "client %d: ", c->id);

	int len = 0;
	while ((nl = strstr(msg, "\n")))
	{
		len = nl - msg + 1;
		send_all(fd, prfx, prfxlen);
		send_all(fd, msg, len);
		msg = nl + 1;
	}

	int unconsumed_bytslen = c->len - (msg - c->buf);
	int i = -1;
	while (++i <= unconsumed_bytslen) c->buf[i] = msg[i];
	c->len = unconsumed_bytslen;
}

void	handle_client(int fd)
{
	t_client	*c		= &clients[fd];
	int buf_capacity	= BUF_SIZE - c->len - 1;
	if (!buf_capacity) { c->len = 0; buf_capacity = BUF_SIZE - 1; }

	int	byts_r	= recv(fd, c->buf + c->len, buf_capacity, 0);
	if (byts_r <= 0) disc_client(fd);
	else { c->len += byts_r; handle_msg(fd); }
}

int		main(int ac, char **av)
{
	if (ac != 2) err_msg(0);

	servfd = socket(AF_INET, SOCK_STREAM, 0);
	if (servfd < 0) err_msg(1);

	struct sockaddr_in	adr;
	memset(&adr, 0, sizeof(adr));

	adr.sin_family		= AF_INET;
	adr.sin_port		= htons(atoi(av[1]));
	adr.sin_addr.s_addr	= htonl(2130706433);

	int b = bind(servfd, (const struct sockaddr *)&adr, sizeof(adr));
	if (b < 0 || listen(servfd, SOMAXCONN) < 0) err_msg(1);

	FD_ZERO(&active);
	FD_SET(servfd, &active);
	maxfd = servfd;

	while (1)
	{
		selectfds = active;
		if (select(maxfd + 1, &selectfds, 0, 0, 0) < 0) continue;

		int fd = -1;
		while (++fd <= maxfd)
		{
			if (!FD_ISSET(fd, &selectfds)) continue;
			if (fd == servfd) accept_new_client();
			else handle_client(fd);
		}
	}
	return (0);
}

