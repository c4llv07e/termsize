#include <sys/ioctl.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>

static const char info_text[] = "To close the window, press enter.";

static void handle_resize(int sig) {
	(void) sig;
	char str[0x20];
	int slen;
	struct winsize w;
	if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == -1) {
		perror("ioctl");
	}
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
		if (j == w.ws_row) {
			int info_text_len = strlen(info_text);
			for (int x = slen; x < w.ws_col - info_text_len; x += 1) {
				printf(".");
			}
			int max_width = info_text_len;
			if (max_width > (w.ws_col - slen)) {
				max_width = (w.ws_col - slen);
			}
			printf("\033[0m" "%.*s", max_width, info_text);
		} else if (j % 8 == 0) {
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
	struct termios t;
	if (ioctl(1, TCGETS, &t) != 0) {
		fprintf(stderr, "Error, this is not a terminal!\n");
		return -1;
	}
	if (signal(SIGWINCH, handle_resize) == SIG_ERR) {
		perror("signal");
	}
	handle_resize(0);
	getc(stdin);
	return 0;
}
