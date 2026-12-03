#include <assert.h> /* Import assert.h declarations. */
#include <stdint.h> /* Import stdint.h declarations. */
#include <stdio.h> /* Import stdio.h declarations. */
static int32_t decode(uint16_t word) /* Declare a private helper or callback function. */
{ /* Begin the function or control-flow body. */
    int32_t code = word >> 4; /* Extract the 12-bit normal-mode measurement field. */
    if (code & 0x800) { /* Check this condition before taking the following path. */
        code -= 4096; /* Sign-extend the 12-bit two’s-complement value. */
    } /* Close the current scope or structure definition. */
    return code * 62500; /* Return the result to the caller without hiding errors. */
} /* Close the current scope or structure definition. */
int main(void) /* Declare the local value, buffer or state used below. */
{ /* Begin the function or control-flow body. */
    assert(decode(0x1900) == 25000000); /* Fail the host test if the decoded value is incorrect. */
    assert(decode(0x0000) == 0); /* Fail the host test if the decoded value is incorrect. */
    assert(decode(0x0010) == 62500); /* Fail the host test if the decoded value is incorrect. */
    assert(decode(0xFFF0) == -62500); /* Fail the host test if the decoded value is incorrect. */
    assert(decode(0xE700) == -25000000); /* Fail the host test if the decoded value is incorrect. */
    for (int32_t code = -2048; code <= 2047; ++code) { /* Repeat the bounded work or application service loop. */
        uint16_t word = (uint16_t)((uint16_t)(code & 0xFFF) << 4); /* Declare the local value, buffer or state used below. */
        assert(decode(word) == code * 62500); /* Fail the host test if the decoded value is incorrect. */
    } /* Close the current scope or structure definition. */
    puts("PASS: 4096 raw codes and 5 reference vectors"); /* Pass these arguments to the operation shown here. */
    return 0; /* Return the result to the caller without hiding errors. */
} /* Close the current scope or structure definition. */
