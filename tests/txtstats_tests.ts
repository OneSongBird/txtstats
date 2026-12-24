#include <stdio.h>
#include <check.h>
#include "libtxtstats.h"

#suite Basic

#tcase Lines
#test lines_empty_test
	const char *filename = "txtstats_example.txt";
	FILE *f = fopen(filename, "w");
	fclose(f);
	ck_assert_int_eq(count_lines(filename), 0);
	remove(filename);

#test lines_single_no_newline_test
	const char *filename = "txtstats_example.txt";
	FILE *f = fopen(filename, "w");
	fprintf(f, "abc");
	fclose(f);
	ck_assert_int_eq(count_lines(filename), 1);
	remove(filename);

#test lines_single_with_newline_test
	const char *filename = "txtstats_example.txt";
	FILE *f = fopen(filename, "w");
	fprintf(f, "abc\n");
	fclose(f);
	ck_assert_int_eq(count_lines(filename), 1);
	remove(filename);

#test lines_two_not_end_with_newline_test
	const char *filename = "txtstats_example.txt";
	FILE *f = fopen(filename, "w");
	fprintf(f, "abc\ndef");
	fclose(f);
	ck_assert_int_eq(count_lines(filename), 2);
	remove(filename);

#test lines_two_end_with_newline_test
	const char *filename = "txtstats_example.txt";
	FILE *f = fopen(filename, "w");
	fprintf(f, "abc\ndef\n");
	fclose(f);
	ck_assert_int_eq(count_lines(filename), 2);
	remove(filename);

#test lines_only_newlines_test
	const char *filename = "txtstats_example.txt";
	FILE *f = fopen(filename, "w");
	fprintf(f, "\n\n\n");
	fclose(f);
	ck_assert_int_eq(count_lines(filename), 3);
	remove(filename);

#tcase Words
#test words_empty_test
	const char *filename = "txtstats_example.txt";
	FILE *f = fopen(filename, "w");
	fclose(f);
	ck_assert_int_eq(count_words(filename), 0);
	remove(filename);

#test words_only_spaces_test
	const char *filename = "txtstats_example.txt";
	FILE *f = fopen(filename, "w");
	fprintf(f, "   \t\n  ");
	fclose(f);
	ck_assert_int_eq(count_words(filename), 0);
	remove(filename);

#test words_one_end_with_space_test
	const char *filename = "txtstats_example.txt";
	FILE *f = fopen(filename, "w");
	fprintf(f, "hello ");
	fclose(f);
	ck_assert_int_eq(count_words(filename), 1);
	remove(filename);

#test words_two_end_with_space_test
	const char *filename = "txtstats_example.txt";
	FILE *f = fopen(filename, "w");
	fprintf(f, "hello world ");
	fclose(f);
	ck_assert_int_eq(count_words(filename), 2);
	remove(filename);

#test words_two_multiple_spaces_between_test
	const char *filename = "txtstats_example.txt";
	FILE *f = fopen(filename, "w");
	fprintf(f, "hello   world");
	fclose(f);
	ck_assert_int_eq(count_words(filename), 2);
	remove(filename);

#test words_three_different_spaces_test
	const char *filename = "txtstats_example.txt";
	FILE *f = fopen(filename, "w");
	fprintf(f, "one\ttwo\nthree ");
	fclose(f);
	ck_assert_int_eq(count_words(filename), 3);
	remove(filename);

#tcase Chars
#test chars_empty_test
	const char *filename = "txtstats_example.txt";
	FILE *f = fopen(filename, "w");
	fclose(f);
	ck_assert_int_eq(count_chars(filename), 0);
	remove(filename);

#test chars_abc_test
	const char *filename = "txtstats_example.txt";
	FILE *f = fopen(filename, "w");
	fprintf(f, "abc");
	fclose(f);
	ck_assert_int_eq(count_chars(filename), 3);
	remove(filename);

#test chars_abc_newline_test
	const char *filename = "txtstats_example.txt";
	FILE *f = fopen(filename, "w");
	fprintf(f, "abc\n");
	fclose(f);
	ck_assert_int_eq(count_chars(filename), 4);
	remove(filename);

#tcase AvgLines
#test avg_lines_empty_test
	const char *filename = "txtstats_example.txt";
	FILE *f = fopen(filename, "w");
	fclose(f);
	ck_assert_double_eq(count_avg_lines(filename), 0.0);
	remove(filename);

#test avg_lines_single_test
	const char *filename = "txtstats_example.txt";
	FILE *f = fopen(filename, "w");
	fprintf(f, "abc");
	fclose(f);
	ck_assert_double_eq(count_avg_lines(filename), 3.0);
	remove(filename);

#test avg_lines_two_test
	const char *filename = "txtstats_example.txt";
	FILE *f = fopen(filename, "w");
	fprintf(f, "ab\ncd\n");
	fclose(f);
	ck_assert_double_eq(count_avg_lines(filename), 2.0);
	remove(filename);

#test avg_lines_three_test
	const char *filename = "txtstats_example.txt";
	FILE *f = fopen(filename, "w");
	fprintf(f, "a\nbb\nccc\n");
	fclose(f);
	ck_assert_double_eq(count_avg_lines(filename), 2.0);
	remove(filename);

#tcase AvgWords
#test avg_words_empty_test
	const char *filename = "txtstats_example.txt";
	FILE *f = fopen(filename, "w");
	fclose(f);
	ck_assert_double_eq(count_avg_words(filename), 0.0);
	remove(filename);

#test avg_words_only_spaces_test
	const char *filename = "txtstats_example.txt";
	FILE *f = fopen(filename, "w");
	fprintf(f, "   \t  \n");
	fclose(f);
	ck_assert_double_eq(count_avg_words(filename), 0.0);
	remove(filename);

#test avg_words_single_end_with_space_test
	const char *filename = "txtstats_example.txt";
	FILE *f = fopen(filename, "w");
	fprintf(f, "hello ");
	fclose(f);
	ck_assert_double_eq(count_avg_words(filename), 5.0);
	remove(filename);

#test avg_words_single_end_with_no_space_test
	const char *filename = "txtstats_example.txt";
	FILE *f = fopen(filename, "w");
	fprintf(f, "hello");
	fclose(f);
	ck_assert_double_eq(count_avg_words(filename), 5.0);
	remove(filename);

#test avg_words_two_test
	const char *filename = "txtstats_example.txt";
	FILE *f = fopen(filename, "w");
	fprintf(f, "hi bye ");
	fclose(f);
	ck_assert_double_eq(count_avg_words(filename), 2.5);
	remove(filename);

#test avg_words_three_test
	const char *filename = "txtstats_example.txt";
	FILE *f = fopen(filename, "w");
	fprintf(f, "a bb ccc ");
	fclose(f);
	ck_assert_double_eq(count_avg_words(filename), 2.0);
	remove(filename);

#tcase Errors
#test lines_nonexistent_test
	ck_assert_int_eq(count_lines("/nonexistent/path/to/file"), -1);

#test words_nonexistent_test
	ck_assert_int_eq(count_words("/nonexistent/path/to/file"), -1);

#test chars_nonexistent_test
	ck_assert_int_eq(count_chars("/nonexistent/path/to/file"), -1);

#test avg_lines_nonexistent_test
	ck_assert_double_eq(count_avg_lines("/nonexistent/path/to/file"), -1.0);

#test avg_words_nonexistent_test
	ck_assert_double_eq(count_avg_words("/nonexistent/path/to/file"), -1.0);
