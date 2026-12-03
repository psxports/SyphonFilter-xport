#ifndef SF_GAME_DIAGNOSTICS_H
#define SF_GAME_DIAGNOSTICS_H

#ifdef _DEBUG
    #define SF_DEBUG_OUTPUT(...) __VA_ARGS__
#else
    #define SF_DEBUG_OUTPUT(...) ((void)0)
#endif

#endif
