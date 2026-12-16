/**
 *    Name:        engine/storage.c
 *    Description: the engine's storage: the hard disk and the memory units
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

typedef volatile struct
{
	uint8_t gap_0[128];
	uint8_t at_80;
} StorageDeviceCreateSaveGame_Locals;

/* Builds a save-game name from the format strings at 0x1EA31C/0x18F948, retries it against
   SavedGamesContainsName, fills 0x1EA314 with vcRandom bytes, then creates the save via
   StorageDeviceWriteSaveGame and sets SavedGameDevice; or deletes the existing save with
   StorageDeviceDeleteSaveGame when the slot is in use. */
void StorageDeviceCreateSaveGame(uint32_t ebx, uint32_t device, uint32_t slot)
{
	StorageDeviceCreateSaveGame_Locals *local = NULL;
	uint8_t ecx = 0;
	uint32_t device_2 = 0, eax = 0, ebp = 0, ecx_2 = 0, edi = 0, edx = 0, esi = 0, found = 0, frame = 0, random_number = 0, save_game_signature_index = 0, saved_game_device = 0, slot_2 = 0;
	uint32_t device_3 = 0;

	g_esp = g_esp - 0x104u;
	frame = g_esp;
	local = (StorageDeviceCreateSaveGame_Locals *)XBOX_PTR(frame);
	device_3 = device;
	device_2 = device;
	esi = device_2 * 0x370Cu;
	edx = MEM32(esi + StorageDeviceSavedGames + 0x3700u);
	slot_2 = slot;
	ebp = 0u;
	SavedGamesTask = 4u;
	if ((int32_t)edx <= (int32_t)slot_2 || (int32_t)slot_2 < 0)
	{
		for (;;)
		{
			edx = frame;
			g_edx = edx;
			x86_call(crt_strncpy, 0x0002E344u, 3, edx, SavedGameName_VA, 0x80u);
			edx = g_edx;
			local->at_80 = 0u;
			if ((int32_t)ebp > 0)
			{
				g_edx = edx;
				x86_call(crt_sprintf, 0x0002E36Au, 3, frame + 0x84u, SavedGameNumberSuffixFormat_VA, ebp);
				eax = frame + 0x84u;
				edx = eax + 1u;
				do
				{
					ecx = MEM8(eax);
					eax++;
				} while (ecx != 0u);
				edx = eax - edx;
				eax = frame;
				esi = eax + 1u;
				do
				{
					ecx = MEM8(eax);
					eax++;
				} while (ecx != 0u);
				if (eax - esi + edx > 0x80u)
					MEM8(frame + 0x80u - edx) = 0u;
				eax = frame + 0x84u;
				edx = eax;
				do
				{
					ecx = MEM8(eax);
					eax++;
				} while (ecx != 0u);
				eax -= edx;
				edi = frame - 1u;
				do
				{
					ecx = MEM8(edi + 1u);
					edi++;
				} while (ecx != 0u);
				ecx_2 = eax >> 2;
				esi = edx;
				x86_rep_movs32(edi, esi, ecx_2);
				x86_rep_movs8(edi + ecx_2 * 4u, esi + ecx_2 * 4u, eax & 3u);
			}
			saved_game_device = device_3;
			found = SavedGamesContainsName(saved_game_device, frame);
			if (found == 0u)
				break;
			ebp++;
		}
		eax = 0u;
		do
		{
			ecx = MEM8(frame + eax);
			MEM8(eax + SavedGameLoadedFileName_VA) = ecx;
			eax++;
		} while (ecx != 0u);
		save_game_signature_index = 0u;
		do
		{
			random_number = vcRandom();
			SavedGameSignature(save_game_signature_index) = random_number;
			save_game_signature_index++;
		} while ((int32_t)save_game_signature_index < 8);
		SavedGameVersion = 7u;
		StorageDeviceWriteSaveGame(ebx, saved_game_device, SavedGameName_VA, SavedGameSignature_VA, 0x2E4u);
		SavedGameDevice = saved_game_device;
		g_esp = g_esp + 0x104u;
		return;
	}
	StorageDeviceDeleteSaveGame(device_2, slot_2);
	x86_rep_stos32(slot_2 * 0x370u + esi + StorageDeviceSavedGames, 0u, 0xDCu);
	g_esp = g_esp + 0x104u;
}

/* Computes the number of 16 KB blocks needed for a storage device's read buffer by calling
   StorageDeviceGetReadBufferSize, adding 0x370, rounding up to 0x4000, and storing the count at
   0x21C5C4. */
void StorageDeviceComputeReadBufferBlocks(uint32_t device)
{
	uint32_t carry = 0;
	uint32_t buffer_size = 0, edi = 0;

	buffer_size = StorageDeviceGetReadBufferSize(device);
	if (buffer_size + 0x370u < 0x4000u)
	{
		SavedGameBlockCount = 1u;
		return;
	}
	buffer_size = StorageDeviceGetReadBufferSize(device);
	edi = (buffer_size + 0x370u) & 0x3FFFu;
	carry = edi != 0u;
	edi = 0u - edi;
	edi = 0u - (edi - edi - carry);
	buffer_size = StorageDeviceGetReadBufferSize(device);
	SavedGameBlockCount = edi + ((buffer_size + 0x370u) >> 14);
}

typedef volatile struct
{
	uint32_t at_0[2];
	uint32_t at_8[2];
} StorageDeviceQueryFreeSpace_Locals;

/* Queries the storage device at esi with xapi_GetDiskFreeSpaceExA and xapi_XGetDiskClusterSizeA, storing
   free-space fields at +0x28..+0x34 and the cluster size at +0x20, returning 1 on success and 0 when the
   device fields at +0xC/+0x10 are unset or the calls fail. */
void StorageDeviceQueryFreeSpace(uint32_t storage_device)
{
	StorageDeviceQueryFreeSpace_Locals *local = NULL;
	uint32_t eax = 0, ecx = 0, edi = 0, edx = 0, frame = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	local = (StorageDeviceQueryFreeSpace_Locals *)XBOX_PTR(frame);
	if (MEM32(storage_device + 0xCu) == 0u || MEM32(storage_device + 0x10u) == 0u)
	{
		g_esp = g_esp + 0x18u;
		return;
	}
	edi = storage_device + 1u;
	eax = x86_call(xapi_GetDiskFreeSpaceExA, 0x0012DA6Au, 4, edi, frame + 8u, frame, frame + 0x10u);
	if (eax == 0u)
	{
		g_esp = g_esp + 0x18u;
		return;
	}
	ecx = local->at_0[1];
	edx = local->at_8[0];
	MEM32(storage_device + 0x28u) = local->at_0[0];
	eax = local->at_8[1];
	MEM32(storage_device + 0x2Cu) = ecx;
	MEM32(storage_device + 0x30u) = edx;
	MEM32(storage_device + 0x34u) = eax;
	eax = x86_call(xapi_XGetDiskClusterSizeA, 0x0012DA90u, 1, edi);
	MEM32(storage_device + 0x20u) = eax;
	g_esp = g_esp + 0x18u;
}

/* Mounts the memory unit of the device record in esi (XMountMUA for its port and slot) unless it is the
   hard disk, already mounted or not present (answers 0): on success stores its drive letter and marks it
   mounted, else stores the error at +0x1C and answers it. */
uint32_t StorageDeviceMount(uint32_t ecx, uint32_t esi)
{
	uint8_t eax_2 = 0, ebx = 0;
	uint32_t eax = 0, ebp = 0, edi = 0, frame = 0;

	g_esp = g_esp - 4u;
	frame = g_esp;
	MEM32(frame) = ecx;
	if (MEM32(esi + 8u) != 0u || MEM32(esi + 0x10u) != 0u || MEM32(esi + 0xCu) == 0u)
	{
		g_esp = g_esp + 4u;
		return 0u;
	}
	eax = x86_call(XMountMUA, 0x0012DADDu, 3, MEM32(esi + 0x14u), MEM32(esi + 0x18u), frame + 3u);
	ebp = eax;
	if (ebp != 0u)
	{
		MEM32(esi + 0x1Cu) = ebp;
		MEM32(esi + 0x10u) = 0u;
		g_esp = g_esp + 4u;
		return ebp;
	}
	eax_2 = MEM8(frame + 3u);
	ebx = (uint8_t)eax_2;
	MEM8(esi) = eax_2;
	edi = esi + 1u;
	x86_call(xapi_lstrcpyA, 0x0012DAFCu, 2, edi, StorageDriveRootTemplate);
	MEM8(edi) = ebx;
	MEM32(esi + 0x1Cu) = ebp;
	MEM32(esi + 0x10u) = 1u;
	g_esp = g_esp + 4u;
	return ebp;
}

/* Begins a save-game signature with XCalculateSignatureBegin, feeds it the arguments through
   xapi_XCalculateSignatureUpdate and closes it with xapi_XapipCalculateSaveGameSignatureEnd, returning 0
   if the signature could not be started. */
void SaveGameCalculateSignature(uint32_t edx, uint32_t data, uint32_t size, uint32_t signature)
{
	uint32_t eax = 0, esi = 0, size_2 = 0;
	uint32_t signature_3 = 0, data_3 = 0;

	data_3 = data;
	signature_3 = signature;
	g_edx = edx;
	eax = x86_call(XCalculateSignatureBegin, 0x0012DB28u, 1, 0u);
	esi = eax;
	if (esi == 0xFFFFFFFFu)
		return;
	size_2 = size;
	x86_call(xapi_XCalculateSignatureUpdate, 0x0012DB43u, 3, esi, data_3, size_2);
	x86_call(xapi_XapipCalculateSaveGameSignatureEnd, 0x0012DB4Eu, 2, esi, signature_3);
}

/* Applies the memory units that were inserted (bits of arg0) or removed (bits of arg1) to
   vcStorageDevices: an inserted unit gets its port and slot and is mounted with StorageDeviceMount and
   its free space read (StorageDeviceQueryFreeSpace); a removed unit is unmounted (XUnmountMU) and its
   record cleared. */
void StorageDevicesApplyChanges(uint32_t inserted, uint32_t removed)
{
	uint32_t ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, mounted = 0, vc_storage_device = 0;
	uint32_t stack = 0, stack_8 = 0, removed_2 = 0, inserted_2 = 0;
	uint32_t t1 = 0;

	inserted_2 = inserted;
	removed_2 = removed;
	StorageDeviceQueryFreeSpace(vcStorageDevices);
	edi = 0u;
	stack = 0u;
	if (vcMemoryUnitCount == 0u)
		return;
	vc_storage_device = vcStorageDevices;
	ebp = 0u;
	do
	{
		ecx = edi >> 1;
		ebx = shl32(1u, (int)(ecx & 0x1Fu));
		t1 = edi & 1u;
		edi = t1;
		stack_8 = ebx;
		if (t1 != 0u)
			stack_8 = ebx << 16;
		if ((stack_8 & inserted_2) != 0u)
		{
			MEM32(vc_storage_device + ebp + 0x3DC58u) = edi;
			MEM32(vc_storage_device + ebp + 0x3DC54u) = ecx;
			MEM32(vc_storage_device + ebp + 0x3DC4Cu) = 1u;
			mounted = StorageDeviceMount(ecx, vc_storage_device + ebp + 0x3DC40u);
			if (mounted == 0u)
				StorageDeviceQueryFreeSpace(vcStorageDevices + ebp + 0x3DC40u);
			vc_storage_device = vcStorageDevices;
		}
		if (edi == 1u)
			ebx = ebx << 16;
		if ((removed_2 & ebx) != 0u)
		{
			esi = vc_storage_device + ebp + 0x3DC40u;
			ebx = 0u;
			if (MEM32(vc_storage_device + ebp + 0x3DC48u) == 0u && MEM32(esi + 0xCu) != ebx && MEM32(esi + 0x10u) != ebx)
			{
				x86_call(XUnmountMU, 0x0012DC33u, 2, MEM32(esi + 0x14u), MEM32(esi + 0x18u));
				MEM8(esi) = ebx;
				edi = esi + 1u;
				x86_call(xapi_lstrcpyA, 0x0012DC44u, 2, edi, StorageDriveRootTemplate);
				vc_storage_device = vcStorageDevices;
				MEM8(edi) = ebx;
				MEM32(esi + 0x10u) = ebx;
			}
			MEM32(vc_storage_device + ebp + 0x3DC4Cu) = ebx;
			x86_rep_stos32(vc_storage_device + ebp + 0x3DC40u, 0u, 0xF710u);
		}
		ebp += 0x3DC40u;
		edi = stack + 1u;
		stack = edi;
	} while (edi < vcMemoryUnitCount);
}

/* Allocates vcStorageDevices (one record of 0x3DC40 bytes for the hard disk and one for each memory
   unit, vcMemoryUnitCount plus 1) and sets up the first, the hard disk, as always present, ready and
   mounted with the drive letter U. */
uint32_t StorageDevicesInit(uint32_t edx)
{
	uint32_t edx_2 = 0, esi = 0, vc_storage_device = 0, vc_storage_device_count = 0, vc_storage_devices = 0;

	vc_storage_device_count = vcMemoryUnitCount + 1u;
	vcStorageDeviceCount = vc_storage_device_count;
	g_edx = edx;
	x86_call(crt_calloc, 0x0012DCA7u, 2, vc_storage_device_count, 0x3DC40u);
	vc_storage_devices = g_eax;
	esi = vc_storage_devices + 1u;
	vcStorageDevices = vc_storage_devices;
	MEM8(vc_storage_devices) = 0x55u;
	x86_call(xapi_lstrcpyA, 0x0012DCC1u, 2, esi, StorageDriveRootTemplate);
	edx_2 = g_edx;
	vc_storage_device = vcStorageDevices;
	MEM8(esi) = 0x55u;
	vcStorageDevice_hard_disk(vc_storage_device) = 1u;
	vcStorageDevice_present(vc_storage_device) = 1u;
	vcStorageDevice_mounted(vc_storage_device) = 1u;
	return edx_2;
}

/* Frees the vcStorageDevices array with crt_free. */
uint32_t StorageDevicesFree(uint32_t edx)
{
	g_edx = edx;
	x86_call(crt_free, 0x0012DCEBu, 1, vcStorageDevices);
	edx = g_edx;
	return edx;
}

/* Gets the device list with XGetDevices into vcStorageDevices, sets
   vcMemoryUnitsInserted/vcMemoryUnitsRemoved, and for each present memory unit fills its slot fields and
   calls StorageDeviceMount. */
void StorageDevicesEnumerate(void)
{
	uint32_t eax = 0, ecx = 0, edi = 0, edx = 0, i = 0, mounted = 0, vc_storage_device = 0, vc_storage_device_2 = 0;
	uint32_t t1 = 0;

	eax = x86_call(XGetDevices, 0x0012DCFCu, 1, 0x1871E8u);
	vc_storage_device_2 = vcStorageDevices;
	i = 0u;
	vcMemoryUnitsInserted = eax | 0x80000000u;
	vcMemoryUnitsRemoved = 0u;
	StorageDeviceQueryFreeSpace(vc_storage_device_2);
	if (vcMemoryUnitCount <= 0u)
		return;
	edi = 0u;
	do
	{
		ecx = i >> 1;
		eax = shl32(1u, (int)(ecx & 0x1Fu));
		t1 = i & 1u;
		edx = t1;
		if (t1 != 0u)
			eax = eax << 16;
		if ((vcMemoryUnitsInserted & eax) != 0u)
		{
			vc_storage_device = vcStorageDevices;
			MEM32(edi + vc_storage_device + 0x3DC58u) = edx;
			MEM32(edi + vc_storage_device + 0x3DC54u) = ecx;
			MEM32(edi + vc_storage_device + 0x3DC4Cu) = 1u;
			mounted = StorageDeviceMount(ecx, edi + vc_storage_device + 0x3DC40u);
			if (mounted == 0u)
				StorageDeviceQueryFreeSpace(edi + vcStorageDevices + 0x3DC40u);
		}
		edi += 0x3DC40u;
		i++;
	} while (i < vcMemoryUnitCount);
}

/* Unmounts every memory unit of vcStorageDevices that is present (XUnmountMU), clears its record and
   zeroes vcMemoryUnitsInserted and vcMemoryUnitsRemoved. */
uint32_t StorageDevicesUnmountAll(void)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, vc_storage_device = 0;
	uint32_t stack = 0;

	eax = vcMemoryUnitCount;
	ebx = 0u;
	stack = 0u;
	if (eax <= 0u)
	{
		vcMemoryUnitsInserted = ebx;
		vcMemoryUnitsRemoved = ebx;
		return eax;
	}
	vc_storage_device = vcStorageDevices;
	ebp = 0u;
	do
	{
		esi = vc_storage_device + ebp;
		if (MEM32(vc_storage_device + ebp + 0x3DC4Cu) != ebx)
		{
			if (MEM32(esi + 0x3DC48u) == ebx && MEM32(esi + 0x3DC4Cu) != ebx && MEM32(esi + 0x3DC50u) != ebx)
			{
				x86_call(XUnmountMU, 0x0012DDF9u, 2, MEM32(esi + 0x3DC54u), MEM32(esi + 0x3DC58u));
				MEM8(esi + 0x3DC40u) = ebx;
				edi = esi + 0x3DC41u;
				x86_call(xapi_lstrcpyA, 0x0012DE12u, 2, edi, StorageDriveRootTemplate);
				vc_storage_device = vcStorageDevices;
				MEM8(edi) = ebx;
				MEM32(esi + 0x3DC50u) = ebx;
			}
			MEM32(vc_storage_device + ebp + 0x3DC4Cu) = ebx;
			x86_rep_stos32(vc_storage_device + ebp + 0x3DC40u, 0u, 0xF710u);
		}
		ebp += 0x3DC40u;
		eax = stack + 1u;
		stack = eax;
	} while (eax < vcMemoryUnitCount);
	vcMemoryUnitsInserted = ebx;
	vcMemoryUnitsRemoved = ebx;
	return eax;
}

/* Returns the number of storage devices held in the global vcStorageDeviceCount. */
uint32_t StorageDeviceGetCount(void)
{
	return vcStorageDeviceCount;
}

/* Returns vcStorageEvent and clears it, also copying the globals at 0x248D54 and 0x1BAC54 into the two
   output pointers. */
uint32_t StorageEventTake(uint32_t result, uint32_t device)
{
	uint32_t eax = 0;

	eax = vcStorageEvent;
	MEM32(device) = vcStorageEventDevice;
	MEM32(result) = vcStorageEventResult;
	if (eax != 0u)
		vcStorageEvent = 0u;
	return eax;
}

/* Returns the present flag at offset +0xC of the storage device at arg0. */
uint32_t StorageDeviceGetPresent(uint32_t device)
{
	return MEM32(device * 0x3DC40u + vcStorageDevices + 0xCu);
}

/* Returns 1 when the storage device at arg0 has both its +0xC and +0x10 fields set, otherwise 0. */
uint32_t StorageDeviceIsReady(uint32_t device)
{
	uint32_t eax = 0;

	eax = device * 0x3DC40u + vcStorageDevices;
	if (MEM32(eax + 0xCu) == 0u || MEM32(eax + 0x10u) == 0u)
		return 0u;
	return 1u;
}

/* Returns the device's free space at +0x30 (0xFFFFFFFF when +0x34 is set), or 0 when the device is not
   present. */
uint32_t StorageDeviceGetFreeSpace(uint32_t device)
{
	uint32_t eax = 0;

	eax = device * 0x3DC40u + vcStorageDevices;
	if (MEM32(eax + 0xCu) == 0u)
		return 0u;
	if (MEM32(eax + 0x34u) == 0u)
		return MEM32(eax + 0x30u);
	return 0xFFFFFFFFu;
}

/* Returns the file/entry count at +0x38 of the storage device at arg0, or 0 when the device is not
   present. */
uint32_t StorageDeviceGetFileCount(uint32_t device)
{
	uint32_t eax = 0;

	eax = device * 0x3DC40u + vcStorageDevices;
	if (MEM32(eax + 0xCu) != 0u)
		return MEM32(eax + 0x38u);
	return 0u;
}

/* When the device's entry count is positive, copies the 0x26-dword entry at arg1 (stride 0x98) into
   arg2. */
void StorageDeviceCopyFileEntry(uint32_t device, uint32_t index, uint32_t destination)
{
	uint32_t eax = 0, ecx = 0, vc_storage_device = 0;

	eax = device * 0x3DC40u;
	vc_storage_device = vcStorageDevices;
	ecx = MEM32(eax + vc_storage_device + 0x38u);
	eax += vc_storage_device;
	if ((int32_t)ecx <= 0)
		return;
	x86_rep_movs32(destination, index * 0x98u + eax + 0x3Cu, 0x26u);
}

/* Returns the device's cluster size (+0x20) doubled plus 0x1018, or 0 when the device is not present. */
uint32_t StorageDeviceGetReadBufferSize(uint32_t device)
{
	uint32_t eax = 0;

	eax = device * 0x3DC40u + vcStorageDevices;
	if (MEM32(eax + 0xCu) == 0u)
		return 0u;
	return MEM32(eax + 0x20u) * 2u + 0x1018u;
}

/* Converts the UTF-16 string at arg0 to single-byte characters at arg1, writing 1 for code units above
   0xFF. */
void StringUtf16ToAnsi(uint32_t source, uint32_t destination)
{
	uint16_t eax = 0;
	uint32_t ecx = 0, edx = 0;

	ecx = source;
	eax = MEM16(ecx);
	if (eax == 0u)
	{
		MEM8(destination) = 0u;
		return;
	}
	edx = destination;
	do
	{
		if (eax <= 0xFFu)
			MEM8(edx) = MEM8(ecx);
		else
			MEM8(edx) = 1u;
		eax = MEM16(ecx + 2u);
		ecx += 2u;
		edx++;
	} while (eax != 0u);
	MEM8(edx) = (uint8_t)eax;
}

/* Reads the drive letter of the vcStorageDevices entry for arg0, converts it with XMUNameFromDriveLetter
   and copies the result via StringUtf16ToAnsi, returning 1 when the device is present and 0 otherwise. */
void StorageDeviceGetDriveLetterName(uint32_t device, uint32_t name)
{
	uint32_t eax = 0, frame = 0;
	uint32_t name_2 = 0;

	g_esp = g_esp - 0x40u;
	frame = g_esp;
	name_2 = name;
	eax = device;
	if (eax != 0u)
	{
		eax = eax * 0x3DC40u + vcStorageDevices;
		if (MEM32(eax + 0x10u) == 0u)
		{
			g_esp = g_esp + 0x40u;
			return;
		}
		x86_call(XMUNameFromDriveLetter, 0x0012E040u, 3, (int8_t)MEM8(eax), frame, 0x20u);
		StringUtf16ToAnsi(frame, name_2);
		g_esp = g_esp + 0x40u;
		return;
	}
	g_esp = g_esp + 0x40u;
}

typedef volatile struct
{
	uint32_t at_0[3];
	uint32_t blocks_needed;
} SystemLaunchDashboardForBlocks_Locals;

/* Calls XLaunchNewImageA with no image (NULL: the dashboard) and a launch record whose words are 2, 0,
   0x55 and the number it is given: the 16 KB blocks the storage device is short of for the saved games
   (MainMenuScreenUpdate passes the blocks they need minus what the device's game takes). */
uint32_t SystemLaunchDashboardForBlocks(uint32_t blocks_needed)
{
	SystemLaunchDashboardForBlocks_Locals *local = NULL;
	uint32_t blocks_needed_2 = 0, eax = 0, frame = 0;

	g_esp = g_esp - 0xC00u;
	frame = g_esp;
	local = (SystemLaunchDashboardForBlocks_Locals *)XBOX_PTR(frame);
	blocks_needed_2 = blocks_needed;
	local->at_0[0] = 2u;
	local->at_0[1] = 0u;
	local->at_0[2] = 0x55u;
	local->blocks_needed = blocks_needed_2;
	eax = x86_call(XLaunchNewImageA, 0x0012E0A5u, 2, 0u, frame);
	g_esp = g_esp + 0xC00u;
	return eax;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t at_4;
} MemoryUnitUpdateDeviceChanges_Locals;

/* Polls XGetDeviceChanges for the memory-unit device and folds the results into vcMemoryUnitsInserted
   and vcMemoryUnitsRemoved, scanning vcMemoryUnitCount to set vcStorageEvent to 0xC on removal or 0xB on
   insertion. */
void MemoryUnitUpdateDeviceChanges(void)
{
	MemoryUnitUpdateDeviceChanges_Locals *local = NULL;
	uint32_t eax = 0, ecx = 0, edi = 0, esi = 0, frame = 0, i = 0, i_2 = 0, vc_memory_units_inserted = 0;

	g_esp = g_esp - 8u;
	frame = g_esp;
	local = (MemoryUnitUpdateDeviceChanges_Locals *)XBOX_PTR(frame);
	x86_call(XGetDeviceChanges, 0x0012E0C7u, 3, 0x1871E8u, frame + 4u, frame);
	eax = local->at_4;
	ecx = local->at_0;
	if (eax != 0u || ecx != 0u)
	{
		StorageDevicesApplyChanges(eax, ecx);
		ecx = local->at_0;
		eax = local->at_4;
	}
	vc_memory_units_inserted = (~ecx & vcMemoryUnitsInserted) | eax;
	eax = (~eax & vcMemoryUnitsRemoved) | ecx;
	ecx = vcStorageEvent;
	vcStorageEventResult = 1u;
	vcMemoryUnitsInserted = vc_memory_units_inserted;
	vcMemoryUnitsRemoved = eax;
	if (ecx != 0u)
	{
		g_esp = g_esp + 8u;
		return;
	}
	if (vc_memory_units_inserted == 0u)
	{
		if (eax == 0u)
		{
			g_esp = g_esp + 8u;
			return;
		}
		edi = vcMemoryUnitCount;
		i_2 = 0u;
		if (edi == 0u)
		{
			g_esp = g_esp + 8u;
			return;
		}
		for (;;)
		{
			esi = shl32(1u, (int)((i_2 >> 1) & 0x1Fu));
			if ((i_2 & 1u) != 0u)
				esi = esi << 16;
			if ((esi & eax) != 0u)
				break;
			i_2++;
			if (edi <= i_2)
			{
				g_esp = g_esp + 8u;
				return;
			}
		}
		esi = shl32(1u, (int)((i_2 >> 1) & 0x1Fu));
		if ((i_2 & 1u) != 0u)
			esi = esi << 16;
		vcMemoryUnitsRemoved = eax & ~esi;
		vcStorageEvent = 0xCu;
		vcStorageEventDevice = i_2 + 1u;
		g_esp = g_esp + 8u;
		return;
	}
	if ((int32_t)vc_memory_units_inserted < 0)
	{
		vcMemoryUnitsInserted = vc_memory_units_inserted & 0x7FFFFFFFu;
		vcStorageEvent = 0xBu;
		vcStorageEventDevice = 0u;
		g_esp = g_esp + 8u;
		return;
	}
	edi = vcMemoryUnitCount;
	i = 0u;
	if (edi == 0u)
	{
		g_esp = g_esp + 8u;
		return;
	}
	for (;;)
	{
		esi = shl32(1u, (int)((i >> 1) & 0x1Fu));
		if ((i & 1u) != 0u)
			esi = esi << 16;
		if ((esi & vc_memory_units_inserted) != 0u)
			break;
		i++;
		if (edi <= i)
		{
			g_esp = g_esp + 8u;
			return;
		}
	}
	esi = shl32(1u, (int)((i >> 1) & 0x1Fu));
	if ((i & 1u) != 0u)
		esi = esi << 16;
	vcStorageEventDevice = i + 1u;
	vcMemoryUnitsInserted = vc_memory_units_inserted & ~esi;
	vcStorageEvent = 0xBu;
	g_esp = g_esp + 8u;
}

typedef volatile struct
{
	uint32_t at_0;
} MemoryUnitAnyDeviceChanged_Locals;

/* Polls XGetDeviceChanges for the memory-unit device and returns whether any change was reported. */
uint32_t MemoryUnitAnyDeviceChanged(void)
{
	MemoryUnitAnyDeviceChanged_Locals *local = NULL;
	uint32_t zero = 0;
	uint32_t frame = 0;

	g_esp = g_esp - 8u;
	frame = g_esp;
	local = (MemoryUnitAnyDeviceChanged_Locals *)XBOX_PTR(frame);
	x86_call(XGetDeviceChanges, 0x0012E257u, 3, 0x1871E8u, frame, frame + 4u);
	zero = local->at_0 == 0u;
	g_esp = g_esp + 8u;
	return zero == 0u;
}

typedef volatile struct
{
	uint16_t at_0;
	uint8_t at_2;
	uint8_t gap_3[3];
	uint8_t at_6;
	uint8_t gap_7[1];
	uint8_t at_8;
	uint8_t gap_9[1];
	uint8_t at_A;
	uint8_t gap_B[1];
	uint8_t at_C;
	uint8_t gap_D[11];
	uint32_t at_18;
} StorageSaveGameReadFileInfo_Locals;

/* Opens the data file of a save game of the device (its folder with GameXsvText), reads its time
   (xapi_GetFileTime, turned to local time and a system time) into the save's entry and answers its size,
   0 when it cannot be opened. StorageDeviceScanSaveGames calls it for each save. */
uint32_t StorageSaveGameReadFileInfo(uint32_t eax, uint32_t ecx)
{
	StorageSaveGameReadFileInfo_Locals *local = NULL;
	uint8_t ecx_2 = 0, edx = 0;
	uint16_t edx_2 = 0;
	uint32_t eax_2 = 0, ebx = 0, edi = 0, esi = 0, frame = 0;

	g_esp = g_esp - 0x13Cu;
	frame = g_esp;
	local = (StorageSaveGameReadFileInfo_Locals *)XBOX_PTR(frame);
	esi = ecx;
	edi = eax * 0x3DC40u + vcStorageDevices;
	x86_call(xapi_lstrcpynA, 0x0012E2A4u, 3, frame + 0x38u, (esi + 0x2Fu) * 0x344u + edi, 0x104u);
	x86_call(xapi_lstrcatA, 0x0012E2B3u, 2, frame + 0x38u, GameXsvText_VA);
	x86_call(xapi_CreateFileA, 0x0012E2CCu, 6, frame + 0x38u, 0x80000000u, 0u, 0u, 3u, 0u);
	eax_2 = g_eax;
	ebx = eax_2;
	if (ebx == 0xFFFFFFFFu)
	{
		g_esp = g_esp + 0x13Cu;
		return 0u;
	}
	x86_call(xapi_GetFileSizeEx, 0x0012E2EAu, 2, ebx, frame + 0x18u);
	eax_2 = x86_call(xapi_GetFileTime, 0x0012E2FFu, 4, ebx, frame + 0x30u, frame + 0x28u, frame + 0x20u);
	if (eax_2 != 0u)
	{
		x86_call(xapi_FileTimeToLocalFileTime, 0x0012E312u, 2, frame + 0x20u, frame + 0x10u);
		x86_call(xapi_FileTimeToSystemTime, 0x0012E321u, 2, frame + 0x10u, frame);
		edx = local->at_A;
		eax_2 = esi * 0x98u + edi;
		MEM8(eax_2 + 0xCBu) = local->at_8;
		ecx_2 = local->at_C;
		MEM8(eax_2 + 0xCAu) = edx;
		edx = local->at_6;
		MEM8(eax_2 + 0xC9u) = ecx_2;
		ecx_2 = local->at_2;
		MEM8(eax_2 + 0xCCu) = edx;
		edx_2 = local->at_0;
		MEM8(eax_2 + 0xC8u) = 0u;
		MEM8(eax_2 + 0xCDu) = ecx_2;
		MEM16(eax_2 + 0xCEu) = edx_2;
	}
	x86_call(xapi_CloseHandle, 0x0012E375u, 1, ebx);
	g_esp = g_esp + 0x13Cu;
	return local->at_18;
}

/* Enumerates the save games of storage device arg0 with XFindFirstSaveGame and XFindNextSaveGame up to
   0x20 entries, fills each entry using StringUtf16ToAnsi and StorageSaveGameReadFileInfo, closes the
   search with XFindClose, and sets vcStorageEvent to 5. */
void StorageDeviceScanSaveGames(uint32_t device)
{
	uint32_t device_2 = 0, eax = 0, ebp = 0, ecx = 0, edi = 0, esi = 0, i = 0;
	uint32_t device_3 = 0;

	device_3 = device;
	device_2 = device;
	esi = device_2 * 0x3DC40u + vcStorageDevices;
	vcStorageEventDevice = device_2;
	i = 0u;
	if (MEM32(esi + 0xCu) == 0u || MEM32(esi + 0x10u) == i)
	{
		vcStorageEventResult = i;
		vcStorageEvent = 5u;
		return;
	}
	StorageDeviceQueryFreeSpace(esi);
	MEM32(esi + 0x38u) = i;
	eax = x86_call(xapi_XFindFirstSaveGame, 0x0012E3E8u, 2, esi + 1u, esi + 0x983Cu);
	edi = eax;
	if (edi == 0xFFFFFFFFu)
	{
		vcStorageEventResult = i;
		vcStorageEvent = 5u;
		return;
	}
	MEM32(esi + 0x38u) = 1u;
	eax = x86_call(xapi_XFindNextSaveGame, 0x0012E419u, 2, edi, esi + 0x9B80u);
	if (eax != 0u)
	{
		do
		{
			ecx = MEM32(esi + 0x38u) + 1u;
			eax = ecx;
			MEM32(esi + 0x38u) = ecx;
			if ((int32_t)eax > 0x20)
				break;
			eax = x86_call(xapi_XFindNextSaveGame, 0x0012E442u, 2, edi, eax * 0x344u + esi + 0x983Cu);
		} while (eax != 0u);
	}
	x86_call(xapi_XFindClose, 0x0012E44Cu, 1, edi);
	if ((int32_t)MEM32(esi + 0x38u) <= (int32_t)i)
	{
		vcStorageEventResult = 1u;
		vcStorageEvent = 5u;
		return;
	}
	ebp = esi + 0x9A80u;
	edi = esi + 0xBCu;
	do
	{
		StringUtf16ToAnsi(ebp, edi - 0x80u);
		eax = device_3;
		eax = StorageSaveGameReadFileInfo(eax, i);
		MEM32(edi) = eax - 0x18u;
		ebp += 0x344u;
		edi += 0x98u;
		i++;
	} while ((int32_t)i < (int32_t)MEM32(esi + 0x38u));
	vcStorageEventResult = 1u;
	vcStorageEvent = 5u;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t at_4;
} StorageDeviceReadSaveGame_Locals;

/* Reads save game arg1 of device arg0 into the buffer at arg2: opens its data file, checks the 0x18-byte
   header holds the size arg3, reads the data and checks its signature (SaveGameCalculateSignature)
   against the header's; sets vcStorageEvent to 6 and answers 1 when it matches, else sets it to 0xE and
   answers 0. */
uint32_t StorageDeviceReadSaveGame(uint32_t device, uint32_t save_index, uint32_t buffer, uint32_t size)
{
	StorageDeviceReadSaveGame_Locals *local = NULL;
	uint32_t zero = 0;
	uint32_t device_2 = 0, eax = 0, ebx = 0, edi = 0, edx = 0, esi = 0, frame = 0;
	uint32_t size_3 = 0, buffer_2 = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 0x134u;
	frame = g_esp;
	local = (StorageDeviceReadSaveGame_Locals *)XBOX_PTR(frame);
	buffer_2 = buffer;
	size_3 = size;
	device_2 = device;
	edx = device_2 * 0x3DC40u + vcStorageDevices;
	vcStorageEventDevice = device_2;
	if (MEM32(edx + 0xCu) == 0u || MEM32(edx + 0x10u) == 0u)
	{
		x86_call(xapi_GetLastError, 0x0012E59Bu, 0);
		vcStorageEventResult = 0u;
		vcStorageEvent = 0xEu;
		g_esp = g_esp + 0x134u;
		return 0u;
	}
	x86_rep_stos32(frame + 4u, 0u, 6u);
	save_index = (save_index + 0x2Fu) * 0x344u + edx;
	x86_call(xapi_lstrcpynA, 0x0012E517u, 3, frame + 0x30u, save_index, 0x104u);
	x86_call(xapi_lstrcatA, 0x0012E526u, 2, frame + 0x30u, GameXsvText_VA);
	x86_call(xapi_CreateFileA, 0x0012E53Fu, 6, frame + 0x30u, 0x80000000u, 0u, 0u, 3u, 0u);
	eax = g_eax;
	esi = eax;
	if (esi == 0xFFFFFFFFu)
	{
		x86_call(xapi_GetLastError, 0x0012E59Bu, 0);
		vcStorageEventResult = 0u;
		vcStorageEvent = 0xEu;
		g_esp = g_esp + 0x134u;
		return 0u;
	}
	x86_call(xapi_ReadFile, 0x0012E55Au, 5, esi, frame + 4u, 0x18u, frame, 0u);
	eax = g_eax;
	if (eax == 0u || local->at_0 < 0x18u)
	{
		x86_call(xapi_GetLastError, 0x0012E59Bu, 0);
		vcStorageEventResult = 0u;
		vcStorageEvent = 0xEu;
		g_esp = g_esp + 0x134u;
		return 0u;
	}
	edi = size_3;
	if (edi != local->at_4)
	{
		x86_call(xapi_GetLastError, 0x0012E59Bu, 0);
		vcStorageEventResult = 0u;
		vcStorageEvent = 0xEu;
		g_esp = g_esp + 0x134u;
		return 0u;
	}
	ebx = buffer_2;
	x86_call(xapi_ReadFile, 0x0012E588u, 5, esi, ebx, edi, frame, 0u);
	eax = g_eax;
	if (eax == 0u || local->at_0 != edi || (int32_t)edi <= 0)
	{
		x86_call(xapi_GetLastError, 0x0012E59Bu, 0);
		vcStorageEventResult = 0u;
		vcStorageEvent = 0xEu;
		g_esp = g_esp + 0x134u;
		return 0u;
	}
	x86_call(xapi_CloseHandle, 0x0012E5C1u, 1, esi);
	edx = g_edx;
	SaveGameCalculateSignature(edx, ebx, edi, frame + 0x1Cu);
	edi = frame + 8u;
	esi = frame + 0x1Cu;
	t1 = x86_repe_cmps32(esi, edi, 5u);
	zero = MEM32(esi + (t1 * 4u - 4u)) == MEM32(edi + (t1 * 4u - 4u));
	if (zero == 0u)
	{
		vcStorageEventResult = 0u;
		vcStorageEvent = 0xEu;
		g_esp = g_esp + 0x134u;
		return 0u;
	}
	vcStorageEventResult = 1u;
	vcStorageEvent = 6u;
	g_esp = g_esp + 0x134u;
	return 1u;
}

typedef volatile struct
{
	uint32_t at_0;
	uint8_t gap_4[8];
	uint16_t at_C[2];
	uint8_t gap_10[4];
	uint32_t at_14;
} StorageDeviceWriteSaveGame_Locals;

/* Creates a save game on device arg0 named arg1 with the time added (and a mark when the name is already
   taken), with XCreateSaveGame, then writes the 0x18-byte header (its size and signature) and the data
   of arg3 and arg4 bytes into its data file; sets vcStorageEvent to 7 and answers 1, or on an error sets
   it by the error and answers 0. StorageDeviceCreateSaveGame calls it. */
void StorageDeviceWriteSaveGame(uint32_t ebx, uint32_t device, uint32_t name, uint32_t data, uint32_t size)
{
	StorageDeviceWriteSaveGame_Locals *local = NULL;
	uint32_t zero = 0;
	uint16_t eax = 0;
	uint32_t device_2 = 0, eax_2 = 0, ebp = 0, ebx_2 = 0, edi = 0, edx = 0, esi = 0, frame = 0, i = 0, name_2 = 0;
	uint32_t stack = 0, stack_44C = 0, stack_450 = 0, size_3 = 0, data_3 = 0;

	g_esp = g_esp - 0x434u;
	frame = g_esp;
	local = (StorageDeviceWriteSaveGame_Locals *)XBOX_PTR(frame);
	data_3 = data;
	size_3 = size;
	device_2 = device;
	esi = device_2 * 0x3DC40u + vcStorageDevices;
	vcStorageEventDevice = device_2;
	ebp = 0u;
	if (MEM32(esi + 0xCu) == 0u || MEM32(esi + 0x10u) == 0u)
	{
		eax_2 = x86_call(xapi_GetLastError, 0x0012E8A6u, 0);
		vcStorageEventResult = 0u;
		if (eax_2 != 0u)
		{
			zero = eax_2 - 0x48Fu == 0u;
			vcStorageEvent = (((zero == 0u) - 1u) & 0xCu) + 1u;
		}
		if (ebp != 0u)
			x86_call(xapi_CloseHandle, 0x0012E8D3u, 1, ebp);
		g_esp = g_esp + 0x434u;
		return;
	}
	x86_call(xapi_GetLocalTime, 0x0012E655u, 1, frame + 4u);
	name_2 = name;
	g_ebx = ebx;
	x86_call(xapi_wsprintfW, 0x0012E66Cu, 3, frame + 0x2Cu, SavedGameNameFormat_VA, name_2);
	eax = local->at_C[0];
	if (eax >= 0xAu)
	{
		if (eax <= 0xCu)
		{
			stack = eax - 0xCu;
			stack_44C = SavedGameNameNumberFormat_VA;
			stack_450 = frame + 0x12Cu;
		}
		else
		{
			stack = eax - 0xCu;
			stack_44C = SavedGameNameNumberFormat_VA;
			stack_450 = frame + 0x12Cu;
		}
	}
	else
	{
		stack = eax;
		stack_44C = SavedGameNameSmallNumberFormat_VA;
		stack_450 = frame + 0x12Cu;
	}
	g_ebx = ebx;
	x86_call(xapi_wsprintfW, 0x0012E6C2u, 3, stack_450, stack_44C, stack);
	x86_call(crt_wcscat, 0x0012E6D7u, 2, frame + 0x2Cu, frame + 0x12Cu);
	eax = local->at_C[1];
	if (eax >= 0xAu)
	{
		stack = eax;
		stack_44C = SavedGameNameNumberFormat_VA;
		stack_450 = frame + 0x12Cu;
	}
	else
	{
		stack = eax;
		stack_44C = SavedGameNameSmallNumberFormat_VA;
		stack_450 = frame + 0x12Cu;
	}
	g_ebx = ebx;
	x86_call(xapi_wsprintfW, 0x0012E70Eu, 3, stack_450, stack_44C, stack);
	x86_call(crt_wcscat, 0x0012E723u, 2, frame + 0x2Cu, frame + 0x12Cu);
	if (local->at_C[0] <= 0xCu)
	{
		stack = SavedGameNameAmText_VA;
		stack_44C = frame + 0x2Cu;
	}
	else
	{
		stack = SavedGameNamePmText_VA;
		stack_44C = frame + 0x2Cu;
	}
	x86_call(crt_wcscat, 0x0012E749u, 2, stack_44C, stack);
	i = 0u;
	if ((int32_t)MEM32(esi + 0x38u) > 0)
	{
		do
		{
			eax_2 = x86_call(crt_wcscmp, 0x0012E77Au, 2, frame + 0x2Cu, i * 0x344u + esi + 0x9A80u);
			if (eax_2 == 0u)
			{
				x86_call(crt_wcscat, 0x0012E790u, 2, frame + 0x2Cu, SavedGameNameRepeatSuffix_VA);
				i = 0u;
			}
			i++;
		} while ((int32_t)i < (int32_t)MEM32(esi + 0x38u));
	}
	eax_2 = x86_call(xapi_XCreateSaveGame, 0x0012E7BAu, 6, esi + 1u, frame + 0x2Cu, 1u, 0u, frame + 0x330u, 0x104u);
	if (eax_2 != 0u)
	{
		eax_2 = x86_call(xapi_GetLastError, 0x0012E8A6u, 0);
		vcStorageEventResult = 0u;
		if (eax_2 != 0u)
		{
			zero = eax_2 - 0x48Fu == 0u;
			vcStorageEvent = (((zero == 0u) - 1u) & 0xCu) + 1u;
		}
		if (ebp != 0u)
			x86_call(xapi_CloseHandle, 0x0012E8D3u, 1, ebp);
		g_esp = g_esp + 0x434u;
		return;
	}
	x86_call(xapi_lstrcpynA, 0x0012E7DCu, 3, frame + 0x22Cu, frame + 0x330u, 0x104u);
	x86_call(xapi_lstrcatA, 0x0012E7EEu, 2, frame + 0x22Cu, GameXsvText_VA);
	edx = g_edx;
	g_edx = edx;
	eax_2 = x86_call(XCalculateSignatureBegin, 0x0012E7F5u, 1, 0u);
	edi = size_3;
	ebx_2 = data_3;
	esi = eax_2;
	if (esi != 0xFFFFFFFFu)
	{
		x86_call(xapi_XCalculateSignatureUpdate, 0x0012E812u, 3, esi, ebx_2, edi);
		x86_call(xapi_XapipCalculateSaveGameSignatureEnd, 0x0012E81Du, 2, esi, frame + 0x18u);
	}
	local->at_14 = edi;
	x86_call(xapi_CreateFileA, 0x0012E83Du, 6, frame + 0x22Cu, 0x40000000u, 0u, 0u, 2u, 0u);
	eax_2 = g_eax;
	ebp = eax_2;
	if (ebp == 0xFFFFFFFFu)
	{
		eax_2 = x86_call(xapi_GetLastError, 0x0012E8A6u, 0);
		vcStorageEventResult = 0u;
		if (eax_2 != 0u)
		{
			zero = eax_2 - 0x48Fu == 0u;
			vcStorageEvent = (((zero == 0u) - 1u) & 0xCu) + 1u;
		}
		if (ebp != 0u)
			x86_call(xapi_CloseHandle, 0x0012E8D3u, 1, ebp);
		g_esp = g_esp + 0x434u;
		return;
	}
	eax_2 = x86_call(xapi_WriteFile, 0x0012E858u, 5, ebp, frame + 0x14u, 0x18u, frame, 0u);
	if (eax_2 == 0u || local->at_0 != 0x18u)
	{
		eax_2 = x86_call(xapi_GetLastError, 0x0012E8A6u, 0);
		vcStorageEventResult = 0u;
		if (eax_2 != 0u)
		{
			zero = eax_2 - 0x48Fu == 0u;
			vcStorageEvent = (((zero == 0u) - 1u) & 0xCu) + 1u;
		}
		if (ebp != 0u)
			x86_call(xapi_CloseHandle, 0x0012E8D3u, 1, ebp);
		g_esp = g_esp + 0x434u;
		return;
	}
	eax_2 = x86_call(xapi_WriteFile, 0x0012E872u, 5, ebp, ebx_2, edi, frame, 0u);
	if (eax_2 == 0u || edi != local->at_0)
	{
		eax_2 = x86_call(xapi_GetLastError, 0x0012E8A6u, 0);
		vcStorageEventResult = 0u;
		if (eax_2 != 0u)
		{
			zero = eax_2 - 0x48Fu == 0u;
			vcStorageEvent = (((zero == 0u) - 1u) & 0xCu) + 1u;
		}
		if (ebp != 0u)
			x86_call(xapi_CloseHandle, 0x0012E8D3u, 1, ebp);
		g_esp = g_esp + 0x434u;
		return;
	}
	x86_call(xapi_CloseHandle, 0x0012E882u, 1, ebp);
	vcStorageEventResult = 1u;
	vcStorageEvent = 7u;
	g_esp = g_esp + 0x434u;
}

/* Deletes the save game at index arg1 on storage device arg0 with XDeleteSaveGame and sets
   vcStorageEvent to 8. */
void StorageDeviceDeleteSaveGame(uint32_t device, uint32_t index)
{
	uint32_t device_2 = 0, esi = 0;

	device_2 = device;
	esi = device_2 * 0x3DC40u + vcStorageDevices;
	vcStorageEventDevice = device_2;
	if (MEM32(esi + 0xCu) != 0u && MEM32(esi + 0x10u) != 0u)
	{
		index = index * 0x344u + esi + 0x9A80u;
		x86_call(xapi_XDeleteSaveGame, 0x0012E923u, 2, esi + 1u, index);
		MEM32(esi + 0x38u) = 0u;
		vcStorageEventResult = 0u;
		vcStorageEvent = 8u;
	}
}

void StorageDeviceCreateSaveGame_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	StorageDeviceCreateSaveGame(g_ebx, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void StorageDeviceComputeReadBufferBlocks_entry(void)
{
	StorageDeviceComputeReadBufferBlocks(g_esi);
	g_esp += 4u;
}

void StorageDeviceQueryFreeSpace_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	StorageDeviceQueryFreeSpace(g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void StorageDeviceMount_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = StorageDeviceMount(g_ecx, g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SaveGameCalculateSignature_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SaveGameCalculateSignature(g_edx, ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void StorageDevicesApplyChanges_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	StorageDevicesApplyChanges(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void StorageDevicesInit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = StorageDevicesInit(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void StorageDevicesFree_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = StorageDevicesFree(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void StorageDevicesEnumerate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	StorageDevicesEnumerate();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void StorageDevicesUnmountAll_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = StorageDevicesUnmountAll();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void StorageDeviceGetCount_entry(void)
{
	g_eax = StorageDeviceGetCount();
	g_esp += 4u;
}

void StorageEventTake_entry(void)
{
	g_eax = StorageEventTake(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void StorageDeviceGetPresent_entry(void)
{
	g_eax = StorageDeviceGetPresent(ARG32(0));
	g_esp += 4u;
}

void StorageDeviceIsReady_entry(void)
{
	g_eax = StorageDeviceIsReady(ARG32(0));
	g_esp += 4u;
}

void StorageDeviceGetFreeSpace_entry(void)
{
	g_eax = StorageDeviceGetFreeSpace(ARG32(0));
	g_esp += 4u;
}

void StorageDeviceGetFileCount_entry(void)
{
	g_eax = StorageDeviceGetFileCount(ARG32(0));
	g_esp += 4u;
}

void StorageDeviceCopyFileEntry_entry(void)
{
	StorageDeviceCopyFileEntry(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void StorageDeviceGetReadBufferSize_entry(void)
{
	g_eax = StorageDeviceGetReadBufferSize(ARG32(0));
	g_esp += 4u;
}

void StringUtf16ToAnsi_entry(void)
{
	StringUtf16ToAnsi(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void StorageDeviceGetDriveLetterName_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	StorageDeviceGetDriveLetterName(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SystemLaunchDashboardForBlocks_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SystemLaunchDashboardForBlocks(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MemoryUnitUpdateDeviceChanges_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	MemoryUnitUpdateDeviceChanges();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MemoryUnitAnyDeviceChanged_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MemoryUnitAnyDeviceChanged();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void StorageSaveGameReadFileInfo_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = StorageSaveGameReadFileInfo(g_eax, g_ecx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void StorageDeviceScanSaveGames_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	StorageDeviceScanSaveGames(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void StorageDeviceReadSaveGame_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = StorageDeviceReadSaveGame(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void StorageDeviceWriteSaveGame_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	StorageDeviceWriteSaveGame(g_ebx, ARG32(0), ARG32(1), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void StorageDeviceDeleteSaveGame_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	StorageDeviceDeleteSaveGame(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
