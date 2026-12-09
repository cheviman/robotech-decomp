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

/* Builds a save-game name from the format strings at 0x1EA31C/0x18F948, retries it against
   SavedGamesContainsName, fills 0x1EA314 with vcRandom bytes, then creates the save via
   StorageDeviceWriteSaveGame and sets SavedGameDevice; or deletes the existing save with
   StorageDeviceDeleteSaveGame when the slot is in use. */
uint32_t StorageDeviceCreateSaveGame(uint32_t ebx, uint32_t device, uint32_t slot)
{
	uint8_t ecx = 0;
	uint32_t arg2 = 0, buffer = 0, count = 0, data = 0, destination = 0, eax = 0, ebp = 0, ecx_2 = 0, edi = 0, edx = 0, esi = 0, format = 0, ignored = 0, index = 0, name = 0, name_2 = 0, size = 0, slot_2 = 0, source = 0;
	uint32_t saved_device = 0;

	g_esp = g_esp - 0x104u;
	saved_device = device;
	eax = device;
	esi = eax * 0x370Cu;
	edx = MEM32(esi + StorageDeviceSavedGames + 0x3700u);
	edi = slot;
	ebp = 0u;
	SavedGamesTask = 4u;
	if ((int32_t)edx <= (int32_t)edi || (int32_t)edi < 0)
	{
		for (;;)
		{
			count = 0x80u;
			edx = g_esp;
			source = SavedGameName_VA;
			destination = edx;
			g_edx = edx;
			x86_call(crt_strncpy, 0x0002E344u, 3, destination, source, count);
			edx = g_edx;
			MEM8(g_esp + 0x80u) = 0u;
			if ((int32_t)ebp > 0)
			{
				arg2 = ebp;
				format = SavedGameNumberSuffixFormat_VA;
				buffer = g_esp + 0x84u;
				g_edx = edx;
				x86_call(crt_sprintf, 0x0002E36Au, 3, buffer, format, arg2);
				eax = g_esp + 0x84u;
				edx = eax + 1u;
				do
				{
					ecx = MEM8(eax);
					eax++;
				} while (ecx != 0u);
				edx = eax - edx;
				eax = g_esp;
				esi = eax + 1u;
				do
				{
					ecx = MEM8(eax);
					eax++;
				} while (ecx != 0u);
				if (eax - esi + edx > 0x80u)
					MEM8(g_esp + 0x80u - edx) = 0u;
				eax = g_esp + 0x84u;
				edx = eax;
				do
				{
					ecx = MEM8(eax);
					eax++;
				} while (ecx != 0u);
				eax -= edx;
				edi = g_esp - 1u;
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
			edi = saved_device;
			name_2 = g_esp;
			slot_2 = edi;
			eax = SavedGamesContainsName(slot_2, name_2);
			if (eax == 0u)
				break;
			ebp++;
		}
		eax = 0u;
		do
		{
			ecx = MEM8(g_esp + eax);
			MEM8(eax + SavedGameLoadedFileName_VA) = ecx;
			eax++;
		} while (ecx != 0u);
		esi = 0u;
		do
		{
			x86_call(vcRandom_entry, 0x0002E416u, 0);
			eax = g_eax;
			ignored = g_ecx;
			SavedGameSignature(esi) = eax;
			esi++;
		} while ((int32_t)esi < 8);
		size = 0x2E4u;
		data = SavedGameSignature_VA;
		arg2 = 1u;
		name = SavedGameName_VA;
		device = edi;
		SavedGameVersion = 7u;
		g_ebx = ebx;
		x86_call(StorageDeviceWriteSaveGame, 0x0002E448u, 5, device, name, arg2, data, size);
		SavedGameDevice = edi;
		g_esp = g_esp + 0x104u;
		return ebx;
	}
	index = edi;
	device = eax;
	StorageDeviceDeleteSaveGame(device, index);
	x86_rep_stos32(edi * 0x370u + esi + StorageDeviceSavedGames, 0u, 0xDCu);
	g_esp = g_esp + 0x104u;
	return ebx;
}

/* Computes the number of 16 KB blocks needed for a storage device's read buffer by calling
   StorageDeviceGetReadBufferSize, adding 0x370, rounding up to 0x4000, and storing the count at
   0x21C5C4. */
void StorageDeviceComputeReadBufferBlocks(uint32_t device)
{
	uint32_t carry = 0;
	uint32_t device_2 = 0, eax = 0, edi = 0;

	device_2 = device;
	eax = StorageDeviceGetReadBufferSize(device_2);
	if (eax + 0x370u < 0x4000u)
	{
		SavedGameBlockCount = 1u;
		return;
	}
	device_2 = device;
	eax = StorageDeviceGetReadBufferSize(device_2);
	edi = (eax + 0x370u) & 0x3FFFu;
	carry = edi != 0u;
	edi = 0u - edi;
	device_2 = device;
	edi = 0u - (edi - edi - carry);
	eax = StorageDeviceGetReadBufferSize(device_2);
	SavedGameBlockCount = edi + ((eax + 0x370u) >> 14);
}

/* Queries the storage device at esi with xapi_GetDiskFreeSpaceExA and xapi_XGetDiskClusterSizeA, storing
   free-space fields at +0x28..+0x34 and the cluster size at +0x20, returning 1 on success and 0 when the
   device fields at +0xC/+0x10 are unset or the calls fail. */
uint32_t StorageDeviceQueryFreeSpace(uint32_t esi)
{
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, arg3 = 0, eax = 0, ecx = 0, edi = 0, edx = 0;

	g_esp = g_esp - 0x18u;
	if (MEM32(esi + 0xCu) == 0u || MEM32(esi + 0x10u) == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 0x18u;
		return eax;
	}
	arg3 = g_esp + 0x10u;
	arg2 = g_esp;
	arg1 = g_esp + 8u;
	edi = esi + 1u;
	arg0 = edi;
	eax = x86_call(xapi_GetDiskFreeSpaceExA, 0x0012DA6Au, 4, arg0, arg1, arg2, arg3);
	if (eax == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 0x18u;
		return eax;
	}
	ecx = MEM32(g_esp + 4u);
	edx = MEM32(g_esp + 8u);
	MEM32(esi + 0x28u) = MEM32(g_esp);
	eax = MEM32(g_esp + 0xCu);
	arg0 = edi;
	MEM32(esi + 0x2Cu) = ecx;
	MEM32(esi + 0x30u) = edx;
	MEM32(esi + 0x34u) = eax;
	eax = x86_call(xapi_XGetDiskClusterSizeA, 0x0012DA90u, 1, arg0);
	MEM32(esi + 0x20u) = eax;
	eax = 1u;
	g_esp = g_esp + 0x18u;
	return eax;
}

/* Begins a save-game signature with XCalculateSignatureBegin, feeds it the arguments through
   xapi_XCalculateSignatureUpdate and closes it with xapi_XapipCalculateSaveGameSignatureEnd, returning 0
   if the signature could not be started. */
uint32_t SaveGameCalculateSignature(uint32_t edx, uint32_t data, uint32_t size, uint32_t signature)
{
	uint32_t calc = 0, data_2 = 0, eax = 0, esi = 0, flags = 0, signature_2 = 0, signature_handle = 0, size_2 = 0;
	uint32_t saved_signature = 0, saved_size = 0, saved_data = 0;

	saved_data = data;
	saved_size = size;
	saved_signature = signature;
	flags = 0u;
	g_edx = edx;
	eax = x86_call(XCalculateSignatureBegin, 0x0012DB28u, 1, flags);
	esi = eax;
	if (esi == 0xFFFFFFFFu)
	{
		eax = 0u;
		return eax;
	}
	size_2 = saved_size;
	data_2 = saved_data;
	calc = esi;
	x86_call(xapi_XCalculateSignatureUpdate, 0x0012DB43u, 3, calc, data_2, size_2);
	signature_2 = saved_signature;
	signature_handle = esi;
	x86_call(xapi_XapipCalculateSaveGameSignatureEnd, 0x0012DB4Eu, 2, signature_handle, signature_2);
	eax = 1u;
	return eax;
}

/* Frees the vcStorageDevices array with crt_free. */
uint32_t StorageDevicesFree(uint32_t edx)
{
	uint32_t ignored = 0, ignored_2 = 0, ptr = 0;
	uint32_t stack = 0;

	stack = vcStorageDevices;
	ptr = stack;
	g_edx = edx;
	x86_call(crt_free, 0x0012DCEBu, 1, ptr);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	return edx;
}

/* Gets the device list with XGetDevices into vcStorageDevices, sets
   vcMemoryUnitsInserted/vcMemoryUnitsRemoved, and for each present memory unit fills its slot fields and
   calls StorageDeviceMount. */
void StorageDevicesEnumerate(void)
{
	uint32_t device_type = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0;
	uint32_t t1 = 0;

	device_type = 0x1871E8u;
	eax = x86_call(XGetDevices, 0x0012DCFCu, 1, device_type);
	esi = vcStorageDevices;
	ebx = 0u;
	vcMemoryUnitsInserted = eax | 0x80000000u;
	vcMemoryUnitsRemoved = 0u;
	StorageDeviceQueryFreeSpace(esi);
	if (vcMemoryUnitCount <= 0u)
		return;
	edi = 0u;
	do
	{
		ecx = ebx >> 1;
		eax = shl32(1u, (int)(ecx & 0x1Fu));
		t1 = ebx & 1u;
		edx = t1;
		if (t1 != 0u)
			eax = eax << 16;
		if ((vcMemoryUnitsInserted & eax) != 0u)
		{
			eax = vcStorageDevices;
			MEM32(edi + eax + 0x3DC58u) = edx;
			MEM32(edi + eax + 0x3DC54u) = ecx;
			esi = edi + eax + 0x3DC40u;
			MEM32(edi + eax + 0x3DC4Cu) = 1u;
			g_esi = esi;
			eax = x86_call(StorageDeviceMount, 0x0012DD6Bu, 0);
			if (eax == 0u)
			{
				esi = edi + vcStorageDevices + 0x3DC40u;
				StorageDeviceQueryFreeSpace(esi);
			}
		}
		edi += 0x3DC40u;
		ebx++;
	} while (ebx < vcMemoryUnitCount);
}

/* Returns the number of storage devices held in the global vcStorageDeviceCount. */
uint32_t StorageDeviceGetCount(void)
{
	uint32_t eax = 0;

	eax = vcStorageDeviceCount;
	return eax;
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
	uint32_t eax = 0;

	eax = MEM32(device * 0x3DC40u + vcStorageDevices + 0xCu);
	return eax;
}

/* Returns 1 when the storage device at arg0 has both its +0xC and +0x10 fields set, otherwise 0. */
uint32_t StorageDeviceIsReady(uint32_t device)
{
	uint32_t eax = 0;

	eax = device * 0x3DC40u + vcStorageDevices;
	if (MEM32(eax + 0xCu) == 0u || MEM32(eax + 0x10u) == 0u)
	{
		eax = 0u;
		return eax;
	}
	eax = 1u;
	return eax;
}

/* Returns the device's free space at +0x30 (0xFFFFFFFF when +0x34 is set), or 0 when the device is not
   present. */
uint32_t StorageDeviceGetFreeSpace(uint32_t device)
{
	uint32_t eax = 0;

	eax = device * 0x3DC40u + vcStorageDevices;
	if (MEM32(eax + 0xCu) == 0u)
	{
		eax = 0u;
		return eax;
	}
	if (MEM32(eax + 0x34u) == 0u)
	{
		eax = MEM32(eax + 0x30u);
		return eax;
	}
	eax = 0xFFFFFFFFu;
	return eax;
}

/* Returns the file/entry count at +0x38 of the storage device at arg0, or 0 when the device is not
   present. */
uint32_t StorageDeviceGetFileCount(uint32_t device)
{
	uint32_t eax = 0;

	eax = device * 0x3DC40u + vcStorageDevices;
	if (MEM32(eax + 0xCu) != 0u)
	{
		eax = MEM32(eax + 0x38u);
		return eax;
	}
	eax = 0u;
	return eax;
}

/* When the device's entry count is positive, copies the 0x26-dword entry at arg1 (stride 0x98) into
   arg2. */
void StorageDeviceCopyFileEntry(uint32_t device, uint32_t index, uint32_t destination)
{
	uint32_t eax = 0, ecx = 0, esi = 0;

	eax = device * 0x3DC40u;
	esi = vcStorageDevices;
	ecx = MEM32(eax + esi + 0x38u);
	eax += esi;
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
	{
		eax = 0u;
		return eax;
	}
	eax = MEM32(eax + 0x20u) * 2u + 0x1018u;
	return eax;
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
uint32_t StorageDeviceGetDriveLetterName(uint32_t device, uint32_t name)
{
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, destination = 0, eax = 0, source = 0;
	uint32_t saved_name = 0;

	g_esp = g_esp - 0x40u;
	saved_name = name;
	eax = device;
	if (eax != 0u)
	{
		eax = eax * 0x3DC40u + vcStorageDevices;
		if (MEM32(eax + 0x10u) == 0u)
		{
			eax = 0u;
			g_esp = g_esp + 0x40u;
			return eax;
		}
		arg2 = 0x20u;
		arg1 = g_esp;
		arg0 = (int8_t)MEM8(eax);
		x86_call(XMUNameFromDriveLetter, 0x0012E040u, 3, arg0, arg1, arg2);
		destination = saved_name;
		source = g_esp;
		StringUtf16ToAnsi(source, destination);
		eax = 1u;
		g_esp = g_esp + 0x40u;
		return eax;
	}
	eax = 0u;
	g_esp = g_esp + 0x40u;
	return eax;
}

/* Calls XLaunchNewImageA with no image (NULL: the dashboard) and a launch record whose words are 2, 0,
   0x55 and the number it is given: the 16 KB blocks the storage device is short of for the saved games
   (MainMenuScreenUpdate passes the blocks they need minus what the device's game takes). */
uint32_t SystemLaunchDashboardForBlocks(uint32_t blocks_needed)
{
	uint32_t arg0 = 0, arg1 = 0, eax = 0;

	eax = blocks_needed;
	g_esp = g_esp - 0xC00u;
	arg1 = g_esp;
	arg0 = 0u;
	MEM32(g_esp) = 2u;
	MEM32(g_esp + 4u) = 0u;
	MEM32(g_esp + 8u) = 0x55u;
	MEM32(g_esp + 0xCu) = eax;
	eax = x86_call(XLaunchNewImageA, 0x0012E0A5u, 2, arg0, arg1);
	g_esp = g_esp + 0xC00u;
	return eax;
}

/* Polls XGetDeviceChanges for the memory-unit device and folds the results into vcMemoryUnitsInserted
   and vcMemoryUnitsRemoved, scanning vcMemoryUnitCount to set vcStorageEvent to 0xC on removal or 0xB on
   insertion. */
void MemoryUnitUpdateDeviceChanges(void)
{
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, eax = 0, ecx = 0, edi = 0, edx = 0, esi = 0, inserted = 0, removed = 0;

	g_esp = g_esp - 8u;
	arg2 = g_esp;
	arg1 = g_esp + 4u;
	arg0 = 0x1871E8u;
	x86_call(XGetDeviceChanges, 0x0012E0C7u, 3, arg0, arg1, arg2);
	eax = MEM32(g_esp + 4u);
	ecx = MEM32(g_esp);
	if (eax != 0u || ecx != 0u)
	{
		removed = ecx;
		inserted = eax;
		x86_call(StorageDevicesApplyChanges, 0x0012E0DEu, 2, inserted, removed);
		ecx = MEM32(g_esp);
		eax = MEM32(g_esp + 4u);
	}
	edx = (~ecx & vcMemoryUnitsInserted) | eax;
	eax = (~eax & vcMemoryUnitsRemoved) | ecx;
	ecx = vcStorageEvent;
	vcStorageEventResult = 1u;
	vcMemoryUnitsInserted = edx;
	vcMemoryUnitsRemoved = eax;
	if (ecx != 0u)
	{
		g_esp = g_esp + 8u;
		return;
	}
	if (edx == 0u)
	{
		if (eax == 0u)
		{
			g_esp = g_esp + 8u;
			return;
		}
		edi = vcMemoryUnitCount;
		edx = 0u;
		if (edi == 0u)
		{
			g_esp = g_esp + 8u;
			return;
		}
		for (;;)
		{
			esi = shl32(1u, (int)((edx >> 1) & 0x1Fu));
			if ((edx & 1u) != 0u)
				esi = esi << 16;
			if ((esi & eax) != 0u)
				break;
			edx++;
			if (edi <= edx)
			{
				g_esp = g_esp + 8u;
				return;
			}
		}
		esi = shl32(1u, (int)((edx >> 1) & 0x1Fu));
		if ((edx & 1u) != 0u)
			esi = esi << 16;
		vcMemoryUnitsRemoved = eax & ~esi;
		vcStorageEvent = 0xCu;
		vcStorageEventDevice = edx + 1u;
		g_esp = g_esp + 8u;
		return;
	}
	if ((int32_t)edx < 0)
	{
		vcMemoryUnitsInserted = edx & 0x7FFFFFFFu;
		vcStorageEvent = 0xBu;
		vcStorageEventDevice = 0u;
		g_esp = g_esp + 8u;
		return;
	}
	edi = vcMemoryUnitCount;
	eax = 0u;
	if (edi == 0u)
	{
		g_esp = g_esp + 8u;
		return;
	}
	for (;;)
	{
		esi = shl32(1u, (int)((eax >> 1) & 0x1Fu));
		if ((eax & 1u) != 0u)
			esi = esi << 16;
		if ((esi & edx) != 0u)
			break;
		eax++;
		if (edi <= eax)
		{
			g_esp = g_esp + 8u;
			return;
		}
	}
	esi = shl32(1u, (int)((eax >> 1) & 0x1Fu));
	if ((eax & 1u) != 0u)
		esi = esi << 16;
	vcStorageEventDevice = eax + 1u;
	vcMemoryUnitsInserted = edx & ~esi;
	vcStorageEvent = 0xBu;
	g_esp = g_esp + 8u;
}

/* Polls XGetDeviceChanges for the memory-unit device and returns whether any change was reported. */
uint32_t MemoryUnitAnyDeviceChanged(void)
{
	uint32_t zero = 0;
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, eax = 0;

	g_esp = g_esp - 8u;
	arg2 = g_esp + 4u;
	arg1 = g_esp;
	arg0 = 0x1871E8u;
	x86_call(XGetDeviceChanges, 0x0012E257u, 3, arg0, arg1, arg2);
	zero = MEM32(g_esp) == 0u;
	eax = zero == 0u;
	g_esp = g_esp + 8u;
	return eax;
}

/* Enumerates the save games of storage device arg0 with XFindFirstSaveGame and XFindNextSaveGame up to
   0x20 entries, fills each entry using StringUtf16ToAnsi and StorageSaveGameReadFileInfo, closes the
   search with XFindClose, and sets vcStorageEvent to 5. */
void StorageDeviceScanSaveGames(uint32_t device)
{
	uint32_t destination = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, find_data = 0, find_handle = 0, root_path = 0, source = 0;
	uint32_t saved_device = 0;

	saved_device = device;
	eax = device;
	esi = eax * 0x3DC40u + vcStorageDevices;
	vcStorageEventDevice = eax;
	ebx = 0u;
	if (MEM32(esi + 0xCu) == 0u || MEM32(esi + 0x10u) == ebx)
	{
		vcStorageEventResult = ebx;
		vcStorageEvent = 5u;
		return;
	}
	StorageDeviceQueryFreeSpace(esi);
	find_data = esi + 0x983Cu;
	root_path = esi + 1u;
	MEM32(esi + 0x38u) = ebx;
	eax = x86_call(xapi_XFindFirstSaveGame, 0x0012E3E8u, 2, root_path, find_data);
	edi = eax;
	if (edi == 0xFFFFFFFFu)
	{
		vcStorageEventResult = ebx;
		vcStorageEvent = 5u;
		return;
	}
	find_data = esi + 0x9B80u;
	find_handle = edi;
	MEM32(esi + 0x38u) = 1u;
	eax = x86_call(xapi_XFindNextSaveGame, 0x0012E419u, 2, find_handle, find_data);
	if (eax != 0u)
	{
		do
		{
			ecx = MEM32(esi + 0x38u) + 1u;
			eax = ecx;
			MEM32(esi + 0x38u) = ecx;
			if ((int32_t)eax > 0x20)
				break;
			find_data = eax * 0x344u + esi + 0x983Cu;
			find_handle = edi;
			eax = x86_call(xapi_XFindNextSaveGame, 0x0012E442u, 2, find_handle, find_data);
		} while (eax != 0u);
	}
	find_handle = edi;
	x86_call(xapi_XFindClose, 0x0012E44Cu, 1, find_handle);
	if ((int32_t)MEM32(esi + 0x38u) <= (int32_t)ebx)
	{
		vcStorageEventResult = 1u;
		vcStorageEvent = 5u;
		return;
	}
	ebp = esi + 0x9A80u;
	edi = esi + 0xBCu;
	do
	{
		destination = edi - 0x80u;
		source = ebp;
		StringUtf16ToAnsi(source, destination);
		eax = saved_device;
		ecx = ebx;
		g_eax = eax;
		g_ecx = ecx;
		eax = x86_call(StorageSaveGameReadFileInfo, 0x0012E478u, 0);
		MEM32(edi) = eax - 0x18u;
		ebp += 0x344u;
		edi += 0x98u;
		ebx++;
	} while ((int32_t)ebx < (int32_t)MEM32(esi + 0x38u));
	vcStorageEventResult = 1u;
	vcStorageEvent = 5u;
}

/* Deletes the save game at index arg1 on storage device arg0 with XDeleteSaveGame and sets
   vcStorageEvent to 8. */
void StorageDeviceDeleteSaveGame(uint32_t device, uint32_t index)
{
	uint32_t eax = 0, esi = 0, root_path = 0;

	eax = device;
	esi = eax * 0x3DC40u + vcStorageDevices;
	vcStorageEventDevice = eax;
	if (MEM32(esi + 0xCu) != 0u && MEM32(esi + 0x10u) != 0u)
	{
		index = index * 0x344u + esi + 0x9A80u;
		root_path = esi + 1u;
		x86_call(xapi_XDeleteSaveGame, 0x0012E923u, 2, root_path, index);
		MEM32(esi + 0x38u) = 0u;
		vcStorageEventResult = 0u;
		vcStorageEvent = 8u;
	}
}

void StorageDeviceCreateSaveGame_entry(void)
{
	uint32_t ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_ebx = StorageDeviceCreateSaveGame(g_ebx, ARG32(0), ARG32(1));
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
	g_eax = StorageDeviceQueryFreeSpace(g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SaveGameCalculateSignature_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SaveGameCalculateSignature(g_edx, ARG32(0), ARG32(1), ARG32(2));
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
	g_eax = StorageDeviceGetDriveLetterName(ARG32(0), ARG32(1));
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
