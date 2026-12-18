/* Auto-generated Stage 4 differential shadow verification runner (`semantic_bridge_gen.py --emit-harness`). */
#include "semantic_bridge.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HARNESS_RDRAM_BYTES (32u * 1024u * 1024u)
#define HARNESS_SCRATCH_BASE 0x00200000u
#define HARNESS_SCRATCH_STRIDE 0x1000u
#define HARNESS_SP_DEFAULT 0x01FFF000u

static uint32_t harness_prng(uint32_t *state) {
    uint32_t x = *state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *state = x;
    return x;
}

static void harness_seed_buffer(uint8_t *rdram, uint32_t guest_addr, uint32_t size, uint32_t *rng) {
    uint32_t off;
    for (off = 0u; off + 4u <= size; off += 4u) {
        uint32_t v = harness_prng(rng);
        memcpy(rdram + ((guest_addr + off) & SEMANTIC_RDRAM_MASK), &v, sizeof(v));
    }
}

int main(int argc, char **argv) {
    const char *report_path = (argc > 1 && argv[1] && argv[1][0]) ? argv[1] : "build/semantic_verify_report.json";
    static const int32_t kIntVectors[8] = {0, 1, -1, 2, -5, 16, 255, 0x00010000};
    static const float kFloatVectors[8] = {0.0f, -0.0f, 1.0f, -1.0f, 0.5f, -0.25f, 3.1415927f, 100.0f};
    uint32_t rng = 0x2468ACE1u;
    uint8_t *rdram = (uint8_t *)calloc(1u, HARNESS_RDRAM_BYTES);
    if (rdram == NULL) {
        fprintf(stderr, "[stage4_shadow] failed to allocate guest RDRAM\n");
        return 2;
    }

    g_semantic_verify_enabled = 1;
    g_semantic_verify_calls = 0u;
    g_semantic_verify_mismatches = 0u;
    (void)kIntVectors;
    (void)kFloatVectors;

    /* Test 8 vectors for Vector_Copy (0x001C9B18) */
    {
        size_t vec;
        for (vec = 0u; vec < 8u; ++vec) {
            RecompCtx ctx;
            memset(&ctx, 0, sizeof(ctx));
            ctx.r[29].u32[0] = HARNESS_SP_DEFAULT;
            harness_seed_buffer(rdram, (HARNESS_SCRATCH_BASE + (0u * HARNESS_SCRATCH_STRIDE)), 64u, &rng);
            ctx.r[4].u64 = (uint64_t)(HARNESS_SCRATCH_BASE + (0u * HARNESS_SCRATCH_STRIDE));
            harness_seed_buffer(rdram, (HARNESS_SCRATCH_BASE + (1u * HARNESS_SCRATCH_STRIDE)), 64u, &rng);
            ctx.r[5].u64 = (uint64_t)(HARNESS_SCRATCH_BASE + (1u * HARNESS_SCRATCH_STRIDE));
            bridge_Vector_Copy(rdram, &ctx);
        }
    }

    /* Test 8 vectors for Vector_CopyQuadword (0x001C9B28) */
    {
        size_t vec;
        for (vec = 0u; vec < 8u; ++vec) {
            RecompCtx ctx;
            memset(&ctx, 0, sizeof(ctx));
            ctx.r[29].u32[0] = HARNESS_SP_DEFAULT;
            harness_seed_buffer(rdram, (HARNESS_SCRATCH_BASE + (0u * HARNESS_SCRATCH_STRIDE)), 64u, &rng);
            ctx.r[4].u64 = (uint64_t)(HARNESS_SCRATCH_BASE + (0u * HARNESS_SCRATCH_STRIDE));
            harness_seed_buffer(rdram, (HARNESS_SCRATCH_BASE + (1u * HARNESS_SCRATCH_STRIDE)), 64u, &rng);
            ctx.r[5].u64 = (uint64_t)(HARNESS_SCRATCH_BASE + (1u * HARNESS_SCRATCH_STRIDE));
            bridge_Vector_CopyQuadword(rdram, &ctx);
        }
    }

    /* Test 8 vectors for Vector_Add (0x001C9FE8) */
    {
        size_t vec;
        for (vec = 0u; vec < 8u; ++vec) {
            RecompCtx ctx;
            memset(&ctx, 0, sizeof(ctx));
            ctx.r[29].u32[0] = HARNESS_SP_DEFAULT;
            harness_seed_buffer(rdram, (HARNESS_SCRATCH_BASE + (0u * HARNESS_SCRATCH_STRIDE)), 64u, &rng);
            ctx.r[4].u64 = (uint64_t)(HARNESS_SCRATCH_BASE + (0u * HARNESS_SCRATCH_STRIDE));
            harness_seed_buffer(rdram, (HARNESS_SCRATCH_BASE + (1u * HARNESS_SCRATCH_STRIDE)), 64u, &rng);
            ctx.r[5].u64 = (uint64_t)(HARNESS_SCRATCH_BASE + (1u * HARNESS_SCRATCH_STRIDE));
            harness_seed_buffer(rdram, (HARNESS_SCRATCH_BASE + (2u * HARNESS_SCRATCH_STRIDE)), 64u, &rng);
            ctx.r[6].u64 = (uint64_t)(HARNESS_SCRATCH_BASE + (2u * HARNESS_SCRATCH_STRIDE));
            bridge_Vector_Add(rdram, &ctx);
        }
    }

    /* Test 8 vectors for Vector_Add4 (0x001CA000) */
    {
        size_t vec;
        for (vec = 0u; vec < 8u; ++vec) {
            RecompCtx ctx;
            memset(&ctx, 0, sizeof(ctx));
            ctx.r[29].u32[0] = HARNESS_SP_DEFAULT;
            harness_seed_buffer(rdram, (HARNESS_SCRATCH_BASE + (0u * HARNESS_SCRATCH_STRIDE)), 64u, &rng);
            ctx.r[4].u64 = (uint64_t)(HARNESS_SCRATCH_BASE + (0u * HARNESS_SCRATCH_STRIDE));
            harness_seed_buffer(rdram, (HARNESS_SCRATCH_BASE + (1u * HARNESS_SCRATCH_STRIDE)), 64u, &rng);
            ctx.r[5].u64 = (uint64_t)(HARNESS_SCRATCH_BASE + (1u * HARNESS_SCRATCH_STRIDE));
            harness_seed_buffer(rdram, (HARNESS_SCRATCH_BASE + (2u * HARNESS_SCRATCH_STRIDE)), 64u, &rng);
            ctx.r[6].u64 = (uint64_t)(HARNESS_SCRATCH_BASE + (2u * HARNESS_SCRATCH_STRIDE));
            bridge_Vector_Add4(rdram, &ctx);
        }
    }

    /* Test 8 vectors for Vector_Subtract (0x001CA018) */
    {
        size_t vec;
        for (vec = 0u; vec < 8u; ++vec) {
            RecompCtx ctx;
            memset(&ctx, 0, sizeof(ctx));
            ctx.r[29].u32[0] = HARNESS_SP_DEFAULT;
            harness_seed_buffer(rdram, (HARNESS_SCRATCH_BASE + (0u * HARNESS_SCRATCH_STRIDE)), 64u, &rng);
            ctx.r[4].u64 = (uint64_t)(HARNESS_SCRATCH_BASE + (0u * HARNESS_SCRATCH_STRIDE));
            harness_seed_buffer(rdram, (HARNESS_SCRATCH_BASE + (1u * HARNESS_SCRATCH_STRIDE)), 64u, &rng);
            ctx.r[5].u64 = (uint64_t)(HARNESS_SCRATCH_BASE + (1u * HARNESS_SCRATCH_STRIDE));
            harness_seed_buffer(rdram, (HARNESS_SCRATCH_BASE + (2u * HARNESS_SCRATCH_STRIDE)), 64u, &rng);
            ctx.r[6].u64 = (uint64_t)(HARNESS_SCRATCH_BASE + (2u * HARNESS_SCRATCH_STRIDE));
            bridge_Vector_Subtract(rdram, &ctx);
        }
    }

    /* Test 8 vectors for Vector_Subtract4 (0x001CA030) */
    {
        size_t vec;
        for (vec = 0u; vec < 8u; ++vec) {
            RecompCtx ctx;
            memset(&ctx, 0, sizeof(ctx));
            ctx.r[29].u32[0] = HARNESS_SP_DEFAULT;
            harness_seed_buffer(rdram, (HARNESS_SCRATCH_BASE + (0u * HARNESS_SCRATCH_STRIDE)), 64u, &rng);
            ctx.r[4].u64 = (uint64_t)(HARNESS_SCRATCH_BASE + (0u * HARNESS_SCRATCH_STRIDE));
            harness_seed_buffer(rdram, (HARNESS_SCRATCH_BASE + (1u * HARNESS_SCRATCH_STRIDE)), 64u, &rng);
            ctx.r[5].u64 = (uint64_t)(HARNESS_SCRATCH_BASE + (1u * HARNESS_SCRATCH_STRIDE));
            harness_seed_buffer(rdram, (HARNESS_SCRATCH_BASE + (2u * HARNESS_SCRATCH_STRIDE)), 64u, &rng);
            ctx.r[6].u64 = (uint64_t)(HARNESS_SCRATCH_BASE + (2u * HARNESS_SCRATCH_STRIDE));
            bridge_Vector_Subtract4(rdram, &ctx);
        }
    }

    /* Test 8 vectors for Vector_Scale (0x001CA048) */
    {
        size_t vec;
        for (vec = 0u; vec < 8u; ++vec) {
            RecompCtx ctx;
            memset(&ctx, 0, sizeof(ctx));
            ctx.r[29].u32[0] = HARNESS_SP_DEFAULT;
            harness_seed_buffer(rdram, (HARNESS_SCRATCH_BASE + (0u * HARNESS_SCRATCH_STRIDE)), 64u, &rng);
            ctx.r[4].u64 = (uint64_t)(HARNESS_SCRATCH_BASE + (0u * HARNESS_SCRATCH_STRIDE));
            harness_seed_buffer(rdram, (HARNESS_SCRATCH_BASE + (1u * HARNESS_SCRATCH_STRIDE)), 64u, &rng);
            ctx.r[5].u64 = (uint64_t)(HARNESS_SCRATCH_BASE + (1u * HARNESS_SCRATCH_STRIDE));
            ctx.f[12] = kFloatVectors[(vec + 12u) & 7u];
            bridge_Vector_Scale(rdram, &ctx);
        }
    }

    /* Test 8 vectors for Vector_Scale4 (0x001CA060) */
    {
        size_t vec;
        for (vec = 0u; vec < 8u; ++vec) {
            RecompCtx ctx;
            memset(&ctx, 0, sizeof(ctx));
            ctx.r[29].u32[0] = HARNESS_SP_DEFAULT;
            harness_seed_buffer(rdram, (HARNESS_SCRATCH_BASE + (0u * HARNESS_SCRATCH_STRIDE)), 64u, &rng);
            ctx.r[4].u64 = (uint64_t)(HARNESS_SCRATCH_BASE + (0u * HARNESS_SCRATCH_STRIDE));
            harness_seed_buffer(rdram, (HARNESS_SCRATCH_BASE + (1u * HARNESS_SCRATCH_STRIDE)), 64u, &rng);
            ctx.r[5].u64 = (uint64_t)(HARNESS_SCRATCH_BASE + (1u * HARNESS_SCRATCH_STRIDE));
            ctx.f[12] = kFloatVectors[(vec + 12u) & 7u];
            bridge_Vector_Scale4(rdram, &ctx);
        }
    }

    /* Test 8 vectors for Vector_Cross (0x001CA078) */
    {
        size_t vec;
        for (vec = 0u; vec < 8u; ++vec) {
            RecompCtx ctx;
            memset(&ctx, 0, sizeof(ctx));
            ctx.r[29].u32[0] = HARNESS_SP_DEFAULT;
            harness_seed_buffer(rdram, (HARNESS_SCRATCH_BASE + (0u * HARNESS_SCRATCH_STRIDE)), 64u, &rng);
            ctx.r[4].u64 = (uint64_t)(HARNESS_SCRATCH_BASE + (0u * HARNESS_SCRATCH_STRIDE));
            harness_seed_buffer(rdram, (HARNESS_SCRATCH_BASE + (1u * HARNESS_SCRATCH_STRIDE)), 64u, &rng);
            ctx.r[5].u64 = (uint64_t)(HARNESS_SCRATCH_BASE + (1u * HARNESS_SCRATCH_STRIDE));
            harness_seed_buffer(rdram, (HARNESS_SCRATCH_BASE + (2u * HARNESS_SCRATCH_STRIDE)), 64u, &rng);
            ctx.r[6].u64 = (uint64_t)(HARNESS_SCRATCH_BASE + (2u * HARNESS_SCRATCH_STRIDE));
            bridge_Vector_Cross(rdram, &ctx);
        }
    }

    if (SemanticVerify_WriteReport(report_path) != 0) {
        fprintf(stderr, "[stage4_shadow] warning: could not write report to %s\n", report_path);
    }
    printf("[stage4_shadow] calls=%llu mismatches=%llu report=%s\n",
           (unsigned long long)g_semantic_verify_calls,
           (unsigned long long)g_semantic_verify_mismatches,
           report_path);
    free(rdram);
    return (g_semantic_verify_calls > 0u && g_semantic_verify_mismatches == 0u) ? 0 : 1;
}
