#pragma once

#ifdef _WIN32
	#if defined(LRENGINE_EXPORTS)
		#define LR_API __declspec(dllexport)
	#else
		#define LR_API __declspec(dllimport)
#endif

#if defined(LRENGINE_EXPORTS)
		#define LR_TEST __declspec(dllexport)
	#elif defined(LR_TESTING)
		#define LR_TEST __declspec(dllimport)
	#else
		#define LR_TEST
	#endif
	#else
		#define LR_API
	#define LR_TEST
#endif