// CountdownHold tests. A console program; no game needed.
#include "ui/countdown_hold.h"

#include <cstdio>

static int g_checks = 0;
static int g_failed = 0;

static void Check(bool ok, const char* what)
{
	++g_checks;
	if (!ok)
	{
		++g_failed;
		printf("    FAIL %s\n", what);
	}
}

int main()
{
	RuptureTimer::CountdownHold h;
	Check(h.Update(10.9f, 1, 1) == 10, "floors");
	Check(h.Update(10.1f, 1, 1) == 10, "same second");
	Check(h.Update(9.8f, 1, 2) == 9, "counts down");
	Check(h.Update(10.2f, 1, 3) == 9, "lone +1 is held");
	Check(h.Update(10.1f, 1, 3) == 9, "held while the sample is the same");
	Check(h.Update(8.9f, 1, 4) == 8, "back to counting down");
	Check(h.Update(9.2f, 1, 5) == 8, "held again");
	Check(h.Update(9.1f, 1, 6) == 9, "a second sample saying so is believed");
	Check(h.Update(30.0f, 1, 7) == 30, "real jump shows at once");
	Check(h.Update(31.0f, 2, 8) == 31, "new phase shows at once");
	h.Reset();
	Check(h.Update(32.0f, 2, 9) == 32, "after Reset shows at once");
	Check(h.Update(-1.0f, 2, 10) == 0, "never negative");

	printf("\n%d checks, %d failed\n", g_checks, g_failed);
	return g_failed == 0 ? 0 : 1;
}
