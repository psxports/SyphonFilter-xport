#include "game_draft.h"
#include "psx_spu.h"

sint32 sub_800F67E4(sint32 sequence, sint16 track);
uint32 sub_800F69F4(sint32 sequence, sint16 track);
uint32 sub_800F7BC4(sint32 sequence, sint16 track);
sint32 sub_800F72B4(sint32 sequence, sint16 track);

static void sf_audio_bind_transfer(void)
{
    const SpuNativeTransferGuestBinding binding = {0x80115168u, 0x80115114u, 0x80115110u, 0x8011512Cu, 0x80115130u, 0x8011514Cu, 0x80115150u, 3u};
    if (!spu_bind_native_transfer_guest_dma(&binding, sf_native_spu_dma_complete))
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Cannot bind native SPU transfer owner\n"));
        abort();
    }
}

void sub_800F2314(sint32 mode)
{
    if (mode)
        SpuInitHot();
    else
        SpuInit();
    sf_audio_bind_transfer();
    w_u32(0x80115168u, 0u);
    w_u32(0x80115114u, 0u);
    w_u16(0x80115110u, 0u);
    w_u32(0x8011511Cu, 2u);
    w_u32(0x80115120u, 3u);
    w_u32(0x80115124u, 8u);
    w_u32(0x80115128u, 7u);
    w_u32(0x80115170u, 0u);
    w_u32(0x80115174u, r_u32(0x801155E8u));
    w_u32(0x801151D8u, 0u);
    w_u32(0x801151DCu, 0u);
    w_u32(0x801151E0u, 0u);
}

void sub_800F5D24(uint32 attributes)
{
    SpuSetCommonAttr((SpuCommonAttr *)sf_draft_guest_ptr(attributes));
}

sint32 sub_800F1624(sint32 mode)
{
    uint32 work[10];
    uint8 presets[680];
    uint32 i;
    if ((uint32)mode >= 10u)
        return -1;
    for (i = 0; i < 10u; ++i)
        work[i] = r_u32(0x801155E8u + i * 4u);
    for (i = 0; i < sizeof(presets); ++i)
        presets[i] = r_u8(0x801157B8u + i);
    spu_bind_reverb_presets(work, presets, 3u);
    return SpuClearReverbWorkArea(mode);
}

sint32 sub_800FE564(sint32 mode)
{
    FUNCTION_MARKER(0x800FE564u, "SCUS_942.40");
    sint32 result = SpuSetTransferMode(mode);
    if (spu_transfer_failed())
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Unbound or failed SPU transfer mode owner\n"));
        abort();
    }
    return result;
}

uint32 sub_800FE504(uint32 address)
{
    uint32 result = SpuSetTransferStartAddr(address);
    if (spu_transfer_failed())
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Unbound or failed SPU transfer address owner\n"));
        abort();
    }
    return result;
}

uint32 sub_800F2A94(void)
{
    uint32 i, block;
    if (!spu_sequence_guest_reset_registers(0x80115624u, 0x80115634u))
    {
        SF_DEBUG_OUTPUT(fputs("SF: Failed SPU register preset write\n", stderr));
        abort();
    }
    sub_800FACB4(24);
    for (block = 0; block < 32u; ++block)
        for (i = 0; i < 16u; ++i)
            w_u32(0x8013B988u + block * 64u + 60u - i * 4u, 0u);
    w_u32(0x8013770Cu, 60u);
    w_u32(0x80130F00u, 0u);
    w_u32(0x8012F118u, 0u);
    return 60u;
}

uint32 sub_800FB004(sint32 count, uint32 table)
{
    const SpuMallocGuestBinding binding = {0x80115120u, 0x80115128u, 0x801151D8u, 0x801151DCu, 0x801151E0u, 0x80115170u, 0x80115174u};
    uint32 result;
    if (count <= 0)
        return 0u;
    if (!spu_bind_malloc_guest(&binding))
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Cannot bind original SPU allocation table\n"));
        abort();
    }
    result = spu_init_malloc_guest((uint32)count, table);
    if (result != (uint32)count || spu_heap_failed())
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Failed native SPU heap initialization\n"));
        abort();
    }
    return result;
}

void sub_800F7F94(uint32 attributes)
{
    SpuSetVoiceAttr((SpuVoiceAttr *)sf_draft_guest_ptr(attributes));
}

void sub_800FC2F4(void)
{
    uint32 voice = r_u16(0x80130FF0u);
    uint32 low = voice < 16u ? 1u << voice : 0u;
    uint32 high = voice < 16u ? 0u : 1u << ((voice - 16u) & 31u);
    uint32 record = 0x80128880u + voice * 54u;
    uint16 value;
    w_u8(record + 29u, 0u);
    w_u16(record + 4u, 0u);
    w_u16(record, 0u);
    value = (uint16)(r_u16(0x8013D628u) | low);
    w_u16(0x8013D628u, value);
    w_u16(0x80127D64u, (uint16)(r_u16(0x80127D64u) & ~value));
    value = (uint16)(r_u16(0x8013D62Au) | high);
    w_u16(0x8013D62Au, value);
    w_u16(0x80127D66u, (uint16)(r_u16(0x80127D66u) & ~value));
}

uint32 sub_800FA324(void)
{
    const SpuVmGuestFlushBinding flush = {0x80135DB4u, 0x80134230u, 0x801311A8u, 0x80130F04u, 0x80127D68u, 0x80127D90u, 0x80127D92u, 0x80127D94u};
    FUNCTION_MARKER(0x800FA324u, "SCUS_942.40");
    sf_bind_audio_vm();
    xport_libsnd_bind_voice_volume(0x80131028u, 0x8012B7B8u);
    return spu_sequence_guest_flush(&flush, sub_800FA7B4, sub_800FAAA4);
}

uint32 sub_800FACB4(sint32 voice_count)
{
    const SpuVmGuestInitializeBinding initialize = {0x801278A0u, 0x8013C6A8u, 0x80134230u, 0x80127D68u, 0x80127D90u, 0x80127D92u, 0x80127D94u};
    const SpuVmGuestInitializeOps ops = {sub_800FB064, sub_800FB004, sub_800FA324};
    FUNCTION_MARKER(0x800FACB4u, "SCUS_942.40");
    sf_bind_audio_vm();
    xport_libsnd_bind_voice_volume(0x80131028u, 0x8012B7B8u);
    return spu_sequence_guest_initialize(&initialize, (sint8)voice_count, &ops);
}

sint32 sub_800F9BE4(sint32 enabled)
{
    sint32 result = SpuSetReverb(enabled);
    if (result < 0 || (result && spu_reverb_incomplete()))
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Missing native SPU reverb processing adapter\n"));
        abort();
    }
    w_u32(0x8011516Cu, (uint32)result);
    return result;
}

sint32 sub_800FE7E4(sint32 mode)
{
    sint32 result = SpuIsTransferCompleted(mode);
    if (spu_transfer_failed())
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Failed native SPU transfer completion owner\n"));
        abort();
    }
    return result;
}

void sub_800FDC14(uint32 address)
{
    SpuFree(address);
    if (spu_heap_failed())
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Failed native SPU free/compaction owner\n"));
        abort();
    }
}

void sub_800F7604(uint32 table, sint16 sequences, sint16 tracks)
{
    sint32 i, j;
    w_u16(0x8013C188u, (uint16)sequences);
    w_u16(0x8013C5AAu, (uint16)tracks);
    for (i = 0; i < sequences; ++i)
        w_u32(0x8013B8C8u + (uint32)i * 4u, table + 176u * (uint32)(i * tracks));
    for (i = sequences; i < 32; ++i)
        w_u32(0x80130F00u, r_u32(0x80130F00u) | (1u << ((uint32)i & 31u)));
    for (i = 0; i < (sint16)r_u16(0x8013C188u); ++i)
        for (j = 0; j < (sint16)r_u16(0x8013C5AAu); ++j)
        {
            uint32 record = r_u32(0x8013B8C8u + (uint32)i * 4u) + (uint32)j * 176u;
            w_u32(record + 152u, 0u);
            w_u8(record + 34u, 255u);
            w_u8(record + 35u, 0u);
            w_u16(record + 72u, 0u);
            w_u16(record + 74u, 0u);
            w_u32(record + 156u, 0u);
            w_u32(record + 160u, 0u);
            w_u16(record + 76u, 0u);
            w_u32(record + 172u, 0u);
            w_u32(record + 168u, 0u);
            w_u32(record + 164u, 0u);
            w_u16(record + 78u, 0u);
            w_u16(record + 88u, 127u);
            w_u16(record + 90u, 127u);
            w_u16(record + 92u, 127u);
            w_u16(record + 94u, 127u);
        }
}

void sub_800F60A4(sint16 left, sint16 right)
{
    SpuCommonAttr attr;
    memset(&attr, 0, sizeof(attr));
    attr.mask = 3u;
    attr.mvol.left = (sint16)((sint32)left * 129);
    attr.mvol.right = (sint16)((sint32)right * 129);
    SpuSetCommonAttr(&attr);
}

static sint32 sf_audio_apply_reverb_parameters(void)
{
    sint32 result = SpuSetReverbModeParam((SpuReverbAttr *)sf_draft_guest_ptr(0x80128DE0u));
    if (spu_reverb_incomplete())
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Missing native SPU reverb parameter processing adapter\n"));
        abort();
    }
    return result;
}

sint32 sub_800F9B34(sint16 mode)
{
    uint32 value = (uint32)(sint32)mode;
    uint32 magnitude = mode < 0 ? 0u - value : value;
    if ((magnitude & 0xFFFFu) >= 10u)
        return -1;
    w_u32(0x80128DE0u, 1u);
    w_u32(0x80128DE4u, (uint32)(sint32)(sint16)(magnitude | (mode < 0 ? 256u : 0u)));
    if (!(sint16)magnitude)
        sub_800F9BE4(0);
    (void)sf_audio_apply_reverb_parameters();
    return (sint16)magnitude;
}

sint32 sub_800F9AA4(sint16 left, sint16 right)
{
    w_u32(0x80128DE0u, 6u);
    w_u16(0x80128DE8u, (uint16)((sint32)left * 32767 / 127));
    w_u16(0x80128DEAu, (uint16)((sint32)right * 32767 / 127));
    return sf_audio_apply_reverb_parameters();
}

uint32 sub_800F7824(sint32 tick_mode)
{
    const SpuSequenceGuestClockBinding binding = {0x8011565Cu, 0x80115658u, 0x8013770Cu};
    uint32 video;
    FUNCTION_MARKER(0x800F7824u, "SCUS_942.40");
    video = (uint32)sub_800E4C68();
    return spu_sequence_guest_tick_mode(&binding, (uint32)tick_mode, video);
}

sint32 sub_800BEB64(sint32 enabled)
{
    const SpuSequenceGuestTableBinding table = {0x8013C188u, 0x8013C5AAu, 0x8013B8C8u, 0x80130F00u};
    uint32 i;
    FUNCTION_MARKER(0x800BEB64u, "SCUS_942.40.DEP");
    sub_800F2B84();
    w_u32(0x80116404u, enabled);
    spu_sequence_guest_set_table(&table, 0x80132BE0u, 2, 16);
    for (i = 0; i < 8u; ++i)
        w_u16(0x80135E22u + i * 28u, 0xFFFFu);
    for (i = 0; i < 16u; ++i)
        w_u32(0x801311B0u + i * 4u, 0u);
    for (i = 0; i < 6u; ++i)
        w_u32(0x8012FF98u + i * 4u, 0u);
    for (i = 0; i < 3u; ++i)
        w_u16(0x80116858u + i * 2u, 127u);
    SsSetMVol(127, 127);
    SsSetSerialAttr(0, 0, 1);
    SsSetSerialVol(0, 127, 127);
    w_u16(0x801163F8u, 0u);
    sub_800F9CF4();
    SsUtSetReverbType(0);
    SsUtSetReverbDepth(0, 0);
    sub_800C5D34();
    sub_800F7824(3);
    sub_800F60F4(1);
    sub_800C3A8C(1);
    return 1;
}

/* FUNCTION_MARKER: 800F74F4 */
sint32 sub_800F74F4(sint32 selector, sint16 left, sint16 right)
{
    SpuCommonAttr attributes;
    sint8 kind = (sint8)selector;
    if (kind != 0 && kind != 1)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Unbound original volume selector %d\n", kind));
        abort();
    }
    memset(&attributes, 0, sizeof(attributes));
    if (left >= 128)
        left = 127;
    if (right >= 128)
        right = 127;
    if (kind == 0)
    {
        attributes.mask = 0xC0u;
        attributes.cd.volume.left = (sint16)(258 * (sint32)left);
        attributes.cd.volume.right = (sint16)(258 * (sint32)right);
    }
    else
    {
        attributes.mask = 0xC00u;
        attributes.ext.volume.left = (sint16)(258 * (sint32)left);
        attributes.ext.volume.right = (sint16)(258 * (sint32)right);
    }
    SpuSetCommonAttr(&attributes);
    /* The original common setter returns mask & 0x2000 on these paths */
    return 0;
}

/* FUNCTION_MARKER: 800F5C64 */
sint32 sub_800F5C64(sint32 selector, sint8 channel, sint8 enabled)
{
    SpuCommonAttr attributes;
    sint8 kind = (sint8)selector;
    if ((kind != 0 && kind != 1) || (channel != 0 && channel != 1))
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Unbound original common selector %d/%d\n", kind, channel));
        abort();
    }
    memset(&attributes, 0, sizeof(attributes));
    if (kind == 0)
    {
        if (channel == 0)
        {
            attributes.mask = 0x200u;
            attributes.cd.mix = enabled;
        }
        else
        {
            attributes.mask = 0x100u;
            attributes.cd.reverb = enabled;
        }
    }
    else if (channel == 0)
    {
        attributes.mask = 0x2000u;
        attributes.ext.mix = enabled;
    }
    else
    {
        attributes.mask = 0x1000u;
        attributes.ext.reverb = enabled;
    }
    SpuSetCommonAttr(&attributes);
    if (attributes.mask == 0x2000u)
        return r_u16(r_u32(0x801150F8u) + 426u);
    return 0;
}

/* FUNCTION_MARKER: 800F653C */
sint32 sub_800F653C(uint32 counter)
{
    return ResetRCnt(counter);
}

/* FUNCTION_MARKER: 800F6404 */
sint32 sub_800F6404(uint32 counter, uint16 target, uint32 mode)
{
    return SetRCnt(counter, target, mode);
}

static void sf_irq_dispatch_native(uint32 irq)
{
    uint32 callback = r_u32(0x8010E2B4u + irq * 4u);
    if (callback)
        sf_draft_call(callback, 0u, NULL);
}

static void sf_irq_0_native(void)
{
    sf_irq_dispatch_native(0u);
}

static void sf_irq_1_native(void)
{
    sf_irq_dispatch_native(1u);
}

static void sf_irq_2_native(void)
{
    sf_irq_dispatch_native(2u);
}

static void sf_irq_3_native(void)
{
    sf_irq_dispatch_native(3u);
}

static void sf_irq_4_native(void)
{
    sf_irq_dispatch_native(4u);
}

static void sf_irq_5_native(void)
{
    sf_irq_dispatch_native(5u);
}

static void sf_irq_6_native(void)
{
    sf_irq_dispatch_native(6u);
}

static void sf_irq_7_native(void)
{
    sf_irq_dispatch_native(7u);
}

static void sf_irq_8_native(void)
{
    sf_irq_dispatch_native(8u);
}

static void sf_irq_9_native(void)
{
    sf_irq_dispatch_native(9u);
}

static void sf_irq_10_native(void)
{
    sf_irq_dispatch_native(10u);
}

/* FUNCTION_MARKER: 800E41B4 */
uint32 sub_800E41B4(sint32 irq, uint32 callback)
{
    static const PsxInterruptCallback dispatch[11] = {sf_irq_0_native, sf_irq_1_native, sf_irq_2_native, sf_irq_3_native, sf_irq_4_native, sf_irq_5_native, sf_irq_6_native, sf_irq_7_native, sf_irq_8_native, sf_irq_9_native, sf_irq_10_native};
    uint32 slot, previous;
    if (irq < 0 || irq > 10)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Invalid native IRQ callback index %d\n", irq));
        abort();
    }
    slot = 0x8010E2B4u + (uint32)irq * 4u;
    previous = r_u32(slot);
    if (callback == previous || !r_u16(0x8010E2B0u))
        return previous;
    return InterruptCallbackGuest(irq, slot, 0x8010E2E0u, callback, dispatch[irq]);
}

/* FUNCTION_MARKER: 800F6574 */
sint32 sub_800F6574(void)
{
    sint32 sequence;
    sint32 result = (sint32)r_u32(0x8012F118u);
    if (result == 1)
        return result;
    w_u32(0x8012F118u, 1u);
    sub_800FA324();
    result = r_s16(0x8013C188u);
    if (result > 0)
    {
        sequence = 0;
        do
        {
            if (r_u32(0x80130F00u) & (1u << ((uint32)sequence & 31u)))
            {
                sint32 track = 0;
                uint32 slot = 0x8013B8C8u + (uint32)sequence * 4u;
                if (r_s16(0x8013C5AAu) > 0)
                {
                    do
                    {
                        uint32 offset = (uint32)track * 176u + 152u;
                        sint16 seq = (sint16)sequence;
                        sint16 index = (sint16)track;
                        if (r_u32(r_u32(slot) + offset) & 1u)
                        {
                            sub_800F6A94((uint32)(sint32)seq, (uint32)(sint32)index);
                            if (r_u32(r_u32(slot) + offset) & 0x10u)
                                sub_800F67E4(seq, index);
                            if (r_u32(r_u32(slot) + offset) & 0x20u)
                                sub_800F67E4(seq, index);
                            if (r_u32(r_u32(slot) + offset) & 0x40u)
                                sub_800F7BC4(seq, index);
                            if (r_u32(r_u32(slot) + offset) & 0x80u)
                                sub_800F7BC4(seq, index);
                        }
                        if (r_u32(r_u32(slot) + offset) & 2u)
                            sub_800F69F4(seq, index);
                        if (r_u32(r_u32(slot) + offset) & 8u)
                            sub_800F72B4(seq, index);
                        if (r_u32(r_u32(slot) + offset) & 4u)
                        {
                            sub_800F7314(seq, index);
                            w_u32(r_u32(slot) + offset, 0u);
                        }
                        ++track;
                    } while (track < r_s16(0x8013C5AAu));
                }
            }
            ++sequence;
            result = sequence < r_s16(0x8013C188u);
        } while (result);
    }
    w_u32(0x8012F118u, 0u);
    return result;
}

/* FUNCTION_MARKER: 800F72B4 */
sint32 sub_800F72B4(sint32 sequence, sint16 track)
{
    uint32 slot = 0x8013B8C8u + (uint32)((sint32)(sint16)sequence * 4);
    uint32 offset = (uint32)((sint32)track * 176);
    uint32 record = r_u32(slot) + offset;
    w_u8(record + 20u, 1u);
    record = r_u32(slot) + offset;
    w_u32(record + 152u, r_u32(record + 152u) & ~8u);
    return (sint32)record;
}

static uint32 sf_audio_clear_tempo_flags(uint32 slot, uint32 offset)
{
    uint32 record = r_u32(slot) + offset;
    uint32 result;
    w_u32(record + 152u, r_u32(record + 152u) & ~0x40u);
    record = r_u32(slot) + offset;
    result = r_u32(record + 152u) & ~0x80u;
    w_u32(record + 152u, result);
    return result;
}

/* FUNCTION_MARKER: 800F7BC4 */
uint32 sub_800F7BC4(sint32 sequence, sint16 track)
{
    uint32 slot = 0x8013B8C8u + (uint32)((sint32)(sint16)sequence * 4);
    uint32 offset = (uint32)((sint32)track * 176);
    uint32 record = r_u32(slot) + offset;
    uint32 remaining = r_u32(record + 168u) - 1u;
    sint32 interval;
    uint32 current;
    uint32 target;
    uint32 numerator;
    uint32 denominator;
    uint32 quotient;
    w_u32(record + 168u, remaining);
    if ((sint32)remaining < 0)
        return sf_audio_clear_tempo_flags(slot, offset);
    interval = r_s16(record + 78u);
    if (interval > 0)
    {
        uint32 remainder = remaining % (uint32)interval;
        if (remainder)
            return remainder;
        current = r_u32(record + 148u);
        target = r_u32(record + 172u);
        if (target < current)
            w_u32(record + 148u, current - 1u);
        else if (current < target)
            w_u32(record + 148u, current + 1u);
    }
    else
    {
        current = r_u32(record + 148u);
        target = r_u32(record + 172u);
        if (target < current)
        {
            current += (uint32)interval;
            w_u32(record + 148u, current);
            if (current < target)
                w_u32(record + 148u, target);
        }
        else if (current < target)
        {
            target = r_u32(record + 172u);
            current -= (uint32)interval;
            w_u32(record + 148u, current);
            if (target < current)
                w_u32(record + 148u, target);
        }
    }
    numerator = (uint32)(sint32)r_s16(record + 80u) * r_u32(record + 148u) * 10u;
    denominator = r_u32(0x8013770Cu) * 60u;
    if (!denominator)
    {
        SF_DEBUG_OUTPUT(fprintf(stderr, "SF: Original sequencer tempo division by zero\n"));
        abort();
    }
    quotient = numerator / denominator;
    w_u16(record + 84u, (uint16)quotient);
    if ((sint16)quotient <= 0)
        w_u16(record + 84u, 1u);
    if (!r_u32(record + 168u))
        return sf_audio_clear_tempo_flags(slot, offset);
    target = r_u32(record + 172u);
    if (r_u32(record + 148u) == target)
        return sf_audio_clear_tempo_flags(slot, offset);
    return target;
}

uint32 sf_native_reset_callbacks(void);

/* FUNCTION_MARKER: 800E4184 */
uint32 sub_800E4184(void)
{
    return sf_native_reset_callbacks();
}

/* FUNCTION_MARKER: 800FDFFC */
uint32 sub_800FDFFC(uint32 size, uint32 base)
{
    FUNCTION_MARKER(0x800FDFFCu, "SCUS_942.40");
    return base;
}

/* FUNCTION_MARKER: 800FE004 */
sint32 sub_800FE004(uint32 header, sint32 requested_bank, uint32 allocator, uint32 argument)
{
    const SpuVabGuestOpenBinding open = {0x8013C6A8u, 0x8013C6D8u, 0x8013C648u};
    const SpuVabGuestOpenOps ops = {sub_800FB08C, sub_800FB064};
    FUNCTION_MARKER(0x800FE004u, "SCUS_942.40");
    sf_bind_audio_vm();
    return spu_vab_open_head_guest(header, (sint16)requested_bank, allocator, argument, &open, &ops);
}

/* FUNCTION_MARKER: 800FDF94 */
sint32 sub_800FDF94(uint32 header, sint16 bank, uint32 spu_base)
{
    FUNCTION_MARKER(0x800FDF94u, "SCUS_942.40");
    return (sint16)sub_800FE004(header, bank, 0x800FDFFCu, spu_base);
}

/* FUNCTION_MARKER: 800C2C68 */
sint32 sub_800C2C68(void)
{
    FUNCTION_MARKER(0x800C2C68, "SCUS_942.40");
    w_u16(0x801163F8, 0);
    w_u16(0x80116400, 0);
    return sub_800F9AA4(0, 0);
}
