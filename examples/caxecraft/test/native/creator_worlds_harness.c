#include "hxc/program.h"

#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>

/*
 * Independent consumer of the Haxe-authored creator-world story.
 *
 * Technical necessity: a compiler other than haxe.c must run the generated
 * program and read its exported result, or haxe.c would only check itself.
 *
 * Durable ownership value: this file stays the smallest ordinary C consumer.
 * It holds no path, file, editor, or recovery rule; those belong to Haxe.
 */
int hxc_generated_main(void);

int main(void)
{
	const int generated_status = hxc_generated_main();
	const int32_t check = hxc_caxecraft_qa_CreatorWorldProbe_observed;

	(void)printf("%" PRId32 "\n", check);
	return generated_status == 0 && check == INT32_C(0) ? 0 : 1;
}
