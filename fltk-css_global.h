#ifndef FLTK_CSS_GLOBAL_H
#define FLTK_CSS_GLOBAL_H

#if defined(FLTK_CSS_STATIC)
# define FLTK_CSS_EXPORT
#elif defined(_WIN32)
# if defined(FLTK_CSS_LIBRARY)
#  define FLTK_CSS_EXPORT __declspec(dllexport)
# else
#  define FLTK_CSS_EXPORT __declspec(dllimport)
# endif
#else
# define FLTK_CSS_EXPORT __attribute__((visibility("default")))
#endif

#endif // FLTK_CSS_GLOBAL_H
