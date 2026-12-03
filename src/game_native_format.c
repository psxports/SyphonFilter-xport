#include "game_draft.h"
#include "batch.h"
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>

static void sf_format_words_error(const char *reason)
{
    SF_DEBUG_OUTPUT(fprintf(stderr, "SF: bounded message format: %s\n", reason));
    abort();
}

static const char *sf_format_guest_view(uint32 address)
{
    size_t available;
    const char *format = psx_addr_available(address, &available);
    if (!format || !memchr(format, 0, available))
        sf_format_words_error("invalid guest format");
    return format;
}

static XportMemoryRef sf_format_reference(uint32 value)
{
    void *pointer;
    if (value < 0x00200000u || (value >= 0x80000000u && value < 0xC0000000u) || (value >= 0x1F000000u && value < 0x20000000u))
        return xport_guest_ref(value);
    pointer = sf_draft_native_pointer(value);
    if (!pointer)
    {
        pointer = (void *)(uintptr)value;
        if (!xport_memory_readable(pointer, 1u))
            sf_format_words_error("invalid native argument reference");
    }
    return xport_host_ref(pointer);
}

typedef struct SF_FORMAT_ARGUMENTS
{
    va_list *variadic;
    const uint32 *words;
    uint32 count;
    uint32 index;
} SF_FORMAT_ARGUMENTS;

static sint32 sf_format_argument(void *context, PsxFormatArgumentKind kind, PsxFormatArgument *argument)
{
    SF_FORMAT_ARGUMENTS *arguments = context;
    uint32 value;
    if (arguments->variadic)
        value = va_arg(*arguments->variadic, uint32);
    else
    {
        if (!arguments->words || arguments->index >= arguments->count)
            sf_format_words_error("missing argument");
        value = arguments->words[arguments->index++];
    }
    argument->value = value;
    if (kind == PSX_FORMAT_STRING_REFERENCE || kind == PSX_FORMAT_COUNT16_REFERENCE || kind == PSX_FORMAT_COUNT32_REFERENCE)
        argument->reference = sf_format_reference(value);
    return 1;
}

static sint32 sf_format_variadic(XportMemoryRef destination, XportMemoryRef format, va_list *arguments)
{
    SF_FORMAT_ARGUMENTS reader = {arguments, NULL, 0, 0};
    return (sint32)psx_format_arguments(destination, format, xport_guest_ref(0x80114C08u), sf_format_argument, &reader);
}

static sint32 sf_format_diagnostic(const char *format, va_list *arguments)
{
    SF_FORMAT_ARGUMENTS reader = {arguments, NULL, 0, 0};
#ifdef _DEBUG
    char text[8192];
    uint32 length = psx_format_arguments_bounded(xport_host_ref(text), sizeof(text), xport_host_ref((void *)format), xport_guest_ref(0x80114C08u), sf_format_argument, &reader);
    fwrite(text, 1, length, stderr);
    return (sint32)length;
#else
    return (sint32)psx_format_arguments_count(xport_host_ref((void *)format), xport_guest_ref(0x80114C08u), sf_format_argument, &reader);
#endif
}

sint32 sub_800EC924(uint32 destination, uint32 format, ...)
{
    sint32 result;
    va_list arguments;
    va_start(arguments, format);
    result = sf_format_variadic(xport_guest_ref(destination), xport_guest_ref(format), &arguments);
    va_end(arguments);
    return result;
}

sint32 sub_800EC914(const char *format, ...)
{
    sint32 result;
    va_list arguments;
    va_start(arguments, format);
    result = sf_format_diagnostic(format, &arguments);
    va_end(arguments);
    return result;
}

void sf_native_cd_puts(uint32 text)
{
#ifdef _DEBUG
    puts(sf_format_guest_view(text));
#else
    sf_format_guest_view(text);
#endif
}

void sf_native_cd_printf_text(uint32 format)
{
    sub_800EC914(sf_format_guest_view(format));
}

void sf_native_cd_printf_error(uint32 format, uint32 command, uint32 status, uint32 code)
{
    sub_800EC914(sf_format_guest_view(format), command, status, code);
}

void sf_native_cd_printf_interrupt(uint32 format, uint32 interrupt)
{
    sub_800EC914(sf_format_guest_view(format), interrupt);
}

sint32 sf_print_one_guest_string(uint32 format, uint32 text)
{
    return sub_800EC914(sf_format_guest_view(format), text);
}

sint32 sf_printf_guest_string_native(const char *format, uint32 text, sint32 value)
{
    return sub_800EC914(format, text, (uint32)value);
}

sint32 sf_debug_vprintf_guest_native(uint32 format, va_list arguments)
{
    sint32 result;
    va_list copy;
    va_copy(copy, arguments);
    result = sf_format_diagnostic(sf_format_guest_view(format), &copy);
    va_end(copy);
    return result;
}

static sint32 sf_sprintf_output_native(char *output, uint32 format, ...)
{
    sint32 result;
    va_list arguments;
    va_start(arguments, format);
    result = sf_format_variadic(xport_host_ref(output), xport_guest_ref(format), &arguments);
    va_end(arguments);
    return result;
}

sint32 sf_sprintf_two_strings_native(char *output, uint32 format, uint32 first, uint32 second)
{
    return sf_sprintf_output_native(output, format, first, second);
}

sint32 sf_sprintf_one_string_native(char *output, uint32 format, uint32 argument)
{
    return sf_sprintf_output_native(output, format, argument);
}

sint32 sf_sprintf_one_signed_native(char *output, uint32 format, sint32 argument)
{
    return sf_sprintf_output_native(output, format, (uint32)argument);
}

sint32 sf_format_words_bounded_native(char *output, uint32 capacity, uint32 format, const uint32 *arguments, uint32 count)
{
    SF_FORMAT_ARGUMENTS reader = {NULL, arguments, count, 0};
    return (sint32)psx_format_arguments_bounded(xport_host_ref(output), capacity, xport_guest_ref(format), xport_guest_ref(0x80114C08u), sf_format_argument, &reader);
}
