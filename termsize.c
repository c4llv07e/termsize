#include <sys/ioctl.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

static void handle_resize(int sig) {
	(void) sig;
	char str[0x20];
	int slen;
	struct winsize w;
	ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
	printf("\033[2J\033[H");
	int i;
	printf("1");
	for (i = 0; i < w.ws_col;) {
		if (i + 8 < w.ws_col) {
			i += 8;
			snprintf(str, sizeof str, "%d", i);
			slen = strlen(str);
			printf("%*s", 8, str);
		} else {
			break;
		}
	}
	for (int j = 1; j < w.ws_col - i; ++j) {
		printf(".");
	}
	for (int j = 2; j <= w.ws_row; ++j) {
		snprintf(str, sizeof str, "%d", j);
		slen = strlen(str);
		printf("\n" "\033[0m" "%d" "\033[0;34m", j);
		if (j % 8 == 0 || j == w.ws_row) {
			for (int x = slen; x < w.ws_col; x += 1) {
				printf(".");
			}
		} else {
			for (int x = slen; x < w.ws_col - 8;) {
				printf("%*c", 8 - (x % 8) + 1, '.');
				x += 8 - (x % 8) + 1;
			}
		}
	}
	printf("\033[0m");
	fflush(stdout);
}

int main(void) {
	signal(SIGWINCH, handle_resize);
	handle_resize(0);
	getc(stdin);
	return 0;
}
