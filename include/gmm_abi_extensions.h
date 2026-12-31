#ifndef GMM_ABI_EXTENSIONS_H
#define GMM_ABI_EXTENSIONS_H

#include "gmm_abi_v2.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Published values returned by the optional gmm_abi_features() export. */
#define GMM_V2_FEATURE_SAVE_SCREENSHOT (UINT64_C(1) << 0)
#define GMM_V2_FEATURE_SAVE_ALL_FILES  (UINT64_C(1) << 1)
#define GMM_V2_FEATURE_SAVE_MEDIUM     (UINT64_C(1) << 2)
#define GMM_V2_FEATURE_SAVE_OVERLAY    (UINT64_C(1) << 3)
#define GMM_V2_FEATURE_GAME_VARIANTS   (UINT64_C(1) << 4)

#define GMM_EXTENSIONS_V1 1u
#define GMM_SAVE_LIST_TRUNCATED 1u

/* UTF-8 strings and arrays are borrowed from the plugin until release_save.
 * Zero count permits a null pointer. Nonempty lists have no null elements. */
typedef struct {
    const char *const *items;
    size_t count;
} GmmStringListV1;

/* The host zeroes this structure and sets struct_size. The parser fills the
 * compatible legacy view for metadata and overlays. The three counted lists
 * are authoritative, including when a legacy array cannot represent them.
 * Set GMM_SAVE_LIST_TRUNCATED only if a counted list itself is incomplete.
 * The plugin keeps all storage, including anything referenced by legacy. */
typedef struct {
    size_t struct_size;
    GmmSaveDataV2 legacy;
    GmmStringListV1 plugins;
    GmmStringListV1 light_plugins;
    GmmStringListV1 medium_plugins;
    uint32_t flags;
    void *owner;
} GmmCountedSaveV1;

/* Optional plugin export, independent of the frozen registration layout.
 * The returned table is immutable until library unload. Check its version,
 * size and function pointers before use. A null result declines negotiation.
 * Pass the parser and user_data from this same module's registration.
 * parse_save returns 1 for success, 0 for error. After every invocation,
 * including failure, call release_save once on the same zero-initialized
 * output. Do not separately free any member. Call release_overlay once for
 * each non-null overlay created by this module when that slot is available.
 * No exceptions may cross this interface. */
typedef struct {
    size_t struct_size;
    uint32_t version;
    int (*parse_save)(GmmSaveParserFnV2 parser, void *user_data,
                      const char *path, const char *game_id, GmmCountedSaveV1 *out);
    void (*release_save)(GmmCountedSaveV1 *save);
    void (*release_overlay)(GmmSaveOverlayV2 *overlay);
} GmmPluginExtensionsV1;

typedef const GmmPluginExtensionsV1 *(*GmmQueryExtensionsV1Fn)(
    uint32_t version, size_t registration_size, size_t save_size);

const GmmPluginExtensionsV1 *gmm_query_extensions_v1(
    uint32_t version, size_t registration_size, size_t save_size);

#ifdef __cplusplus
}
#endif
#endif
