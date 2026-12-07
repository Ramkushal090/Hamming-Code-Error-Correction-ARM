
#include <stdint.h>

// extern says that the function is implemented elsewhere
// accept a 7 element array "code" to compute 3 parity bits and return them as a 32 bit unsigned integer
// const volatile means don't modify the elements through this parameter, and don't assume their values remain unchanged
extern uint32_t hamming_parity_asm(
    const volatile uint8_t code[7]);

extern uint32_t hamming_syndrome_asm(
    const volatile uint8_t received[7]);

//global variables for Keil debugging
volatile uint8_t data[4] = {1, 0, 1, 1};

// as the smallest addressable unit of memory is 1 byte (8 bits), else we would have to use bit manipulation
volatile uint8_t encoded[7] = {0};
volatile uint8_t received[7] = {0};
volatile uint8_t corrected[7] = {0};
volatile uint8_t recovered[4] = {0};

volatile uint8_t syndrome = 0;


// hamming encoder and calls the arm function
void hamming_encode(const volatile uint8_t data[4],
                    volatile uint8_t code[7])
{
    // first place data bits
    code[2] = data[0];
    code[4] = data[1];
    code[5] = data[2];
    code[6] = data[3];

    // then calculate parity using ARM Assembly
    uint32_t parity = hamming_parity_asm(code);

    code[0] = parity & 1;
    code[1] = (parity >> 1) & 1;
    code[3] = (parity >> 2) & 1;
}


// hamming decoder and calls the arm function
void hamming_decode(const volatile uint8_t received[7],
                    volatile uint8_t corrected[7],
                    volatile uint8_t recovered[4],
                    volatile uint8_t *syndrome_out)
{
    uint8_t i;

    // first copy received message
    for (i = 0; i < 7; i++)
        corrected[i] = received[i];

    // then calculate syndrome using ARM Assembly
    *syndrome_out = hamming_syndrome_asm(received);

    // Correct single-bit error
    if (*syndrome_out != 0)
    {
        corrected[*syndrome_out - 1] ^= 1;
    }

    // Extract original data
    recovered[0] = corrected[2];
    recovered[1] = corrected[4];
    recovered[2] = corrected[5];
    recovered[3] = corrected[6];
}


volatile uint16_t tests_passed = 0;
volatile uint16_t tests_failed = 0;

volatile uint8_t test_data_value = 0;
volatile uint8_t test_error_position = 0;



int main(void)
{
    uint8_t i, j;

    for (test_data_value = 0;
         test_data_value < 16;
         test_data_value++)
    {
        // convert number into a 4-bit binary data
        data[0] = (test_data_value >> 3) & 1;
        data[1] = (test_data_value >> 2) & 1;
        data[2] = (test_data_value >> 1) & 1;
        data[3] = test_data_value & 1;

        // generate Hamming code
        hamming_encode(data, encoded);

        // Test 1: No transmission error

        for (i = 0; i < 7; i++)
            received[i] = encoded[i];

        hamming_decode(received, corrected,
                       recovered, &syndrome);

        if (syndrome == 0 &&
            recovered[0] == data[0] &&
            recovered[1] == data[1] &&
            recovered[2] == data[2] &&
            recovered[3] == data[3])
        {
            tests_passed++;
        }
        else
        {
            tests_failed++;
        }

        // Test 2: Single-bit errors

        for (test_error_position = 1;
             test_error_position <= 7;
             test_error_position++)
        {
            // copy encoded message
            for (j = 0; j < 7; j++)
                received[j] = encoded[j];

            // flip to introduce an error
            received[test_error_position - 1] ^= 1;

            // decode
            hamming_decode(received, corrected,
                           recovered, &syndrome);

            // corrected must match encoded array and recovered must match the data
            if (syndrome == test_error_position &&
                corrected[0] == encoded[0] &&
                corrected[1] == encoded[1] &&
                corrected[2] == encoded[2] &&
                corrected[3] == encoded[3] &&
                corrected[4] == encoded[4] &&
                corrected[5] == encoded[5] &&
                corrected[6] == encoded[6] &&
                recovered[0] == data[0] &&
                recovered[1] == data[1] &&
                recovered[2] == data[2] &&
                recovered[3] == data[3])
            {
                tests_passed++;
            }
            else
            {
                tests_failed++;
            }
        }
    }

    while (1)
    {
        // just to inspect final test results in Keil
    }
}
