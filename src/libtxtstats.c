/** @mainpage txtstat
 * @verbatim
Usage: txtstat [OPTION...]
Text statistics: how many lines, chars, words

  -c, --chars                Count only characters
  -l, --lines                Count only lines
  -n, --avg_lines            Count only average len of lines
  -r, --avg_words            Count only average len of words
  -w, --words                Count only words
  -?, --help                 Give this help list
      --usage                Give a short usage message
  -V, --version              Print program version

Report bugs to <eliza.pevts721@yandex.ru>.
 * @endverbatim
 */

#include <stdio.h>

/**
 * Count number of lines in file with name @p filename
 * 
 * @param filename the name of file
 * @return number of lines
 */
int count_lines(const char *filename) {
	FILE *f = fopen(filename, "r");
	if (!f)
		return -1;
	int count = 0;
	int c;
	int is_line = 0;
	while ((c = fgetc(f)) != EOF) {
        if (c == '\n') {
            ++count;
            is_line = 0;
		}
		else
			is_line = 1;
    }
    if (is_line)
		++count;
    fclose(f);
    return count;
}

/**
 * Count number of words in file with name @p filename
 * 
 * @param filename the name of file
 * @return number of words
 */
int count_words(const char *filename) {
	FILE *f = fopen(filename, "r");
	if (!f)
		return -1;
	int count = 0;
	int is_word = 0;
	int c;
	while ((c = fgetc(f)) != EOF) {
        if (c == ' ' || c == '\n' || c == '\t') {
            is_word = 0;
        } else if (is_word == 0) {
            ++count;
            is_word = 1;
        }
    }
	fclose(f);
    return count;
}

/**
 * Count number of chars in file with name @p filename
 * 
 * @param filename the name of file
 * @return number of chars
 */
int count_chars(const char *filename) {
	FILE *f = fopen(filename, "r");
	if (!f)
		return -1;
	int count = 0;
	unsigned char buf[4096];
    int n;
    while ((n = fread(buf, 1, 4096, f)) > 0)
        count += n;
    fclose(f);
    return count;
}

/**
 * Count average length of lines in file with name @p filename
 * 
 * @param filename the name of file
 * @return average length of lines
 */
double count_avg_lines(const char *filename) {
	FILE *f = fopen(filename, "r");
	if (!f)
		return -1;
	int count = 0;
	int c;
	int cur_len = 0;
	int sum_len = 0;
	while ((c = fgetc(f)) != EOF) {
        if (c == '\n') {
            ++count;
            sum_len += cur_len;
            cur_len = 0;
		}
		else
			++cur_len;
    }
    if (cur_len) {
		++count;
		sum_len += cur_len;
	}
	else if (count == 0) {
		fclose(f);
		return 0;
	}
    fclose(f);
    return (double)sum_len / count;
}

/**
 * Count average length of words in file with name @p filename
 * 
 * @param filename the name of file
 * @return average length of words
 */
double count_avg_words(const char *filename) {
	FILE *f = fopen(filename, "r");
	if (!f)
		return -1;
	int count = 0;
	int sum_len = 0;
	int cur_len = 0;
	int is_word = 0;
	int c;
	while ((c = fgetc(f)) != EOF) {
        if (c == ' ' || c == '\n' || c == '\t') {
			if (is_word) {
				++count;
				sum_len += cur_len;
				cur_len = 0;
				is_word = 0;
			}
        } else {
            ++cur_len;
            is_word = 1;
        }
    }
    if (is_word) {
		++count;
		sum_len += cur_len;
	}
	fclose(f);
	if (count == 0)
		return 0;
    return (double)sum_len / count;
}
