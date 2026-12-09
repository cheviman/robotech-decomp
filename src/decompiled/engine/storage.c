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
	uint32_t arg2 = 0, buffer = 0, count = 0, data = 0, destination = 0, device_2 = 0, eax = 0, ebp = 0, ecx_2 = 0, edi = 0, edx = 0, esi = 0, format = 0, ignored = 0, index = 0, name = 0, name_2 = 0, size = 0, slot_2 = 0, slot_3 = 0, source = 0;
	uint32_t saved_device = 0;

	g_esp = g_esp - 0x104u;
	saved_device = device;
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
			slot_3 = edi;
			eax = SavedGamesContainsName(slot_3, name_2);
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
		StorageDeviceWriteSaveGame(ebp, esi, device, name, arg2, data, size, &ebx, &edi);
		SavedGameDevice = edi;
		g_esp = g_esp + 0x104u;
		return ebx;
	}
	index = slot_2;
	device = device_2;
	StorageDeviceDeleteSaveGame(device, index);
	x86_rep_stos32(slot_2 * 0x370u + esi + StorageDeviceSavedGames, 0u, 0xDCu);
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
void StorageDeviceQueryFreeSpace(uint32_t esi)
{
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, arg3 = 0, eax = 0, ecx = 0, edi = 0, edx = 0;

	g_esp = g_esp - 0x18u;
	if (MEM32(esi + 0xCu) == 0u || MEM32(esi + 0x10u) == 0u)
	{
		g_esp = g_esp + 0x18u;
		return;
	}
	arg3 = g_esp + 0x10u;
	arg2 = g_esp;
	arg1 = g_esp + 8u;
	edi = esi + 1u;
	arg0 = edi;
	eax = x86_call(xapi_GetDiskFreeSpaceExA, 0x0012DA6Au, 4, arg0, arg1, arg2, arg3);
	if (eax == 0u)
	{
		g_esp = g_esp + 0x18u;
		return;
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
	g_esp = g_esp + 0x18u;
}

/* Mounts the memory unit of the device record in esi (XMountMUA for its port and slot) unless it is the
   hard disk, already mounted or not present (answers 0): on success stores its drive letter and marks it
   mounted, else stores the error at +0x1C and answers it. */
uint32_t StorageDeviceMount(uint32_t ecx, uint32_t esi)
{
	uint8_t eax_2 = 0, ebx = 0;
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, eax = 0, ebp = 0, edi = 0, ignored = 0;

	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	if (MEM32(esi + 8u) != 0u || MEM32(esi + 0x10u) != 0u || MEM32(esi + 0xCu) == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 4u;
		return eax;
	}
	arg2 = g_esp + 3u;
	arg1 = MEM32(esi + 0x18u);
	arg0 = MEM32(esi + 0x14u);
	eax = x86_call(XMountMUA, 0x0012DADDu, 3, arg0, arg1, arg2);
	ebp = eax;
	if (ebp != 0u)
	{
		MEM32(esi + 0x1Cu) = ebp;
		eax = ebp;
		MEM32(esi + 0x10u) = 0u;
		g_esp = g_esp + 4u;
		return eax;
	}
	eax_2 = MEM8(g_esp + 3u);
	ebx = (uint8_t)eax_2;
	MEM8(esi) = eax_2;
	arg1 = StorageDriveRootTemplate;
	edi = esi + 1u;
	arg0 = edi;
	x86_call(xapi_lstrcpyA, 0x0012DAFCu, 2, arg0, arg1);
	ignored = g_edx;
	MEM8(edi) = ebx;
	MEM32(esi + 0x1Cu) = ebp;
	eax = ebp;
	MEM32(esi + 0x10u) = 1u;
	g_esp = g_esp + 4u;
	return eax;
}

/* Begins a save-game signature with XCalculateSignatureBegin, feeds it the arguments through
   xapi_XCalculateSignatureUpdate and closes it with xapi_XapipCalculateSaveGameSignatureEnd, returning 0
   if the signature could not be started. */
void SaveGameCalculateSignature(uint32_t edx, uint32_t data, uint32_t size, uint32_t signature)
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
		return;
	size_2 = saved_size;
	data_2 = saved_data;
	calc = esi;
	x86_call(xapi_XCalculateSignatureUpdate, 0x0012DB43u, 3, calc, data_2, size_2);
	signature_2 = saved_signature;
	signature_handle = esi;
	x86_call(xapi_XapipCalculateSaveGameSignatureEnd, 0x0012DB4Eu, 2, signature_handle, signature_2);
}

/* Applies the memory units that were inserted (bits of arg0) or removed (bits of arg1) to
   vcStorageDevices: an inserted unit gets its port and slot and is mounted with StorageDeviceMount and
   its free space read (StorageDeviceQueryFreeSpace); a removed unit is unmounted (XUnmountMU) and its
   record cleared. */
void StorageDevicesApplyChanges(uint32_t inserted, uint32_t removed)
{
	uint32_t arg0 = 0, arg1 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0;
	uint32_t stack = 0, stack_8 = 0, saved_removed = 0, saved_inserted = 0;
	uint32_t t1 = 0;

	saved_inserted = inserted;
	saved_removed = removed;
	esi = vcStorageDevices;
	StorageDeviceQueryFreeSpace(esi);
	edi = 0u;
	stack = 0u;
	if (vcMemoryUnitCount == 0u)
		return;
	edx = vcStorageDevices;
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
		if ((stack_8 & saved_inserted) != 0u)
		{
			MEM32(edx + ebp + 0x3DC58u) = edi;
			MEM32(edx + ebp + 0x3DC54u) = ecx;
			esi = edx + ebp + 0x3DC40u;
			MEM32(edx + ebp + 0x3DC4Cu) = 1u;
			eax = StorageDeviceMount(ecx, esi);
			if (eax == 0u)
			{
				esi = vcStorageDevices + ebp + 0x3DC40u;
				StorageDeviceQueryFreeSpace(esi);
			}
			edx = vcStorageDevices;
		}
		if (edi == 1u)
			ebx = ebx << 16;
		if ((saved_removed & ebx) != 0u)
		{
			esi = edx + ebp + 0x3DC40u;
			ebx = 0u;
			if (MEM32(edx + ebp + 0x3DC48u) == 0u && MEM32(esi + 0xCu) != ebx && MEM32(esi + 0x10u) != ebx)
			{
				arg1 = MEM32(esi + 0x18u);
				arg0 = MEM32(esi + 0x14u);
				x86_call(XUnmountMU, 0x0012DC33u, 2, arg0, arg1);
				MEM8(esi) = ebx;
				arg1 = StorageDriveRootTemplate;
				edi = esi + 1u;
				arg0 = edi;
				x86_call(xapi_lstrcpyA, 0x0012DC44u, 2, arg0, arg1);
				ignored = g_edx;
				edx = vcStorageDevices;
				MEM8(edi) = ebx;
				MEM32(esi + 0x10u) = ebx;
			}
			MEM32(edx + ebp + 0x3DC4Cu) = ebx;
			x86_rep_stos32(edx + ebp + 0x3DC40u, 0u, 0xF710u);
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
	uint32_t arg0 = 0, arg1 = 0, count = 0, eax = 0, edx_2 = 0, esi = 0, ignored = 0, size = 0;

	size = 0x3DC40u;
	eax = vcMemoryUnitCount + 1u;
	count = eax;
	vcStorageDeviceCount = eax;
	g_edx = edx;
	x86_call(crt_calloc, 0x0012DCA7u, 2, count, size);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	esi = eax + 1u;
	vcStorageDevices = eax;
	MEM8(eax) = 0x55u;
	arg1 = StorageDriveRootTemplate;
	arg0 = esi;
	x86_call(xapi_lstrcpyA, 0x0012DCC1u, 2, arg0, arg1);
	edx_2 = g_edx;
	eax = vcStorageDevices;
	MEM8(esi) = 0x55u;
	MEM32(eax + 8u) = 1u;
	MEM32(eax + 0xCu) = 1u;
	MEM32(eax + 0x10u) = 1u;
	return edx_2;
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
			eax = StorageDeviceMount(ecx, esi);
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

/* Unmounts every memory unit of vcStorageDevices that is present (XUnmountMU), clears its record and
   zeroes vcMemoryUnitsInserted and vcMemoryUnitsRemoved. */
uint32_t StorageDevicesUnmountAll(void)
{
	uint32_t arg0 = 0, arg1 = 0, eax = 0, ebp = 0, ebx = 0, edi = 0, edx = 0, esi = 0, ignored = 0;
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
	edx = vcStorageDevices;
	ebp = 0u;
	do
	{
		esi = edx + ebp;
		if (MEM32(edx + ebp + 0x3DC4Cu) != ebx)
		{
			if (MEM32(esi + 0x3DC48u) == ebx && MEM32(esi + 0x3DC4Cu) != ebx && MEM32(esi + 0x3DC50u) != ebx)
			{
				arg1 = MEM32(esi + 0x3DC58u);
				arg0 = MEM32(esi + 0x3DC54u);
				x86_call(XUnmountMU, 0x0012DDF9u, 2, arg0, arg1);
				MEM8(esi + 0x3DC40u) = ebx;
				arg1 = StorageDriveRootTemplate;
				edi = esi + 0x3DC41u;
				arg0 = edi;
				x86_call(xapi_lstrcpyA, 0x0012DE12u, 2, arg0, arg1);
				ignored = g_edx;
				edx = vcStorageDevices;
				MEM8(edi) = ebx;
				MEM32(esi + 0x3DC50u) = ebx;
			}
			MEM32(edx + ebp + 0x3DC4Cu) = ebx;
			x86_rep_stos32(edx + ebp + 0x3DC40u, 0u, 0xF710u);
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
void StorageDeviceGetDriveLetterName(uint32_t device, uint32_t name)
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
			g_esp = g_esp + 0x40u;
			return;
		}
		arg2 = 0x20u;
		arg1 = g_esp;
		arg0 = (int8_t)MEM8(eax);
		x86_call(XMUNameFromDriveLetter, 0x0012E040u, 3, arg0, arg1, arg2);
		destination = saved_name;
		source = g_esp;
		StringUtf16ToAnsi(source, destination);
		g_esp = g_esp + 0x40u;
		return;
	}
	g_esp = g_esp + 0x40u;
}

/* Calls XLaunchNewImageA with no image (NULL: the dashboard) and a launch record whose words are 2, 0,
   0x55 and the number it is given: the 16 KB blocks the storage device is short of for the saved games
   (MainMenuScreenUpdate passes the blocks they need minus what the device's game takes). */
uint32_t SystemLaunchDashboardForBlocks(uint32_t blocks_needed)
{
	uint32_t arg0 = 0, arg1 = 0, blocks_needed_2 = 0, eax = 0;

	blocks_needed_2 = blocks_needed;
	g_esp = g_esp - 0xC00u;
	arg1 = g_esp;
	arg0 = 0u;
	MEM32(g_esp) = 2u;
	MEM32(g_esp + 4u) = 0u;
	MEM32(g_esp + 8u) = 0x55u;
	MEM32(g_esp + 0xCu) = blocks_needed_2;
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
		StorageDevicesApplyChanges(inserted, removed);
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

/* Opens the data file of a save game of the device (its folder with GameXsvText), reads its time
   (xapi_GetFileTime, turned to local time and a system time) into the save's entry and answers its size,
   0 when it cannot be opened. StorageDeviceScanSaveGames calls it for each save. */
uint32_t StorageSaveGameReadFileInfo(uint32_t eax, uint32_t ecx)
{
	uint8_t ecx_2 = 0, edx = 0;
	uint16_t edx_2 = 0;
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, arg3 = 0, arg4 = 0, arg5 = 0, eax_2 = 0, ebx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;

	esi = ecx;
	edi = eax * 0x3DC40u + vcStorageDevices;
	arg2 = 0x104u;
	arg1 = (esi + 0x2Fu) * 0x344u + edi;
	g_esp = g_esp - 0x13Cu;
	arg0 = g_esp + 0x38u;
	x86_call(xapi_lstrcpynA, 0x0012E2A4u, 3, arg0, arg1, arg2);
	arg1 = GameXsvText_VA;
	arg0 = g_esp + 0x38u;
	x86_call(xapi_lstrcatA, 0x0012E2B3u, 2, arg0, arg1);
	arg5 = 0u;
	arg4 = 3u;
	arg3 = 0u;
	arg2 = 0u;
	arg1 = 0x80000000u;
	arg0 = g_esp + 0x38u;
	x86_call(xapi_CreateFileA, 0x0012E2CCu, 6, arg0, arg1, arg2, arg3, arg4, arg5);
	eax_2 = g_eax;
	ignored = g_edx;
	ebx = eax_2;
	if (ebx == 0xFFFFFFFFu)
	{
		eax_2 = 0u;
		g_esp = g_esp + 0x13Cu;
		return eax_2;
	}
	arg1 = g_esp + 0x18u;
	arg0 = ebx;
	x86_call(xapi_GetFileSizeEx, 0x0012E2EAu, 2, arg0, arg1);
	arg3 = g_esp + 0x20u;
	arg2 = g_esp + 0x28u;
	arg1 = g_esp + 0x30u;
	arg0 = ebx;
	eax_2 = x86_call(xapi_GetFileTime, 0x0012E2FFu, 4, arg0, arg1, arg2, arg3);
	if (eax_2 != 0u)
	{
		arg1 = g_esp + 0x10u;
		arg0 = g_esp + 0x20u;
		x86_call(xapi_FileTimeToLocalFileTime, 0x0012E312u, 2, arg0, arg1);
		arg1 = g_esp;
		arg0 = g_esp + 0x10u;
		x86_call(xapi_FileTimeToSystemTime, 0x0012E321u, 2, arg0, arg1);
		edx = MEM8(g_esp + 0xAu);
		eax_2 = esi * 0x98u + edi;
		MEM8(eax_2 + 0xCBu) = MEM8(g_esp + 8u);
		ecx_2 = MEM8(g_esp + 0xCu);
		MEM8(eax_2 + 0xCAu) = edx;
		edx = MEM8(g_esp + 6u);
		MEM8(eax_2 + 0xC9u) = ecx_2;
		ecx_2 = MEM8(g_esp + 2u);
		MEM8(eax_2 + 0xCCu) = edx;
		edx_2 = MEM16(g_esp);
		MEM8(eax_2 + 0xC8u) = 0u;
		MEM8(eax_2 + 0xCDu) = ecx_2;
		MEM16(eax_2 + 0xCEu) = edx_2;
	}
	handle = ebx;
	x86_call(xapi_CloseHandle, 0x0012E375u, 1, handle);
	ignored_2 = g_eax;
	ignored = g_edx;
	eax_2 = MEM32(g_esp + 0x18u);
	g_esp = g_esp + 0x13Cu;
	return eax_2;
}

/* Enumerates the save games of storage device arg0 with XFindFirstSaveGame and XFindNextSaveGame up to
   0x20 entries, fills each entry using StringUtf16ToAnsi and StorageSaveGameReadFileInfo, closes the
   search with XFindClose, and sets vcStorageEvent to 5. */
void StorageDeviceScanSaveGames(uint32_t device)
{
	uint32_t destination = 0, device_2 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, find_data = 0, find_handle = 0, root_path = 0, source = 0;
	uint32_t saved_device = 0;

	saved_device = device;
	device_2 = device;
	esi = device_2 * 0x3DC40u + vcStorageDevices;
	vcStorageEventDevice = device_2;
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
		eax = StorageSaveGameReadFileInfo(eax, ecx);
		MEM32(edi) = eax - 0x18u;
		ebp += 0x344u;
		edi += 0x98u;
		ebx++;
	} while ((int32_t)ebx < (int32_t)MEM32(esi + 0x38u));
	vcStorageEventResult = 1u;
	vcStorageEvent = 5u;
}

/* Reads save game arg1 of device arg0 into the buffer at arg2: opens its data file, checks the 0x18-byte
   header holds the size arg3, reads the data and checks its signature (SaveGameCalculateSignature)
   against the header's; sets vcStorageEvent to 6 and answers 1 when it matches, else sets it to 0xE and
   answers 0. */
uint32_t StorageDeviceReadSaveGame(uint32_t device, uint32_t save_index, uint32_t buffer, uint32_t size)
{
	uint32_t zero = 0;
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, arg3 = 0, arg4 = 0, arg5 = 0, data = 0, device_2 = 0, eax = 0, ebx = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, signature = 0, size_2 = 0;
	uint32_t saved_size = 0, saved_buffer = 0, saved_save_index = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 0x134u;
	saved_save_index = save_index;
	saved_buffer = buffer;
	saved_size = size;
	device_2 = device;
	edx = device_2 * 0x3DC40u + vcStorageDevices;
	vcStorageEventDevice = device_2;
	if (MEM32(edx + 0xCu) == 0u || MEM32(edx + 0x10u) == 0u)
	{
		x86_call(xapi_GetLastError, 0x0012E59Bu, 0);
		vcStorageEventResult = 0u;
		vcStorageEvent = 0xEu;
		eax = 0u;
		g_esp = g_esp + 0x134u;
		return eax;
	}
	x86_rep_stos32(g_esp + 4u, 0u, 6u);
	arg2 = 0x104u;
	arg1 = (saved_save_index + 0x2Fu) * 0x344u + edx;
	arg0 = g_esp + 0x30u;
	x86_call(xapi_lstrcpynA, 0x0012E517u, 3, arg0, arg1, arg2);
	arg1 = GameXsvText_VA;
	arg0 = g_esp + 0x30u;
	x86_call(xapi_lstrcatA, 0x0012E526u, 2, arg0, arg1);
	arg5 = 0u;
	arg4 = 3u;
	arg3 = 0u;
	arg2 = 0u;
	arg1 = 0x80000000u;
	arg0 = g_esp + 0x30u;
	x86_call(xapi_CreateFileA, 0x0012E53Fu, 6, arg0, arg1, arg2, arg3, arg4, arg5);
	eax = g_eax;
	ignored = g_edx;
	esi = eax;
	if (esi == 0xFFFFFFFFu)
	{
		x86_call(xapi_GetLastError, 0x0012E59Bu, 0);
		vcStorageEventResult = 0u;
		vcStorageEvent = 0xEu;
		eax = 0u;
		g_esp = g_esp + 0x134u;
		return eax;
	}
	arg4 = 0u;
	arg3 = g_esp;
	arg2 = 0x18u;
	arg1 = g_esp + 4u;
	arg0 = esi;
	x86_call(xapi_ReadFile, 0x0012E55Au, 5, arg0, arg1, arg2, arg3, arg4);
	eax = g_eax;
	ignored = g_edx;
	if (eax == 0u || MEM32(g_esp) < 0x18u)
	{
		x86_call(xapi_GetLastError, 0x0012E59Bu, 0);
		vcStorageEventResult = 0u;
		vcStorageEvent = 0xEu;
		eax = 0u;
		g_esp = g_esp + 0x134u;
		return eax;
	}
	edi = saved_size;
	if (edi != MEM32(g_esp + 4u))
	{
		x86_call(xapi_GetLastError, 0x0012E59Bu, 0);
		vcStorageEventResult = 0u;
		vcStorageEvent = 0xEu;
		eax = 0u;
		g_esp = g_esp + 0x134u;
		return eax;
	}
	ebx = saved_buffer;
	arg4 = 0u;
	arg3 = g_esp;
	arg2 = edi;
	arg1 = ebx;
	arg0 = esi;
	x86_call(xapi_ReadFile, 0x0012E588u, 5, arg0, arg1, arg2, arg3, arg4);
	eax = g_eax;
	ignored = g_edx;
	if (eax == 0u || MEM32(g_esp) != edi || (int32_t)edi <= 0)
	{
		x86_call(xapi_GetLastError, 0x0012E59Bu, 0);
		vcStorageEventResult = 0u;
		vcStorageEvent = 0xEu;
		eax = 0u;
		g_esp = g_esp + 0x134u;
		return eax;
	}
	handle = esi;
	x86_call(xapi_CloseHandle, 0x0012E5C1u, 1, handle);
	ignored_2 = g_eax;
	edx = g_edx;
	signature = g_esp + 0x1Cu;
	size_2 = edi;
	data = ebx;
	SaveGameCalculateSignature(edx, data, size_2, signature);
	edi = g_esp + 8u;
	esi = g_esp + 0x1Cu;
	t1 = x86_repe_cmps32(esi, edi, 5u);
	zero = MEM32(esi + (t1 * 4u - 4u)) == MEM32(edi + (t1 * 4u - 4u));
	if (zero == 0u)
	{
		vcStorageEventResult = 0u;
		vcStorageEvent = 0xEu;
		eax = 0u;
		g_esp = g_esp + 0x134u;
		return eax;
	}
	eax = 1u;
	vcStorageEventResult = 1u;
	vcStorageEvent = 6u;
	g_esp = g_esp + 0x134u;
	return eax;
}

/* Creates a save game on device arg0 named arg1 with the time added (and a mark when the name is already
   taken), with XCreateSaveGame, then writes the 0x18-byte header (its size and signature) and the data
   of arg3 and arg4 bytes into its data file; sets vcStorageEvent to 7 and answers 1, or on an error sets
   it by the error and answers 0. StorageDeviceCreateSaveGame calls it. */
void StorageDeviceWriteSaveGame(uint32_t ebp, uint32_t esi, uint32_t device, uint32_t name, uint32_t arg2, uint32_t data, uint32_t size, uint32_t *p_ebx, uint32_t *p_edi)
{
	uint32_t ebx = *p_ebx;
	uint32_t edi = *p_edi;
	uint32_t zero = 0;
	uint16_t eax_2 = 0;
	uint32_t eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0;

	g_esp = g_esp - 0x18u;
	MEM32(g_esp + 4u) = device;
	MEM32(g_esp + 8u) = name;
	MEM32(g_esp + 0xCu) = arg2;
	MEM32(g_esp + 0x10u) = data;
	MEM32(g_esp + 0x14u) = size;
	eax = MEM32(g_esp + 4u);
	ecx = vcStorageDevices;
	g_esp = g_esp - 0x434u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	esi_2 = eax * 0x3DC40u + ecx;
	vcStorageEventDevice = eax;
	eax = MEM32(esi_2 + 0xCu);
	ebp_2 = 0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	if (eax != 0u && MEM32(esi_2 + 0x10u) != 0u)
	{
		eax = g_esp + 0x14u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		x86_call(xapi_GetLocalTime, 0x0012E655u, 0);
		g_esp = g_esp + 4u;
		ecx = MEM32(g_esp + 0x44Cu);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		edx = g_esp + 0x40u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = SavedGameNameFormat_VA;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		g_ebx = ebx;
		x86_call(xapi_wsprintfW, 0x0012E66Cu, 0);
		eax_2 = MEM16(g_esp + 0x28u);
		g_esp = g_esp + 0xCu;
		if (eax_2 >= 0xAu)
		{
			if (eax_2 <= 0xCu)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax_2 - 0xCu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = SavedGameNameNumberFormat_VA;
				edx = g_esp + 0x144u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edx;
			}
			else
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax_2 - 0xCu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = SavedGameNameNumberFormat_VA;
				eax = g_esp + 0x144u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
			}
		}
		else
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = SavedGameNameSmallNumberFormat_VA;
			ecx = g_esp + 0x144u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
		}
		g_ebx = ebx;
		x86_call(xapi_wsprintfW, 0x0012E6C2u, 0);
		g_esp = g_esp + 0xCu;
		eax = g_esp + 0x13Cu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		ecx = g_esp + 0x40u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		x86_call(crt_wcscat, 0x0012E6D7u, 0);
		eax_2 = MEM16(g_esp + 0x26u);
		g_esp = g_esp + 8u;
		if (eax_2 >= 0xAu)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = SavedGameNameNumberFormat_VA;
			edx = g_esp + 0x144u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
		}
		else
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = SavedGameNameSmallNumberFormat_VA;
			eax = g_esp + 0x144u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
		}
		g_ebx = ebx;
		x86_call(xapi_wsprintfW, 0x0012E70Eu, 0);
		g_esp = g_esp + 0xCu;
		eax = g_esp + 0x13Cu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		ecx = g_esp + 0x40u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		x86_call(crt_wcscat, 0x0012E723u, 0);
		g_esp = g_esp + 8u;
		if (MEM16(g_esp + 0x1Cu) <= 0xCu)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = SavedGameNameAmText_VA;
			eax = g_esp + 0x40u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
		}
		else
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = SavedGameNamePmText_VA;
			edx = g_esp + 0x40u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
		}
		x86_call(crt_wcscat, 0x0012E749u, 0);
		edi_2 = 0u;
		g_esp = g_esp + 8u;
		if ((int32_t)MEM32(esi_2 + 0x38u) > 0)
		{
			do
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edi_2 * 0x344u + esi_2 + 0x9A80u;
				eax = g_esp + 0x40u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				eax = x86_call(crt_wcscmp, 0x0012E77Au, 0);
				g_esp = g_esp + 8u;
				if (eax == 0u)
				{
					ecx = g_esp + 0x3Cu;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = SavedGameNameRepeatSuffix_VA;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = ecx;
					x86_call(crt_wcscat, 0x0012E790u, 0);
					edi_2 = 0u;
					g_esp = g_esp + 8u;
				}
				edi_2++;
			} while ((int32_t)edi_2 < (int32_t)MEM32(esi_2 + 0x38u));
		}
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0x104u;
		edx = g_esp + 0x344u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 1u;
		eax = g_esp + 0x4Cu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2 + 1u;
		eax = x86_call(xapi_XCreateSaveGame, 0x0012E7BAu, 0);
		g_esp = g_esp + 0x18u;
		if (eax == 0u)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0x104u;
			ecx = g_esp + 0x344u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			edx = g_esp + 0x244u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			x86_call(xapi_lstrcpynA, 0x0012E7DCu, 0);
			g_esp = g_esp + 0xCu;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = GameXsvText_VA;
			eax = g_esp + 0x240u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			x86_call(xapi_lstrcatA, 0x0012E7EEu, 0);
			edx = g_edx;
			g_esp = g_esp + 8u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0u;
			g_edx = edx;
			eax = x86_call(XCalculateSignatureBegin, 0x0012E7F5u, 0);
			g_esp = g_esp + 4u;
			edi_2 = MEM32(g_esp + 0x458u);
			ebx_2 = MEM32(g_esp + 0x454u);
			esi_2 = eax;
			if (esi_2 != 0xFFFFFFFFu)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edi_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebx_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = esi_2;
				x86_call(xapi_XCalculateSignatureUpdate, 0x0012E812u, 0);
				g_esp = g_esp + 0xCu;
				ecx = g_esp + 0x28u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ecx;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = esi_2;
				x86_call(xapi_XapipCalculateSaveGameSignatureEnd, 0x0012E81Du, 0);
				g_esp = g_esp + 8u;
			}
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 2u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0x40000000u;
			edx = g_esp + 0x254u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			MEM32(g_esp + 0x40u) = edi_2;
			eax = x86_call(xapi_CreateFileA, 0x0012E83Du, 0);
			ebp_2 = eax;
			g_esp = g_esp + 0x1Cu;
			if (ebp_2 != 0xFFFFFFFFu)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0u;
				eax = g_esp + 0x14u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0x18u;
				ecx = g_esp + 0x30u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ecx;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebp_2;
				eax = x86_call(xapi_WriteFile, 0x0012E858u, 0);
				g_esp = g_esp + 0x14u;
				if (eax != 0u && MEM32(g_esp + 0x10u) == 0x18u)
				{
					g_esp = g_esp - 4u;
					MEM32(g_esp) = 0u;
					edx = g_esp + 0x14u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = edx;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = edi_2;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = ebx_2;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = ebp_2;
					eax = x86_call(xapi_WriteFile, 0x0012E872u, 0);
					g_esp = g_esp + 0x14u;
					if (eax != 0u && edi_2 == MEM32(g_esp + 0x10u))
					{
						g_esp = g_esp - 4u;
						MEM32(g_esp) = ebp_2;
						x86_call(xapi_CloseHandle, 0x0012E882u, 0);
						g_esp = g_esp + 4u;
						edi_2 = MEM32(g_esp);
						g_esp = g_esp + 4u;
						vcStorageEventResult = 1u;
						vcStorageEvent = 7u;
						g_esp = g_esp + 4u;
						g_esp = g_esp + 4u;
						ebx_2 = MEM32(g_esp);
						g_esp = g_esp + 4u;
						g_esp = g_esp + 0x434u;
						g_esp = g_esp + 0x18u;
						*p_ebx = ebx_2;
						*p_edi = edi_2;
						return;
					}
				}
			}
		}
	}
	eax = x86_call(xapi_GetLastError, 0x0012E8A6u, 0);
	vcStorageEventResult = 0u;
	if (eax != 0u)
	{
		zero = eax - 0x48Fu == 0u;
		vcStorageEvent = (((zero == 0u) - 1u) & 0xCu) + 1u;
	}
	if (ebp_2 != 0u)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebp_2;
		x86_call(xapi_CloseHandle, 0x0012E8D3u, 0);
		g_esp = g_esp + 4u;
	}
	edi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	ebx_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x434u;
	g_esp = g_esp + 0x18u;
	*p_ebx = ebx_2;
	*p_edi = edi_2;
}

/* Deletes the save game at index arg1 on storage device arg0 with XDeleteSaveGame and sets
   vcStorageEvent to 8. */
void StorageDeviceDeleteSaveGame(uint32_t device, uint32_t index)
{
	uint32_t device_2 = 0, esi = 0, root_path = 0;

	device_2 = device;
	esi = device_2 * 0x3DC40u + vcStorageDevices;
	vcStorageEventDevice = device_2;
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
	uint32_t ebp_kept = g_ebp, esi_kept = g_esi;
	uint32_t ebx_out = g_ebx;
	uint32_t edi_out = g_edi;
	StorageDeviceWriteSaveGame(g_ebp, g_esi, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), &ebx_out, &edi_out);
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_ebx = ebx_out;
	g_edi = edi_out;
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
