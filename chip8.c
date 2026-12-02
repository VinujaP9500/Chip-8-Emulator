#include "chip8.h"
#include<string.h>
#include<stdio.h>
#include <stdlib.h>

const uint8_t chip8_fontset[80] = {
    0xF0, 0x90, 0x90, 0x90, 0xF0, 
    0x20, 0x60, 0x20, 0x20, 0x70, 
    0xF0, 0x10, 0xF0, 0x80, 0xF0, 
    0xF0, 0x10, 0xF0, 0x10, 0xF0, 
    0x90, 0x90, 0xF0, 0x10, 0x10, 
    0xF0, 0x80, 0xF0, 0x10, 0xF0, 
    0xF0, 0x80, 0xF0, 0x90, 0xF0, 
    0xF0, 0x10, 0x20, 0x40, 0x40, 
    0xF0, 0x90, 0xF0, 0x90, 0xF0, 
    0xF0, 0x90, 0xF0, 0x10, 0xF0, 
    0xF0, 0x90, 0xF0, 0x90, 0x90, 
    0xE0, 0x90, 0xE0, 0x90, 0xE0, 
    0xF0, 0x80, 0x80, 0x80, 0xF0,
    0xE0, 0x90, 0x90, 0x90, 0xE0, 
    0xF0, 0x80, 0xF0, 0x80, 0xF0, 
    0xF0, 0x80, 0xF0, 0x80, 0x80  
};

void chip8_init(Chip8 *cpu) {
	memset(cpu, 0, sizeof(Chip8));
	cpu->pc = 0x200;
	cpu->sp = 0;
	for (int i=0; i<80; i++) {
		cpu->memory[0x50 + i] = chip8_fontset[i];
	}
}

bool chip8_load_rom(Chip8 *cpu, const char *filename) {
	FILE *file = fopen(filename, "rb");
	if (file == NULL) {
		printf("Error: Could not open ROM file: %s\n", filename);
		return false;
	}

	fseek(file, 0, SEEK_END);
	long rom_size = ftell(file);
	fseek(file, 0, SEEK_SET);

	if (rom_size > (4096 - 0x200)) {
		printf("Error: ROM too large to fit in Chip-8 memory.\n");
		fclose(file);
		return false;
	}

	fread(&cpu->memory[0x200], 1, rom_size, file);
	fclose(file);
	printf("Successfully loaded %ld bytes into memory\n", rom_size);
	return true;
}

void chip8_cycle(Chip8 *cpu) {
    // 1. FETCH: Combine two 8-bit bytes from memory into one 16-bit opcode
    uint16_t opcode = (cpu->memory[cpu->pc] << 8) | cpu->memory[cpu->pc + 1];

    // Move the Program Counter forward by 2 bytes so it points 
    // to the next instruction for the next cycle
    cpu->pc += 2;

    // 2. DECODE VARIABLES
    uint8_t x   = (opcode & 0x0F00) >> 8;  // Looks up a register identifier (V0 - VF)
    uint8_t y   = (opcode & 0x00F0) >> 4;  // Looks up a second register identifier
    uint8_t nn  = (opcode & 0x00FF);       // An 8-bit immediate number (0 to 255)
    uint16_t nnn = (opcode & 0x0FFF);      // A 12-bit memory address (0 to 4095)
    uint8_t n = (opcode & 0x000F);

    // 3. EXECUTE: Read the first 4 bits to see what category it is
    switch (opcode & 0xF000) {
        
        case 0x0000:
	    switch (nn) {
                case 0xE0:
                    // 00E0: Clear the display
                    memset(cpu->display, 0, sizeof(cpu->display));
                    break;
                case 0xEE:
                    // 00EE: Return from subroutine
                    cpu->sp--;
                    cpu->pc = cpu->stack[cpu->sp];
                    break;
            }
            break;

        case 0x1000:
            // JP addr: Jump to memory address NNN
            cpu->pc = nnn; // Overwrite the PC with target address
            break;

        case 0x6000:
            // LD Vx, byte: Put the value NN inside register Vx
            cpu->V[x] = nn;
            break;

        case 0x7000:
            // ADD Vx, byte: Add the value NN to register Vx
            cpu->V[x] += nn;
            break;

	case 0xD000: {
            // Find the starting screen coordinates from registers
            uint8_t x_pos = cpu->V[x] % 64;
            uint8_t y_pos = cpu->V[y] % 32;
            
            // Reset the collision register (VF) to 0 before drawing
            cpu->V[0xF] = 0;

            for (int row = 0; row < n; row++) {
                // Grab the byte out of memory starting at the Index pointer (I)
                uint8_t sprite_byte = cpu->memory[cpu->I + row];

                for (int col = 0; col < 8; col++) {
                    // Isolate the specific bit 
                    uint8_t sprite_pixel = sprite_byte & (0x80 >> col);
                    
                    // Get a pointer to the target pixel on the 64x32 display array
                    uint32_t *screen_pixel = &cpu->display[(y_pos + row) % 32 * 64 + (x_pos + col) % 64];

                    if (sprite_pixel) {
                        // XOR Rule: If the screen pixel is already white, a collision occurs
                        if (*screen_pixel == 0xFFFFFFFF) {
                            cpu->V[0xF] = 1; // Mark collision in VF flag
                        }
                        
                        // Toggle the pixel using XOR (^=)
                        *screen_pixel ^= 0xFFFFFFFF;
                    }
                }
            }
            break;
        }
        case 0xA000:
    		cpu->I = nnn;
    		break;

	case 0x3000:
            // 3XNN: Skip next instruction if register VX == NN
            if (cpu->V[x] == nn) {
                cpu->pc += 2;
            }
            break;
	
	case 0xF000:
            switch (nn) {
                case 0x1E:
                    // FX1E: Add VX to Index register I
                    cpu->I += cpu->V[x];
                    break;

		case 0x29:
                    // FX29: Set I = location of sprite for digit VX
                    cpu->I = 0x50 + (cpu->V[x] * 5);
                    break;
		
		case 0x07:
                    // FX07: Set VX = delay timer value
                    cpu->V[x] = cpu->delay_timer;
                    break;

                case 0x15:
                    // FX15: Set delay timer = VX
                    cpu->delay_timer = cpu->V[x];
                    break;
		
		case 0x0A: { // FX0A: Wait for a key press and store in VX
                    bool pressed = false;
                    for (int i = 0; i < 16; i++) {
                        if (cpu->keypad[i]) {
                            cpu->V[x] = i;
                            pressed = true;
                            break;
                        }
                    }
                    if (!pressed) {
                        cpu->pc -= 2; 
                    }
                    break;
                }
                case 0x18: // FX18: Set sound timer = VX
                    cpu->sound_timer = cpu->V[x];
                    break;
                case 0x33: { // FX33: Store BCD of VX at I, I+1, I+2
                    uint8_t val = cpu->V[x];
                    cpu->memory[cpu->I + 2] = val % 10;
                    val /= 10;
                    cpu->memory[cpu->I + 1] = val % 10;
                    val /= 10;
                    cpu->memory[cpu->I] = val % 10;
                    break;
                }
                case 0x55: // FX55: Dump V0 through VX into memory starting at I
                    for (int i = 0; i <= x; i++) {
                        cpu->memory[cpu->I + i] = cpu->V[i];
                    }
                    break;
                case 0x65: // FX65: Load V0 through VX from memory starting at I
                    for (int i = 0; i <= x; i++) {
                        cpu->V[i] = cpu->memory[cpu->I + i];
                    }
                    break;

                default:
                    printf("Unknown 0xF000 Opcode: 0x%X\n", opcode);
                    break;
            }
            break;
	
	case 0xC000:
            // CXNN: Set VX = random byte AND NN
            cpu->V[x] = (rand() % 256) & nn;
            break;

	case 0x2000:
            // 2NNN: Call subroutine at NNN
            cpu->stack[cpu->sp] = cpu->pc;
            cpu->sp++;
            cpu->pc = nnn;
            break;
	
	case 0x4000: // 4XNN: Skip next instruction if VX != NN
            if (cpu->V[x] != nn) cpu->pc += 2;
            break;

        case 0x5000: // 5XY0: Skip next instruction if VX == VY
            if (cpu->V[x] == cpu->V[y]) cpu->pc += 2;
            break;

        case 0x9000: // 9XY0: Skip next instruction if VX != VY
            if (cpu->V[x] != cpu->V[y]) cpu->pc += 2;
            break;

        case 0xB000: // BNNN: Jump to NNN + V0
            cpu->pc = nnn + cpu->V[0];
            break;

	case 0x8000:
            switch (n) {
                case 0x0: cpu->V[x] = cpu->V[y]; break;             // 8XY0: VX = VY
                case 0x1: cpu->V[x] |= cpu->V[y]; break;            // 8XY1: VX |= VY
                case 0x2: cpu->V[x] &= cpu->V[y]; break;            // 8XY2: VX &= VY
                case 0x3: cpu->V[x] ^= cpu->V[y]; break;            // 8XY3: VX ^= VY
                case 0x4: {                                         // 8XY4: VX += VY (with carry)
                    uint16_t sum = cpu->V[x] + cpu->V[y];
                    cpu->V[x] = sum & 0xFF;
                    cpu->V[0xF] = (sum > 255) ? 1 : 0;
                    break;
                }
                case 0x5: {                                         // 8XY5: VX -= VY (with borrow)
                    uint8_t not_borrow = (cpu->V[x] >= cpu->V[y]) ? 1 : 0;
                    cpu->V[x] -= cpu->V[y];
                    cpu->V[0xF] = not_borrow;
                    break;
                }
                case 0x6: {                                         // 8XY6: Shift VX right by 1
                    uint8_t lsb = cpu->V[x] & 0x1;
                    cpu->V[x] >>= 1;
                    cpu->V[0xF] = lsb;
                    break;
                }
                case 0x7: {                                         // 8XY7: VX = VY - VX
                    uint8_t not_borrow = (cpu->V[y] >= cpu->V[x]) ? 1 : 0;
                    cpu->V[x] = cpu->V[y] - cpu->V[x];
                    cpu->V[0xF] = not_borrow;
                    break;
                }
                case 0xE: {                                         // 8XYE: Shift VX left by 1
                    uint8_t msb = (cpu->V[x] & 0x80) >> 7;
                    cpu->V[x] <<= 1;
                    cpu->V[0xF] = msb;
                    break;
                }
            }
            break;

	case 0xE000:
            switch (nn) {
                case 0x9E: // EX9E: Skip next instruction if key in VX is pressed
                    if (cpu->keypad[cpu->V[x]]) cpu->pc += 2;
                    break;
                case 0xA1: // EXA1: Skip next instruction if key in VX is NOT pressed
                    if (!cpu->keypad[cpu->V[x]]) cpu->pc += 2;
                    break;
            }
            break;

       default:
            printf("Unknown Opcode Encountered: 0x%X\n", opcode);
            break;
    }
}
