#include <string.h>

#include <unity.h>

#include "greeting.h"

void setUp(void) {}

void tearDown(void) {}

static void test_greets_given_name(void) {
	char buffer[64];
	const int length = greeting_format(buffer, sizeof buffer, "Ada");

	TEST_ASSERT_EQUAL_STRING("Hello, Ada!", buffer);
	TEST_ASSERT_EQUAL_INT((int)strlen("Hello, Ada!"), length);
}

static void test_defaults_to_world_for_null_name(void) {
	char buffer[64];

	greeting_format(buffer, sizeof buffer, NULL);

	TEST_ASSERT_EQUAL_STRING("Hello, World!", buffer);
}

static void test_defaults_to_world_for_empty_name(void) {
	char buffer[64];

	greeting_format(buffer, sizeof buffer, "");

	TEST_ASSERT_EQUAL_STRING("Hello, World!", buffer);
}

static void test_truncates_safely(void) {
	char buffer[6];
	const int length = greeting_format(buffer, sizeof buffer, "Ada");

	TEST_ASSERT_EQUAL_STRING("Hello", buffer);
	TEST_ASSERT_EQUAL_INT((int)strlen("Hello, Ada!"), length);
}

static void test_zero_size_does_not_write(void) {
	char buffer = 'x';
	const int length = greeting_format(&buffer, 0, "Ada");

	TEST_ASSERT_EQUAL_CHAR('x', buffer);
	TEST_ASSERT_EQUAL_INT((int)strlen("Hello, Ada!"), length);
}

static void test_rejects_null_buffer(void) {
	TEST_ASSERT_EQUAL_INT(-1, greeting_format(NULL, 0, "Ada"));
}

int main(void) {
	UNITY_BEGIN();
	RUN_TEST(test_greets_given_name);
	RUN_TEST(test_defaults_to_world_for_null_name);
	RUN_TEST(test_defaults_to_world_for_empty_name);
	RUN_TEST(test_truncates_safely);
	RUN_TEST(test_zero_size_does_not_write);
	RUN_TEST(test_rejects_null_buffer);
	return UNITY_END();
}
