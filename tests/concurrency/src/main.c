/*
 * ztest suite for the lab (runs on qemu_cortex_m3 via twister -> CI).
 *
 * Keep tests host/QEMU-friendly: test pure helpers and lock logic you can
 * exercise deterministically (e.g. cycles_to_us(), a lock-ordering helper).
 *
 * Run locally:
 *   west twister -T tests/concurrency -p qemu_cortex_m3
 */

#include <zephyr/ztest.h>
#include <stdlib.h>
#include "timing.h"
#include <stdbool.h>

bool _true= true;
bool _false= false;
int  _ok= 0;
int  _not_ok= 1;
uint8_t buffer[8]= {0};
uint8_t buffer_cmp[8]= {0};
char *ptr;

struct ztest_testing_fixture
{
	size_t size;
	uint8_t buffer[];
};

static void *setup(void )
{
	struct ztest_testing_fixture *f= malloc(sizeof(struct ztest_testing_fixture) + 256);
	zassert_not_null(f, " f de setup est null");
	f->size= 256;
	return f;
}

static void before(void *f)
{
	struct ztest_testing_fixture *buff= (struct ztest_testing_fixture *)f;
	memset(buff->buffer, 0, buff->size);
}

static void teardown(void *f)
{
	free(f);
}



ZTEST_SUITE(ztest_testing, NULL, setup, before, NULL, teardown);

ZTEST(ztest_testing, test_cycles_to_us_zero)
{
    zassert_equal(cycles_to_us(0), 0u, "0 cycles must be 0 us");
}

ZTEST_F(ztest_testing, test_assertion)
{

    zassert_equal(256, fixture->size);
    zassert_true(_true);
//    zexpect(!_true, " not what was expected"); /* continue the test even if the assertion is false*/
//   zassume(_false,"c'est vrai pour de vrai");
//   zassert_false(_true);
   zassert_ok(_ok);
//   zassert_ok(_not_ok);
   zassert_false(_false);
   zassert_not_null(buffer);
   zassert_is_null(ptr);
   zassert_equal(_ok, 0);
   zassert_equal_ptr(buffer, &buffer[0]);
   zassert_between_inclusive(3,2,4);
   zassert_within(3,2,1);
   zassert_mem_equal(buffer, buffer_cmp, sizeof(buffer));
//   zassert_str_equal("bonjour", "hello");
   

}

ZTEST(seconde_suite, test_test)
{
zassert_equal(0,0);
}

ZTEST(third_suite, test_test)
{
zassert_ok(1);
}

ZTEST_SUITE(seconde_suite, NULL, NULL, NULL, NULL, NULL);
ZTEST_SUITE(third_suite, NULL, NULL, NULL, NULL, NULL);
