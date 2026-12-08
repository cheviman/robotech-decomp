/**
 *    Name:        apu_out.c
 *    Description: the console's audio processor left out of the build: the two names xboxrecomp's kernel asks for
 *    Version:     0.1.0
 *    Created:     08-12-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The game's sound is mixed on the host (sound_mixer.c), and the XDK's DirectSound, the only code that
 *    wrote the audio processor's registers, is out of the build. Nothing starts xboxrecomp's emulated APU,
 *    so its state stays NULL and a fault in its registers' range is never answered. Only the kernel's fault
 *    handler (xbox_memory_layout.c) names it, and through those two names the linker took in apu_mmio_hook.c
 *    and with it xemu's APU (apu_core.c, apu_vp.c, apu_dsp.c), which are LGPL-2.1 or later. Defined here, as
 *    they were (no APU, and a fault in its range not handled), they keep the toolkit's library out of the
 *    executable (PENDING, decision 8). A fault there still stops the game, as it did.
 */
#include <windows.h>
#include <stdbool.h>
#include <stdint.h>

struct MCPXAPUState;

struct MCPXAPUState *g_apu_state = NULL;

bool apu_hook_handle_mmio(PCONTEXT ctx, uintptr_t fault_addr, uint32_t fault_xbox_va, int is_write)
{
    (void)ctx;
    (void)fault_addr;
    (void)fault_xbox_va;
    (void)is_write;
    return false;
}
