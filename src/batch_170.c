#include "game_draft.h"
#include "batch.h"

sint32 sub_800C3ADC(void)
{
    FUNCTION_MARKER(0x800C3ADC, "SCUS_942.40");
    uint32 task = r_u32(0x801163F0);
    while (task)
    {
        sint16 interval_mode = r_s16(task + 14);
        if (interval_mode == 1)
        {
            uint16 ticks = r_u16(task + 12) - 1;
            w_u16(task + 12, ticks);
            if ((sint16)ticks != -1)
                goto next_task;
            if (r_s16(task + 14) == interval_mode)
                w_u16(task + 12, r_u16(task + 8));
        }
        sint16 kind = r_s16(task);
        uint32 owner = r_u32(task + 4);
        uint32 records = r_u32(owner + 4);
        switch (kind)
        {
        case 0:
        {
            uint32 row = records + r_s16(task + 2) * 24;
            if (r_s8(row + 16) == -1)
            {
                uint16 packed = r_u16(task + 16);
                w_u8(row + 7, packed >> 8);
                row = records + r_s16(task + 2) * 24;
                packed = r_u16(task + 16);
                w_u8(row + 8, packed);
            }
            else
            {
                sint32 note = r_u8(row + 7);
                uint8 current_fine = r_u8(row + 8);
                sint16 step = r_s16(task + 10);
                uint16 packed = r_u16(task + 16);
                sint32 fine = current_fine + step;
                sint8 target_note = (sint8)(packed >> 8);
                if (note == target_note)
                {
                    if ((step < 0 && fine < (packed & 255)) ||
                        (step > 0 && fine > (packed & 255)))
                        fine = r_u8(task + 16);
                }
                else
                {
                    if (fine >= 128)
                    {
                        ++note;
                        fine = 0;
                    }
                    if (fine < 0)
                    {
                        --note;
                        fine = note != target_note ? 127 : 0;
                    }
                }
                row = records + r_s16(task + 2) * 24;
                sint8 count = r_s8(row + 16);
                uint16 voice_index = r_u16(task + 2);
                for (sint32 ordinal = 0; ordinal < count; ++ordinal)
                {
                    row = records + (sint16)voice_index * 24;
                    sint32 voice = sub_800C3470(r_u32(row + 20), ordinal);
                    row = records + r_s16(task + 2) * 24;
                    uint8 bank = r_u8(row + 2);
                    uint8 program = r_u8(row + 5);
                    uint8 original_note = r_u8(row + 17);
                    sub_800F8864(voice, bank, program, original_note, 0, note, fine);
                    row = records + r_s16(task + 2) * 24;
                    count = r_s8(row + 16);
                    voice_index = r_u16(task + 2);
                }
                row = records + r_s16(task + 2) * 24;
                w_u8(row + 7, note);
                row = records + r_s16(task + 2) * 24;
                w_u8(row + 8, fine);
            }
            sint16 index = r_s16(task + 2);
            uint16 packed = r_u16(task + 16);
            row = records + index * 24;
            if (r_u8(row + 7) != (sint8)(packed >> 8))
                goto next_task;
            if (r_u8(row + 8) == (packed & 255))
                goto remove_task;
            goto next_task;
        }
        case 1:
            goto next_task;
        case 2:
        case 3:
        {
            sint16 index = r_s16(task + 2);
            uint32 row = records + index * 24;
            if (kind == 3 && r_s8(row + 16) == -1)
                w_u16(row + 10, r_u16(task + 16));
            else
            {
                sint16 pan, step;
                if (kind == 2)
                {
                    step = r_s16(task + 10);
                    pan = r_s16(row + 10);
                }
                else
                {
                    pan = r_s16(row + 10);
                    step = r_s16(task + 10);
                }
                sint32 next_pan = sub_800C37C4(pan, step);
                row = records + r_s16(task + 2) * 24;
                w_u16(row + 10, next_pan);
                uint16 remaining = r_u16(task + 18);
                uint16 amount = r_u16(task + 10);
                step = r_s16(task + 10);
                uint32 total = remaining + amount;
                w_u16(task + 18, total);
                if ((step > 0 && (sint16)total > 0) ||
                    (step < 0 && (sint16)total < 0))
                {
                    row = records + r_s16(task + 2) * 24;
                    w_u16(row + 10, r_u16(task + 16));
                }
                row = records + r_s16(task + 2) * 24;
                uint8 volume = r_u8(row + 9);
                pan = r_s16(row + 10);
                uint8 bus = r_u8(row + 18);
                sint16 left, right;
                sf_audio_mix_native(volume, pan, &left, &right, bus);
                row = records + r_s16(task + 2) * 24;
                if (kind == 3)
                    sub_800C30EC(row, left, right);
                else
                {
                    sint8 track = r_s8(row + 4);
                    uint8 sequence = r_u8(row + 3);
                    if (track == -1)
                        sub_800F7A94(sequence, left, right);
                    else
                        sub_800F7AFC(sequence, track, left, right);
                }
            }
            row = records + r_s16(task + 2) * 24;
            sint16 pan = r_s16(row + 10);
            sint16 target = r_s16(task + 16);
            if (pan == target)
                goto remove_task;
            goto next_task;
        }
        case 4:
        {
            uint32 row = records + r_s16(task + 2) * 24;
            if (r_s8(row + 16) == -1)
                w_u8(row + 9, r_u16(task + 16));
            else
            {
                uint8 current = r_u8(row + 9);
                uint16 amount = r_u16(task + 10);
                sint16 step = (sint16)amount;
                sint16 volume = (sint16)(current + amount);
                if (step > 0)
                {
                    if (r_s16(task + 16) < volume)
                        volume = r_u16(task + 16);
                }
                else if (step < 0)
                {
                    if (volume < r_s16(task + 16))
                        volume = r_u16(task + 16);
                }
                row = records + r_s16(task + 2) * 24;
                sint16 pan = r_s16(row + 10);
                uint8 bus = r_u8(row + 18);
                sint16 left, right;
                sf_audio_mix_native(volume, pan, &left, &right, bus);
                row = records + r_s16(task + 2) * 24;
                w_u8(row + 9, volume);
                row = records + r_s16(task + 2) * 24;
                sub_800C30EC(row, left, right);
            }
            sint16 index = r_s16(task + 2);
            row = records + index * 24;
            uint8 volume = r_u8(row + 9);
            if (volume != r_s16(task + 16))
                goto next_task;
            if (r_s16(task + 20) == 1)
                sub_800C2900((sint32)r_u32(task + 4), index);
            goto remove_task;
        }
        case 9:
        {
            uint32 resource = r_u32(task + 4);
            sint16 index = r_s16(task + 2);
            sub_800C2900((sint32)resource, index);
            goto remove_task;
        }
        case 10:
        {
            uint32 row;
            if (r_u32(0x801163C4))
            {
                row = records + r_s16(task + 2) * 24;
                uint8 current = r_u8(row + 9);
                uint16 amount = r_u16(task + 10);
                sint16 step = (sint16)amount;
                sint16 volume = (sint16)(current + amount);
                if (step > 0)
                {
                    if (r_s16(task + 16) < volume)
                        volume = r_u16(task + 16);
                }
                else if (step < 0)
                {
                    if (volume < r_s16(task + 16))
                        volume = r_u16(task + 16);
                }
                row = records + r_s16(task + 2) * 24;
                w_u8(row + 9, volume);
                sub_800C0D4C();
            }
            else
            {
                row = records + r_s16(task + 2) * 24;
                w_u8(row + 9, r_u16(task + 16));
            }
            row = records + r_s16(task + 2) * 24;
            uint8 volume = r_u8(row + 9);
            if (volume != r_s16(task + 16))
                goto next_task;
            if (r_s16(task + 20) == 1)
                sub_800C0C74();
            goto remove_task;
        }
        case 11:
        {
            uint16 current = r_u16(0x801163C2);
            uint16 amount = r_u16(task + 10);
            sint16 step = (sint16)amount;
            sint16 volume = (sint16)(current + amount);
            if (step > 0)
            {
                if (r_s16(task + 16) < volume)
                    volume = r_u16(task + 16);
            }
            else if (step < 0)
            {
                if (volume < r_s16(task + 16))
                    volume = r_u16(task + 16);
            }
            w_u16(0x801163C2, volume);
            sub_800F74F4(0, volume, volume);
            if (volume == r_s16(task + 16))
                goto remove_task;
            goto next_task;
        }
        case 12:
        case 13:
        {
            sint16 current_kind = r_s16(task);
            uint16 current = r_u16(0x80116840 + current_kind * 2);
            uint16 amount = r_u16(task + 10);
            sint16 step = (sint16)amount;
            sint16 volume = (sint16)(current + amount);
            if (step > 0)
            {
                if (r_s16(task + 16) < volume)
                    volume = r_u16(task + 16);
            }
            else if (step < 0)
            {
                if (volume < r_s16(task + 16))
                    volume = r_u16(task + 16);
            }
            current_kind = r_s16(task);
            w_u32(0x80116414, 3);
            sub_800C3814(current_kind - 12, volume);
            current_kind = r_s16(task);
            sint16 target = r_s16(task + 16);
            sint16 updated = r_s16(0x80116840 + current_kind * 2);
            w_u32(0x80116414, 2);
            if (updated == target)
                goto remove_task;
            goto next_task;
        }
        default:
            continue;
        }
next_task:
        task = r_u32(task + 24);
        continue;
remove_task:
        task = (uint32)sub_800C4978((sint32)task);
    }
    if (r_s32(0x801163E8) != -1 && sub_800BF02C())
    {
        uint32 callback = r_u32(0x801163DC);
        if (callback)
        {
            uint32 first = r_u32(0x801163E0);
            uint32 second = r_u32(0x801163E4);
            uint32 args[2] = {first, second};
            sf_draft_call(callback, 2, args);
            w_u32(0x801163DC, 0);
        }
    }
    sub_800C60D8();
    uint32 mode = r_u32(0x80116414);
    if (mode == 1 && !sub_800C60B4())
    {
        w_u32(0x80116414, 2);
        uint32 first_task = sub_800C46F0(12, 0, 0);
        if (first_task)
        {
            sint16 saved = r_s16(0x80116AAC);
            sint16 current = r_s16(0x80116858);
            sint32 difference = saved - current;
            if (difference < 40)
            {
                if (!difference)
                    sf_native_arithmetic_exception(0x800C3ADC, 0x800C44AC);
                sint32 interval = 40 / difference;
                if (interval < 0)
                    interval = -interval;
                w_u16(first_task + 8, interval);
                uint16 saved_interval = r_u16(first_task + 8);
                w_u16(first_task + 14, 1);
                w_u16(first_task + 10, 1);
                w_u16(first_task + 12, saved_interval);
            }
            else
            {
                w_u16(first_task + 14, 0);
                w_u16(first_task + 10, difference / 40);
            }
            uint16 target = r_u16(0x80116AAC);
            w_u16(first_task + 16, target);
            uint32 second_task = sub_800C46F0(13, 0, 0);
            if (second_task)
            {
                saved = r_s16(0x80116948);
                current = r_s16(0x8011685A);
                difference = saved - current;
                if (difference < 40)
                {
                    if (!difference)
                        sf_native_arithmetic_exception(0x800C3ADC, 0x800C4578);
                    sint32 interval = 40 / difference;
                    if (interval < 0)
                        interval = -interval;
                    w_u16(second_task + 8, interval);
                    uint16 saved_interval = r_u16(second_task + 8);
                    w_u16(second_task + 14, 1);
                    w_u16(second_task + 10, 1);
                    w_u16(second_task + 12, saved_interval);
                }
                else
                {
                    w_u16(second_task + 14, 0);
                    w_u16(second_task + 10, difference / 40);
                }
                w_u16(second_task + 16, r_u16(0x80116948));
            }
            else
            {
                sub_800C4978((sint32)first_task);
                saved = r_s16(0x80116AAC);
                w_u32(0x80116414, 1);
                sub_800C3814(0, saved);
            }
        }
        else
        {
            sint16 saved = r_s16(0x80116AAC);
            w_u32(0x80116414, mode);
            sub_800C3814(0, saved);
        }
    }
    uint32 callback = r_u32(0x8011640C);
    if (!callback)
        return 0;
    sint32 deadline = r_s32(0x80116B40);
    if (deadline == -1)
    {
        if (!sub_800C60B4())
            goto stopped;
        if (r_s32(0x80116B40) == -1)
            return -1;
    }
    if (sub_800C60B4())
    {
        sint32 progress = sub_800C60CC();
        deadline = r_s32(0x80116B40);
        if (progress < deadline)
            return 1;
        uint32 context = r_u32(0x80116AA0);
        w_u32(0x8011640C, 0);
        uint32 args[3] = {(uint32)deadline, (uint32)progress, context};
        return (sint32)sf_draft_call(callback, 3, args);
    }
stopped:
    deadline = r_s32(0x80116B40);
    uint32 context = r_u32(0x80116AA0);
    w_u32(0x8011640C, 0);
    uint32 args[3] = {(uint32)deadline, 0xFFFFFFFF, context};
    return (sint32)sf_draft_call(callback, 3, args);
}

sint32 sub_800C60CC(void)
{
    FUNCTION_MARKER(0x800C60CC, "SCUS_942.40");
    return r_s32(0x80116424);
}

sint32 sub_800C60D8(void)
{
    FUNCTION_MARKER(0x800C60D8, "SCUS_942.40");
    if (!r_u32(0x8011643C))
        return 0;
    sint32 result = sub_800F74F4(0, 0, 0);
    w_u32(0x8011643C, 0);
    return result;
}
