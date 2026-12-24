#include <stdio.h>
#include <string.h>
#include <locale.h>
#include <libintl.h>
#include <argp.h>
#include "libtxtstats.h"

#define _(STRING) gettext(STRING)

const char *argp_program_version     = "txtstats 0.0.1";
const char *argp_program_bug_address = "<eliza.pevts721@yandex.ru>";

int mode = 0;

error_t parse_opt(int key, char *arg, struct argp_state *state) {
    (void)arg;
    (void)state;
    switch (key) {
		case 'l': mode = 1; break;
		case 'w': mode = 2; break;
		case 'c': mode = 3; break;
		case 'n': mode = 4; break;
		case 'r': mode = 5; break;
		default: return ARGP_ERR_UNKNOWN;
    }
    return 0;
}

char *my_help_filter(int key, const char *text, void *input) {
    (void)key;
    (void)input;
    if (text == NULL)
        return NULL;
    if (strcmp(text, "Give this help list") == 0)
        return strdup(_("Give this help list"));
    if (strcmp(text, "Give a short usage message") == 0)
        return strdup(_("Give a short usage message"));
    if (strcmp(text, "Print program version") == 0)
        return strdup(_("Print program version"));
    if (strcmp(text, "Report bugs to %s.\n") == 0)
        return strdup(_("Report bugs to %s.\n"));
    return (char *)text;
}

int main(int argc, char *argv[]) {
	setlocale (LC_ALL, "");
	bindtextdomain ("txtstats", "/usr/share/locale");
	textdomain ("txtstats");
	
	struct argp_option options[] = {
		{"lines",  'l', 0, 0, _("Count only lines"),        0},
		{"words",  'w', 0, 0, _("Count only words"),        0},
		{"chars",  'c', 0, 0, _("Count only characters"),   0},
		{"avg_lines", 'n', 0, 0, _("Count only average len of lines"), 0},
		{"avg_words", 'r', 0, 0, _("Count only average len of words"), 0},
		{0}
	};
	struct argp argp = {
		options, parse_opt, 0,
		_("Text statistics: how many lines, chars, words"),
		NULL,
		my_help_filter,
		"txtstats"
	};
	argp_parse(&argp, argc, argv, 0, 0, 0);
	
	char buf[4096];
    const char *filename;
	printf(_("Enter filename: "));
	if (!fgets(buf, 4096, stdin)) {
		fprintf(stderr, _("Error: failed to read filename\n"));
		return 1;
	}
	size_t len = strlen(buf);
	if (len > 0 && buf[len - 1] == '\n')
		buf[len - 1] = '\0';
	filename = buf;
	if (mode == 0 || mode == 1) {
		int result = count_lines(filename);
		if (result == -1) {
			printf(_("Error: file didn't open. Maybe this file doesn't exist\n"));
			return 1;
		}
		printf(_("Lines in text: %d\n"), result);
	}
	if (mode == 0 || mode == 2) {
		int result = count_words(filename);
		if (result == -1) {
			printf(_("Error: file didn't open. Maybe this file doesn't exist\n"));
			return 1;
		}
		printf(_("Words in text: %d\n"), result);
	}
	if (mode == 0 || mode == 3) {
		int result = count_chars(filename);
		if (result == -1) {
			printf(_("Error: file didn't open. Maybe this file doesn't exist\n"));
			return 1;
		}
		printf(_("Chars in text: %d\n"), result);
	}
	if (mode == 0 || mode == 4) {
		double result = count_avg_lines(filename);
		if (result == -1) {
			printf(_("Error: file didn't open. Maybe this file doesn't exist\n"));
			return 1;
		}
		printf(_("Average len of lines in text: %f\n"), result);
	}
	if (mode == 0 || mode == 5) {
		double result = count_avg_words(filename);
		if (result == -1) {
			printf(_("Error: file didn't open. Maybe this file doesn't exist\n"));
			return 1;
		}
		printf(_("Average len of words in text: %f\n"), result);
	}
}
