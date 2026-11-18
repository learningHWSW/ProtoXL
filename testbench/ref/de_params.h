#ifndef _PROTOXL_REF_DE_PARAMS_H
#define _PROTOXL_REF_DE_PARAMS_H

// Parameters shared with deserialize.h from the same config; header-bit positions live in pdir.h (they mirror gen_wrapper.py).

namespace protoxl {
namespace ref {

constexpr int kPkChunkElems = 2048;
constexpr int kBitPkMore    = 31;

}  // namespace ref
}  // namespace protoxl

#endif  // _PROTOXL_REF_DE_PARAMS_H
