#pragma once

#include <string>
#include <limits>

namespace help {

static const char kOpenBracket = '{';
static const char kCloseBracket = '}';
static const char kComma = ',';

static constexpr const size_t kMaxSizeT = std::numeric_limits<size_t>::max();

void eraseFreeSpace(std::string &str);

};
