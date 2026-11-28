#include <sys/ioctl.h>
#include <linux/kd.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

#include "libcommon.h"

int main(int argc KBD_ATTR_UNUSED, char **argv KBD_ATTR_UNUSED)
{
	int console;
	char *name;

	char arg = 0;
	if (!isatty(0) || ioctl(0, KDGKBTYPE, &arg) != 0 || (arg != KB_101 && arg != KB_84))
		return EXIT_SUCCESS;

	console = getfd(NULL);
	name = ttyname(console);
	close(console);

	console = getfd(name);
	close(console);

	return EXIT_SUCCESS;
}
