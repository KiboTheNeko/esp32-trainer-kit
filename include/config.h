#pragma once
// Uses include/secrets.h when present, otherwise the committed placeholders.
#if __has_include("secrets.h")
#include "secrets.h"
#else
#warning "include/secrets.h not found, using secrets.example.h placeholders"
#include "secrets.example.h"
#endif
