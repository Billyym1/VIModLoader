// Partly from GoodLoader, by xS3Cx (GPL-3.0), itself made from VIModLoader 0.34. Modified in 2027. See THIRD-PARTY.md.
#pragma once
#include <stdint.h>

namespace vp {
namespace pe {

struct Failure { uint64_t value; uint32_t error; };
Failure missing_fails(const char* dll, const char* name);

}
}
