/* Host-test fragment: normal-mode temperature decoding. */
assert(decode(0x1900) == 25000000); /* Fail the host test if the decoded value is incorrect. */
assert(decode(0xFFF0) == -62500); /* Fail the host test if the decoded value is incorrect. */
assert(decode(0xE700) == -25000000); /* Fail the host test if the decoded value is incorrect. */
