#include "hxc/program.h"

#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>

/*
 * Prints the result of the Haxe sound probe.
 *
 * C is needed only to prove that a native program can start the generated code
 * and read its result. Every sound rule and expected value stays in Haxe.
 */
int hxc_generated_main(void);

int main(void)
{
	int generated_status = hxc_generated_main();
	int32_t check = hxc_caxecraft_qa_SoundProbe_observed;

	(void)printf("%" PRId32 "\n", check);
	return generated_status == 0 && check == INT32_C(0) ? 0 : 1;
}
