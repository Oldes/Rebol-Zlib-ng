//   ____  __   __        ______        __
//  / __ \/ /__/ /__ ___ /_  __/__ ____/ /
// / /_/ / / _  / -_|_-<_ / / / -_) __/ _ \
// \____/_/\_,_/\__/___(@)_/  \__/\__/_// /
//  ~~~ oldes.huhuman at gmail.com ~~~ /_/
//
// Project: Rebol/Zlib-ng extension
// SPDX-License-Identifier: MIT
// ===========================================================================
// Entry points for the Rebol/Zlib-ng extension module.
//
//   REB_EXT defined ... standalone zlib-ng-x64.rebx
//   REB_EXT absent .... compiled into the host
//
// One-time setup lives in Zlib_ng_Init(), called from the generated `_init`
// command when the module body evaluates - not from the entry points, so
// that `Options: [delay]` can postpone it until the module is imported.
//
// The entry points themselves (RX_Init, RX_Quit, RX_Abi, RX_Call of the
// library build, OS_Init_Ext_Zlib_ng of the embedded one) are generated into
// gen-zlib-ng.c.
//

#include "gen-zlib-ng.h"

// Symbols of the registered handle types. Declared in the generated header
// (from the spec's `c-header:`), defined here.
REBCNT Handle_ZlibEncoder = 0;
REBCNT Handle_ZlibDecoder = 0;


// Registers the encoder/decoder handle types and the de/compression
// methods. Runs when the module body evaluates, so it happens at the same
// point in both build modes - and only on first import under `delay`.
//
// Returns plain TRUE/FALSE, NOT an RXR_* code: RXR_FALSE is 3, which is
// truthy in C. The generated handler raises an error on FALSE, so the import fails.
int Zlib_ng_Init(void) {
	REBHSP spec;

	// The zng_stream lives directly in the handle's context data. Neither
	// handle has any path-accessible field, so get_path/set_path are left
	// unset (NULL) - same as the Zstd extension.
	CLEARS(&spec);
	spec.size     = sizeof(zng_stream);
	spec.flags    = HANDLE_REQUIRES_HOB_ON_FREE;
	spec.free     = ZlibEncHandle_free;
	spec.mold     = ZlibNg_mold;
	Handle_ZlibEncoder = RL_REGISTER_HANDLE_SPEC(cb_cast("zlib-ng-encoder"), &spec, sizeof(spec));
	if (!IS_HANDLE_REGISTERED(Handle_ZlibEncoder)) return FALSE;

	CLEARS(&spec);
	spec.size     = sizeof(zng_stream);
	spec.flags    = HANDLE_REQUIRES_HOB_ON_FREE;
	spec.free     = ZlibDecHandle_free;
	spec.mold     = ZlibNg_mold;
	Handle_ZlibDecoder = RL_REGISTER_HANDLE_SPEC(cb_cast("zlib-ng-decoder"), &spec, sizeof(spec));
	if (!IS_HANDLE_REGISTERED(Handle_ZlibDecoder)) return FALSE;

	RL_REGISTER_COMPRESS_METHOD(cb_cast("deflate"), ZlibNg_CompressDeflate, ZlibNg_DecompressDeflate);
	RL_REGISTER_COMPRESS_METHOD(cb_cast("zlib"),    ZlibNg_CompressZlib,    ZlibNg_DecompressZlib);
	RL_REGISTER_COMPRESS_METHOD(cb_cast("gzip"),    ZlibNg_CompressGzip,    ZlibNg_DecompressGzip);

	RL_REGISTER_COMPRESS_METHOD(cb_cast("deflate-ng"), ZlibNg_CompressDeflate, ZlibNg_DecompressDeflate);
	RL_REGISTER_COMPRESS_METHOD(cb_cast("zlib-ng"),    ZlibNg_CompressZlib,    ZlibNg_DecompressZlib);
	RL_REGISTER_COMPRESS_METHOD(cb_cast("gzip-ng"),    ZlibNg_CompressGzip,    ZlibNg_DecompressGzip);

	return TRUE;
}