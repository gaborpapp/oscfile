/*
 * Portability helpers for building on Windows.
 */

#ifndef OSCFILE_COMPAT_H
#define OSCFILE_COMPAT_H

#include <stdio.h>
#include <time.h>

#ifdef _WIN32
#	include <io.h>
#	include <fcntl.h>
// stdin/stdout are in text mode by default, which would corrupt OSC data
#	define SET_BINARY_MODE(file) _setmode (_fileno (file), _O_BINARY)
#else
#	define SET_BINARY_MODE(file) ((void)0)
#endif

#ifdef _MSC_VER
#	ifndef WIN32_LEAN_AND_MEAN
#		define WIN32_LEAN_AND_MEAN
#	endif
#	include <windows.h>

#	ifndef CREATE_WAITABLE_TIMER_HIGH_RESOLUTION
#		define CREATE_WAITABLE_TIMER_HIGH_RESOLUTION 0x00000002
#	endif

// Sleep() is only good for ~15ms, use a high resolution timer where available
static int
nanosleep (const struct timespec *req, struct timespec *rem)
{
	static HANDLE timer = NULL;
	LARGE_INTEGER due;
	(void)rem;

	if (!timer)
		timer = CreateWaitableTimerExW (NULL, NULL, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_ALL_ACCESS);
	if (!timer)
		timer = CreateWaitableTimerW (NULL, TRUE, NULL);

	// negative: relative time in 100ns units
	due.QuadPart = -( (LONGLONG)req->tv_sec * 10000000LL + req->tv_nsec / 100);

	if (timer && SetWaitableTimer (timer, &due, 0, NULL, NULL, FALSE) )
		WaitForSingleObject (timer, INFINITE);
	else
		Sleep ( (DWORD) (req->tv_sec * 1000 + req->tv_nsec / 1000000) );

	return 0;
}
#endif

#endif
