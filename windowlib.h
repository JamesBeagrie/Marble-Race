#ifndef WINDOWLIB_H
#define WINDOWLIB_H

#include "mathlib.h"
#include "context.h"

void gameScreenText();
void mainScreenText();

vec2 formatWindowVec2(Context* context, const vec2& v);
vec2 reverseFormatWindowVec2(Context* context, float x, float y);

#endif