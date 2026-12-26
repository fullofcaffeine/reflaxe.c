# Haxe next to C

How much shorter is Haxe than C for the same work? This page shows three small
programs in both languages, so that you can judge the numbers yourself.

## The result

| Program | Haxe tokens | C tokens | C without its header | Haxe saves |
| --- | --- | --- | --- | --- |
| Loot: a value with several shapes | 230 | 416 | 289 | 45% |
| Job queue: a growing list in order | 246 | 553 | 438 | 56% |
| Checksum: one loop over numbers | 82 | 122 | 96 | 33% |

A *token* is the piece of text that an AI model reads or writes at a time. Fewer
tokens mean less to pay for, less to read, and more room for the rest of a
project. The last column counts the C header, because C needs it to share a
function between files.

Where does the difference come from? In the queue, C must grow the list, check
for missing memory, and free the list by hand. Haxe does this for you, and that
has a cost: the generated program contains helper code for it. In the plain loop
the two languages are close.

## What these numbers do not say

- Three small programs are samples, not a rule for every program.
- The same author wrote both versions. The C is meant to be good, compact C: it
  builds without warnings under strict settings. If you can make it shorter
  and keep it safe, please tell us.
- The tokens were counted with `o200k_base` from `gpt-tokenizer` 3.4.0, comments
  included. Another model can count differently.
- They say nothing about speed. We have no speed comparison yet.

## Do they do the same?

On 2026-12-24, on macOS, each version printed `348`, `2413`, and `8090023`: the
C written by hand, the Haxe through this compiler, and the same Haxe through the
Haxe interpreter, JavaScript, Python, and PHP. Our Rust and Go compilers gave the
same results. The checks were run by hand; they are not part of the automatic
tests.

To repeat the count, copy a code block into a file and count its tokens. To
repeat the results, call `total(12)`, `run()`, and `checksum(1000)`.

## Loot

Haxe:

```haxe
/** What the player can pick up. Each kind carries only its own data. */
enum Loot {
	Coins(amount:Int);
	Potion(heal:Int, isStrong:Bool);
	Key(door:Int);
	Nothing;
}

/** Score one find. */
function value(loot:Loot):Int {
	return switch loot {
		case Coins(amount): amount;
		case Potion(heal, isStrong): isStrong ? heal * 3 : heal;
		case Key(_): 50;
		case Nothing: 0;
	}
}

/** Pick the loot of one chest from its number. */
function open(chest:Int):Loot {
	return switch chest % 4 {
		case 0: Coins(chest * 10);
		case 1: Potion(chest + 5, chest > 4);
		case 2: Key(chest);
		case _: Nothing;
	}
}

/** Open the first `count` chests and add their values. */
function total(count:Int):Int {
	var sum = 0;
	for (chest in 0...count) sum += value(open(chest));
	return sum;
}
```

C header:

```c
#ifndef LOOT_H
#define LOOT_H

#include <stdbool.h>

/* What the player can pick up. Each kind carries only its own data. */
typedef enum { LOOT_COINS, LOOT_POTION, LOOT_KEY, LOOT_NOTHING } LootKind;

typedef struct {
	LootKind kind;
	union {
		struct { int amount; } coins;
		struct { int heal; bool is_strong; } potion;
		struct { int door; } key;
	} as;
} Loot;

int loot_value(Loot loot);
Loot loot_open(int chest);
int loot_total(int count);

#endif
```

C source:

```c
#include "loot.h"

/* Score one find. */
int loot_value(Loot loot) {
	switch (loot.kind) {
		case LOOT_COINS: return loot.as.coins.amount;
		case LOOT_POTION:
			return loot.as.potion.is_strong ? loot.as.potion.heal * 3 : loot.as.potion.heal;
		case LOOT_KEY: return 50;
		case LOOT_NOTHING: return 0;
	}
	return 0;
}

/* Pick the loot of one chest from its number. */
Loot loot_open(int chest) {
	switch (chest % 4) {
		case 0: return (Loot){ .kind = LOOT_COINS, .as.coins.amount = chest * 10 };
		case 1: return (Loot){ .kind = LOOT_POTION, .as.potion = { chest + 5, chest > 4 } };
		case 2: return (Loot){ .kind = LOOT_KEY, .as.key.door = chest };
		default: return (Loot){ .kind = LOOT_NOTHING };
	}
}

/* Open the first `count` chests and add their values. */
int loot_total(int count) {
	int sum = 0;
	for (int chest = 0; chest < count; chest++) sum += loot_value(loot_open(chest));
	return sum;
}
```

## Job queue

Haxe:

```haxe
/** One job on the forge: a smaller priority number goes first. */
typedef Job = {
	final id:Int;
	final priority:Int;
}

/** Keep jobs in priority order; equal jobs stay in arrival order. */
class Jobs {
	final items:Array<Job> = [];

	public function new() {}

	public function add(job:Job):Void {
		var at = items.length;
		while (at > 0 && items[at - 1].priority > job.priority) at--;
		items.insert(at, job);
	}

	/** Join the ids in order as decimal digits, so that a test can see the order. */
	public function order():Int {
		var result = 0;
		for (job in items) result = result * 10 + job.id;
		return result;
	}
}

/** Add four jobs and return their final order. */
function run():Int {
	final jobs = new Jobs();
	jobs.add({id: 1, priority: 5});
	jobs.add({id: 2, priority: 1});
	jobs.add({id: 3, priority: 5});
	jobs.add({id: 4, priority: 3});
	return jobs.order();
}
```

C header:

```c
#ifndef JOBS_H
#define JOBS_H

#include <stdbool.h>
#include <stddef.h>

/* One job on the forge: a smaller priority number goes first. */
typedef struct {
	int id;
	int priority;
} Job;

/* Keep jobs in priority order; equal jobs stay in arrival order. */
typedef struct {
	Job *items;
	size_t length;
	size_t capacity;
} Jobs;

void jobs_free(Jobs *jobs);
bool jobs_add(Jobs *jobs, Job job);
int jobs_order(const Jobs *jobs);
int jobs_run(void);

#endif
```

C source:

```c
#include "jobs.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

void jobs_free(Jobs *jobs) {
	free(jobs->items);
	*jobs = (Jobs){ 0 };
}

/* Returns false when memory runs out; the queue is then unchanged. */
bool jobs_add(Jobs *jobs, Job job) {
	if (jobs->length == jobs->capacity) {
		size_t capacity = jobs->capacity ? jobs->capacity * 2 : 8;
		if (capacity > SIZE_MAX / sizeof *jobs->items) return false;
		Job *items = realloc(jobs->items, capacity * sizeof *items);
		if (!items) return false;
		jobs->items = items;
		jobs->capacity = capacity;
	}
	size_t at = jobs->length;
	while (at > 0 && jobs->items[at - 1].priority > job.priority) at--;
	memmove(&jobs->items[at + 1], &jobs->items[at], (jobs->length - at) * sizeof *jobs->items);
	jobs->items[at] = job;
	jobs->length++;
	return true;
}

/* Join the ids in order as decimal digits, so that a test can see the order. */
int jobs_order(const Jobs *jobs) {
	int result = 0;
	for (size_t i = 0; i < jobs->length; i++) result = result * 10 + jobs->items[i].id;
	return result;
}

/* Add four jobs and return their final order, or -1 when memory runs out. */
int jobs_run(void) {
	Jobs jobs = { 0 };
	bool ok = jobs_add(&jobs, (Job){ 1, 5 }) && jobs_add(&jobs, (Job){ 2, 1 })
		&& jobs_add(&jobs, (Job){ 3, 5 }) && jobs_add(&jobs, (Job){ 4, 3 });
	int result = ok ? jobs_order(&jobs) : -1;
	jobs_free(&jobs);
	return result;
}
```

## Checksum

Haxe:

```haxe
/** Mix the numbers from 1 to `count` into one 24-bit check value. */
function checksum(count:Int):Int {
	var hash = 17;
	for (i in 1...count + 1) {
		hash = (hash ^ i) * 31;
		hash = (hash ^ (hash >>> 7)) & 0xFFFFFF;
	}
	return hash;
}
```

C header:

```c
#ifndef CHECKSUM_H
#define CHECKSUM_H

#include <stdint.h>

uint32_t checksum(uint32_t count);

#endif
```

C source:

```c
#include "checksum.h"

/* Mix the numbers from 1 to `count` into one 24-bit check value. */
uint32_t checksum(uint32_t count) {
	uint32_t hash = 17;
	for (uint32_t i = 1; i <= count; i++) {
		hash = (hash ^ i) * 31;
		hash = (hash ^ (hash >> 7)) & 0xFFFFFF;
	}
	return hash;
}
```
