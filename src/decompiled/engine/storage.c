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
	uint8_t character = 0;
	uint32_t device_2 = 0, eax = 0, edx = 0, esi = 0, found = 0, frame = 0, name_end_ptr = 0, name_number = 0, random_number = 0, save_game_signature_index = 0, saved_game_device = 0, slot_2 = 0, suffix_dwords = 0;
	uint32_t device_3 = 0;

	g_esp = g_esp - 0x104u;
	frame = g_esp;
	local = (StorageDeviceCreateSaveGame_Locals *)XBOX_PTR(frame);
	device_3 = device;
	device_2 = device;
	esi = device_2 * 0x370Cu;
	edx = MEM32(esi + StorageDeviceSavedGames + 0x3700u);
	slot_2 = slot;
	name_number = 0u;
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
			if ((int32_t)name_number > 0)
			{
				g_edx = edx;
				x86_call(crt_sprintf, 0x0002E36Au, 3, frame + 0x84u, SavedGameNumberSuffixFormat_VA, name_number);
				eax = frame + 0x84u;
				edx = eax + 1u;
				do
				{
					character = MEM8(eax);
					eax++;
				} while (character != 0u);
				edx = eax - edx;
				eax = frame;
				esi = eax + 1u;
				do
				{
					character = MEM8(eax);
					eax++;
				} while (character != 0u);
				if (eax - esi + edx > 0x80u)
					MEM8(frame + 0x80u - edx) = 0u;
				eax = frame + 0x84u;
				edx = eax;
				do
				{
					character = MEM8(eax);
					eax++;
				} while (character != 0u);
				eax -= edx;
				name_end_ptr = frame - 1u;
				do
				{
					character = MEM8(name_end_ptr + 1u);
					name_end_ptr++;
				} while (character != 0u);
				suffix_dwords = eax >> 2;
				esi = edx;
				x86_rep_movs32(name_end_ptr, esi, suffix_dwords);
				x86_rep_movs8(name_end_ptr + suffix_dwords * 4u, esi + suffix_dwords * 4u, eax & 3u);
			}
			saved_game_device = device_3;
			found = SavedGamesContainsName(saved_game_device, frame);
			if (found == 0u)
				break;
			name_number++;
		}
		eax = 0u;
		do
		{
			character = MEM8(frame + eax);
			MEM8(eax + SavedGameLoadedFileName_VA) = character;
			eax++;
		} while (character != 0u);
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
	uint32_t buffer_size = 0, extra_block = 0;

	buffer_size = StorageDeviceGetReadBufferSize(device);
	if (buffer_size + 0x370u < 0x4000u)
	{
		SavedGameBlockCount = 1u;
		return;
	}
	buffer_size = StorageDeviceGetReadBufferSize(device);
	extra_block = (buffer_size + 0x370u) & 0x3FFFu;
	carry = extra_block != 0u;
	extra_block = 0u - extra_block;
	extra_block = 0u - (extra_block - extra_block - carry);
	buffer_size = StorageDeviceGetReadBufferSize(device);
	SavedGameBlockCount = extra_block + ((buffer_size + 0x370u) >> 14);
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
	uint32_t cluster_size = 0, eax = 0, frame = 0, free_bytes_low = 0, root_path = 0, total_bytes_high = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	local = (StorageDeviceQueryFreeSpace_Locals *)XBOX_PTR(frame);
	if (vcStorageDevice_present(storage_device) == 0u || vcStorageDevice_mounted(storage_device) == 0u)
	{
		g_esp = g_esp + 0x18u;
		return;
	}
	root_path = storage_device + 1u;
	eax = x86_call(xapi_GetDiskFreeSpaceExA, 0x0012DA6Au, 4, root_path, frame + 8u, frame, frame + 0x10u);
	if (eax == 0u)
	{
		g_esp = g_esp + 0x18u;
		return;
	}
	total_bytes_high = local->at_0[1];
	free_bytes_low = local->at_8[0];
	vcStorageDevice_total_bytes(storage_device)[0] = local->at_0[0];
	eax = local->at_8[1];
	vcStorageDevice_total_bytes(storage_device)[1] = total_bytes_high;
	vcStorageDevice_free_bytes(storage_device)[0] = free_bytes_low;
	vcStorageDevice_free_bytes(storage_device)[1] = eax;
	cluster_size = x86_call(xapi_XGetDiskClusterSizeA, 0x0012DA90u, 1, root_path);
	vcStorageDevice_cluster_size(storage_device) = cluster_size;
	g_esp = g_esp + 0x18u;
}

/* Mounts the memory unit of the device record in esi (XMountMUA for its port and slot) unless it is the
   hard disk, already mounted or not present (answers 0): on success stores its drive letter and marks it
   mounted, else stores the error at +0x1C and answers it. */
uint32_t StorageDeviceMount(uint32_t ecx, uint32_t storage_device)
{
	uint8_t drive_letter = 0, drive_letter_2 = 0;
	uint32_t eax = 0, frame = 0, mount_error = 0, root_path = 0;

	g_esp = g_esp - 4u;
	frame = g_esp;
	MEM32(frame) = ecx;
	if (vcStorageDevice_hard_disk(storage_device) != 0u || vcStorageDevice_mounted(storage_device) != 0u || vcStorageDevice_present(storage_device) == 0u)
	{
		g_esp = g_esp + 4u;
		return 0u;
	}
	eax = x86_call(XMountMUA, 0x0012DADDu, 3, vcStorageDevice_port(storage_device), vcStorageDevice_slot(storage_device), frame + 3u);
	mount_error = eax;
	if (mount_error != 0u)
	{
		vcStorageDevice_mount_error(storage_device) = mount_error;
		vcStorageDevice_mounted(storage_device) = 0u;
		g_esp = g_esp + 4u;
		return mount_error;
	}
	drive_letter = MEM8(frame + 3u);
	drive_letter_2 = (uint8_t)drive_letter;
	MEM8(vcStorageDevice_drive_letter_VA(storage_device)) = drive_letter;
	root_path = storage_device + 1u;
	x86_call(xapi_lstrcpyA, 0x0012DAFCu, 2, root_path, StorageDriveRootTemplate);
	MEM8(root_path) = drive_letter_2;
	vcStorageDevice_mount_error(storage_device) = mount_error;
	vcStorageDevice_mounted(storage_device) = 1u;
	g_esp = g_esp + 4u;
	return mount_error;
}

/* Begins a save-game signature with XCalculateSignatureBegin, feeds it the arguments through
   xapi_XCalculateSignatureUpdate and closes it with xapi_XapipCalculateSaveGameSignatureEnd, returning 0
   if the signature could not be started. */
void SaveGameCalculateSignature(uint32_t edx, uint32_t data, uint32_t size, uint32_t signature)
{
	uint32_t begin_result = 0, signature_handle = 0, size_2 = 0;
	uint32_t signature_3 = 0, data_3 = 0;

	data_3 = data;
	signature_3 = signature;
	g_edx = edx;
	begin_result = x86_call(XCalculateSignatureBegin, 0x0012DB28u, 1, 0u);
	signature_handle = begin_result;
	if (signature_handle == 0xFFFFFFFFu)
		return;
	size_2 = size;
	x86_call(xapi_XCalculateSignatureUpdate, 0x0012DB43u, 3, signature_handle, data_3, size_2);
	x86_call(xapi_XapipCalculateSaveGameSignatureEnd, 0x0012DB4Eu, 2, signature_handle, signature_3);
}

/* Applies the memory units that were inserted (bits of arg0) or removed (bits of arg1) to
   vcStorageDevices: an inserted unit gets its port and slot and is mounted with StorageDeviceMount and
   its free space read (StorageDeviceQueryFreeSpace); a removed unit is unmounted (XUnmountMU) and its
   record cleared. */
void StorageDevicesApplyChanges(uint32_t inserted, uint32_t removed)
{
	uint32_t ebx = 0, edi = 0, mounted = 0, port = 0, storage_device = 0, unit_offset = 0, vc_storage_device = 0;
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
	unit_offset = 0u;
	do
	{
		port = edi >> 1;
		ebx = shl32(1u, (int)(port & 0x1Fu));
		t1 = edi & 1u;
		edi = t1;
		stack_8 = ebx;
		if (t1 != 0u)
			stack_8 = ebx << 16;
		if ((stack_8 & inserted_2) != 0u)
		{
			MEM32(vc_storage_device + unit_offset + 0x3DC58u) = edi;
			MEM32(vc_storage_device + unit_offset + 0x3DC54u) = port;
			storage_device = vc_storage_device + unit_offset + 0x3DC40u;
			MEM32(vc_storage_device + unit_offset + 0x3DC4Cu) = 1u;
			mounted = StorageDeviceMount(port, storage_device);
			if (mounted == 0u)
			{
				storage_device = vcStorageDevices + unit_offset + 0x3DC40u;
				StorageDeviceQueryFreeSpace(storage_device);
			}
			vc_storage_device = vcStorageDevices;
		}
		if (edi == 1u)
			ebx = ebx << 16;
		if ((removed_2 & ebx) != 0u)
		{
			storage_device = vc_storage_device + unit_offset + 0x3DC40u;
			ebx = 0u;
			if (MEM32(vc_storage_device + unit_offset + 0x3DC48u) == 0u && vcStorageDevice_present(storage_device) != ebx && vcStorageDevice_mounted(storage_device) != ebx)
			{
				x86_call(XUnmountMU, 0x0012DC33u, 2, vcStorageDevice_port(storage_device), vcStorageDevice_slot(storage_device));
				MEM8(vcStorageDevice_drive_letter_VA(storage_device)) = ebx;
				edi = storage_device + 1u;
				x86_call(xapi_lstrcpyA, 0x0012DC44u, 2, edi, StorageDriveRootTemplate);
				vc_storage_device = vcStorageDevices;
				MEM8(edi) = ebx;
				vcStorageDevice_mounted(storage_device) = ebx;
			}
			MEM32(vc_storage_device + unit_offset + 0x3DC4Cu) = ebx;
			x86_rep_stos32(vc_storage_device + unit_offset + 0x3DC40u, 0u, 0xF710u);
		}
		unit_offset += 0x3DC40u;
		edi = stack + 1u;
		stack = edi;
	} while (edi < vcMemoryUnitCount);
}

/* Allocates vcStorageDevices (one record of 0x3DC40 bytes for the hard disk and one for each memory
   unit, vcMemoryUnitCount plus 1) and sets up the first, the hard disk, as always present, ready and
   mounted with the drive letter U. */
uint32_t StorageDevicesInit(uint32_t edx)
{
	uint32_t edx_2 = 0, root_path = 0, vc_storage_device = 0, vc_storage_device_count = 0, vc_storage_devices = 0;

	vc_storage_device_count = vcMemoryUnitCount + 1u;
	vcStorageDeviceCount = vc_storage_device_count;
	g_edx = edx;
	x86_call(crt_calloc, 0x0012DCA7u, 2, vc_storage_device_count, 0x3DC40u);
	vc_storage_devices = g_eax;
	root_path = vc_storage_devices + 1u;
	vcStorageDevices = vc_storage_devices;
	MEM8(vc_storage_devices) = 0x55u;
	x86_call(xapi_lstrcpyA, 0x0012DCC1u, 2, root_path, StorageDriveRootTemplate);
	edx_2 = g_edx;
	vc_storage_device = vcStorageDevices;
	MEM8(root_path) = 0x55u;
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
	uint32_t device_mask = 0, i = 0, mounted = 0, port = 0, slot = 0, unit_offset = 0, vc_storage_device = 0, vc_storage_device_2 = 0;
	uint32_t t1 = 0;

	device_mask = x86_call(XGetDevices, 0x0012DCFCu, 1, 0x1871E8u);
	vc_storage_device_2 = vcStorageDevices;
	i = 0u;
	vcMemoryUnitsInserted = device_mask | 0x80000000u;
	vcMemoryUnitsRemoved = 0u;
	StorageDeviceQueryFreeSpace(vc_storage_device_2);
	if (vcMemoryUnitCount <= 0u)
		return;
	unit_offset = 0u;
	do
	{
		port = i >> 1;
		device_mask = shl32(1u, (int)(port & 0x1Fu));
		t1 = i & 1u;
		slot = t1;
		if (t1 != 0u)
			device_mask = device_mask << 16;
		if ((vcMemoryUnitsInserted & device_mask) != 0u)
		{
			vc_storage_device = vcStorageDevices;
			MEM32(unit_offset + vc_storage_device + 0x3DC58u) = slot;
			MEM32(unit_offset + vc_storage_device + 0x3DC54u) = port;
			MEM32(unit_offset + vc_storage_device + 0x3DC4Cu) = 1u;
			mounted = StorageDeviceMount(port, unit_offset + vc_storage_device + 0x3DC40u);
			if (mounted == 0u)
				StorageDeviceQueryFreeSpace(unit_offset + vcStorageDevices + 0x3DC40u);
		}
		unit_offset += 0x3DC40u;
		i++;
	} while (i < vcMemoryUnitCount);
}

/* Unmounts every memory unit of vcStorageDevices that is present (XUnmountMU), clears its record and
   zeroes vcMemoryUnitsInserted and vcMemoryUnitsRemoved. */
uint32_t StorageDevicesUnmountAll(void)
{
	uint32_t ebx = 0, record = 0, root_path = 0, unit_offset = 0, units = 0, vc_storage_device = 0;
	uint32_t stack = 0;

	units = vcMemoryUnitCount;
	ebx = 0u;
	stack = 0u;
	if (units <= 0u)
	{
		vcMemoryUnitsInserted = ebx;
		vcMemoryUnitsRemoved = ebx;
		return units;
	}
	vc_storage_device = vcStorageDevices;
	unit_offset = 0u;
	do
	{
		record = vc_storage_device + unit_offset;
		if (MEM32(vc_storage_device + unit_offset + 0x3DC4Cu) != ebx)
		{
			if (MEM32(record + 0x3DC48u) == ebx && MEM32(record + 0x3DC4Cu) != ebx && MEM32(record + 0x3DC50u) != ebx)
			{
				x86_call(XUnmountMU, 0x0012DDF9u, 2, MEM32(record + 0x3DC54u), MEM32(record + 0x3DC58u));
				MEM8(record + 0x3DC40u) = ebx;
				root_path = record + 0x3DC41u;
				x86_call(xapi_lstrcpyA, 0x0012DE12u, 2, root_path, StorageDriveRootTemplate);
				vc_storage_device = vcStorageDevices;
				MEM8(root_path) = ebx;
				MEM32(record + 0x3DC50u) = ebx;
			}
			MEM32(vc_storage_device + unit_offset + 0x3DC4Cu) = ebx;
			x86_rep_stos32(vc_storage_device + unit_offset + 0x3DC40u, 0u, 0xF710u);
		}
		unit_offset += 0x3DC40u;
		units = stack + 1u;
		stack = units;
	} while (units < vcMemoryUnitCount);
	vcMemoryUnitsInserted = ebx;
	vcMemoryUnitsRemoved = ebx;
	return units;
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
	uint32_t event = 0;

	event = vcStorageEvent;
	MEM32(device) = vcStorageEventDevice;
	MEM32(result) = vcStorageEventResult;
	if (event != 0u)
		vcStorageEvent = 0u;
	return event;
}

/* Returns the present flag at offset +0xC of the storage device at arg0. */
uint32_t StorageDeviceGetPresent(uint32_t device)
{
	return MEM32(device * 0x3DC40u + vcStorageDevices + 0xCu);
}

/* Returns 1 when the storage device at arg0 has both its +0xC and +0x10 fields set, otherwise 0. */
uint32_t StorageDeviceIsReady(uint32_t device)
{
	uint32_t storage_device = 0;

	storage_device = device * 0x3DC40u + vcStorageDevices;
	if (vcStorageDevice_present(storage_device) == 0u || vcStorageDevice_mounted(storage_device) == 0u)
	{
		storage_device = 0u;
		return storage_device;
	}
	storage_device = 1u;
	return storage_device;
}

/* Returns the device's free space at +0x30 (0xFFFFFFFF when +0x34 is set), or 0 when the device is not
   present. */
uint32_t StorageDeviceGetFreeSpace(uint32_t device)
{
	uint32_t storage_device = 0;

	storage_device = device * 0x3DC40u + vcStorageDevices;
	if (vcStorageDevice_present(storage_device) == 0u)
	{
		storage_device = 0u;
		return storage_device;
	}
	if (vcStorageDevice_free_bytes(storage_device)[1] == 0u)
	{
		storage_device = vcStorageDevice_free_bytes(storage_device)[0];
		return storage_device;
	}
	storage_device = 0xFFFFFFFFu;
	return storage_device;
}

/* Returns the file/entry count at +0x38 of the storage device at arg0, or 0 when the device is not
   present. */
uint32_t StorageDeviceGetFileCount(uint32_t device)
{
	uint32_t storage_device = 0;

	storage_device = device * 0x3DC40u + vcStorageDevices;
	if (vcStorageDevice_present(storage_device) != 0u)
	{
		storage_device = vcStorageDevice_save_count(storage_device);
		return storage_device;
	}
	storage_device = 0u;
	return storage_device;
}

/* When the device's entry count is positive, copies the 0x26-dword entry at arg1 (stride 0x98) into
   arg2. */
void StorageDeviceCopyFileEntry(uint32_t device, uint32_t index, uint32_t destination)
{
	uint32_t device_offset = 0, save_count = 0, vc_storage_device = 0;

	device_offset = device * 0x3DC40u;
	vc_storage_device = vcStorageDevices;
	save_count = MEM32(device_offset + vc_storage_device + 0x38u);
	device_offset += vc_storage_device;
	if ((int32_t)save_count <= 0)
		return;
	x86_rep_movs32(destination, index * 0x98u + device_offset + 0x3Cu, 0x26u);
}

/* Returns the device's cluster size (+0x20) doubled plus 0x1018, or 0 when the device is not present. */
uint32_t StorageDeviceGetReadBufferSize(uint32_t device)
{
	uint32_t storage_device = 0;

	storage_device = device * 0x3DC40u + vcStorageDevices;
	if (vcStorageDevice_present(storage_device) == 0u)
	{
		storage_device = 0u;
		return storage_device;
	}
	storage_device = vcStorageDevice_cluster_size(storage_device) * 2u + 0x1018u;
	return storage_device;
}

/* Converts the UTF-16 string at arg0 to single-byte characters at arg1, writing 1 for code units above
   0xFF. */
void StringUtf16ToAnsi(uint32_t source, uint32_t destination)
{
	uint16_t code_unit = 0;
	uint32_t destination_ptr = 0, source_ptr = 0;

	source_ptr = source;
	code_unit = MEM16(source_ptr);
	if (code_unit == 0u)
	{
		MEM8(destination) = 0u;
		return;
	}
	destination_ptr = destination;
	do
	{
		if (code_unit <= 0xFFu)
			MEM8(destination_ptr) = MEM8(source_ptr);
		else
			MEM8(destination_ptr) = 1u;
		code_unit = MEM16(source_ptr + 2u);
		source_ptr += 2u;
		destination_ptr++;
	} while (code_unit != 0u);
	MEM8(destination_ptr) = (uint8_t)code_unit;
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
		if (vcStorageDevice_mounted(eax) == 0u)
		{
			g_esp = g_esp + 0x40u;
			return;
		}
		x86_call(XMUNameFromDriveLetter, 0x0012E040u, 3, (int8_t)MEM8(vcStorageDevice_drive_letter_VA(eax)), frame, 0x20u);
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
	uint32_t blocks_needed_2 = 0, frame = 0, launch_result = 0;

	g_esp = g_esp - 0xC00u;
	frame = g_esp;
	local = (SystemLaunchDashboardForBlocks_Locals *)XBOX_PTR(frame);
	blocks_needed_2 = blocks_needed;
	local->at_0[0] = 2u;
	local->at_0[1] = 0u;
	local->at_0[2] = 0x55u;
	local->blocks_needed = blocks_needed_2;
	launch_result = x86_call(XLaunchNewImageA, 0x0012E0A5u, 2, 0u, frame);
	g_esp = g_esp + 0xC00u;
	return launch_result;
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
	uint32_t device_mask = 0, ecx = 0, frame = 0, i = 0, i_2 = 0, unit_bit = 0, unit_count = 0, vc_memory_units_inserted = 0;

	g_esp = g_esp - 8u;
	frame = g_esp;
	local = (MemoryUnitUpdateDeviceChanges_Locals *)XBOX_PTR(frame);
	x86_call(XGetDeviceChanges, 0x0012E0C7u, 3, 0x1871E8u, frame + 4u, frame);
	device_mask = local->at_4;
	ecx = local->at_0;
	if (device_mask != 0u || ecx != 0u)
	{
		StorageDevicesApplyChanges(device_mask, ecx);
		ecx = local->at_0;
		device_mask = local->at_4;
	}
	vc_memory_units_inserted = (~ecx & vcMemoryUnitsInserted) | device_mask;
	device_mask = (~device_mask & vcMemoryUnitsRemoved) | ecx;
	ecx = vcStorageEvent;
	vcStorageEventResult = 1u;
	vcMemoryUnitsInserted = vc_memory_units_inserted;
	vcMemoryUnitsRemoved = device_mask;
	if (ecx != 0u)
	{
		g_esp = g_esp + 8u;
		return;
	}
	if (vc_memory_units_inserted == 0u)
	{
		if (device_mask == 0u)
		{
			g_esp = g_esp + 8u;
			return;
		}
		unit_count = vcMemoryUnitCount;
		i_2 = 0u;
		if (unit_count == 0u)
		{
			g_esp = g_esp + 8u;
			return;
		}
		for (;;)
		{
			unit_bit = shl32(1u, (int)((i_2 >> 1) & 0x1Fu));
			if ((i_2 & 1u) != 0u)
				unit_bit = unit_bit << 16;
			if ((unit_bit & device_mask) != 0u)
				break;
			i_2++;
			if (unit_count <= i_2)
			{
				g_esp = g_esp + 8u;
				return;
			}
		}
		unit_bit = shl32(1u, (int)((i_2 >> 1) & 0x1Fu));
		if ((i_2 & 1u) != 0u)
			unit_bit = unit_bit << 16;
		vcMemoryUnitsRemoved = device_mask & ~unit_bit;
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
	unit_count = vcMemoryUnitCount;
	i = 0u;
	if (unit_count == 0u)
	{
		g_esp = g_esp + 8u;
		return;
	}
	for (;;)
	{
		unit_bit = shl32(1u, (int)((i >> 1) & 0x1Fu));
		if ((i & 1u) != 0u)
			unit_bit = unit_bit << 16;
		if ((unit_bit & vc_memory_units_inserted) != 0u)
			break;
		i++;
		if (unit_count <= i)
		{
			g_esp = g_esp + 8u;
			return;
		}
	}
	unit_bit = shl32(1u, (int)((i >> 1) & 0x1Fu));
	if ((i & 1u) != 0u)
		unit_bit = unit_bit << 16;
	vcStorageEventDevice = i + 1u;
	vcMemoryUnitsInserted = vc_memory_units_inserted & ~unit_bit;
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
uint32_t StorageSaveGameReadFileInfo(uint32_t device, uint32_t save_index)
{
	StorageSaveGameReadFileInfo_Locals *local = NULL;
	uint8_t time_byte = 0, time_part = 0;
	uint16_t year = 0;
	uint32_t eax = 0, file_handle = 0, frame = 0, save_index_2 = 0, storage_device = 0;

	g_esp = g_esp - 0x13Cu;
	frame = g_esp;
	local = (StorageSaveGameReadFileInfo_Locals *)XBOX_PTR(frame);
	save_index_2 = save_index;
	storage_device = device * 0x3DC40u + vcStorageDevices;
	x86_call(xapi_lstrcpynA, 0x0012E2A4u, 3, frame + 0x38u, (save_index_2 + 0x2Fu) * 0x344u + storage_device, 0x104u);
	x86_call(xapi_lstrcatA, 0x0012E2B3u, 2, frame + 0x38u, GameXsvText_VA);
	x86_call(xapi_CreateFileA, 0x0012E2CCu, 6, frame + 0x38u, 0x80000000u, 0u, 0u, 3u, 0u);
	eax = g_eax;
	file_handle = eax;
	if (file_handle == 0xFFFFFFFFu)
	{
		g_esp = g_esp + 0x13Cu;
		return 0u;
	}
	x86_call(xapi_GetFileSizeEx, 0x0012E2EAu, 2, file_handle, frame + 0x18u);
	eax = x86_call(xapi_GetFileTime, 0x0012E2FFu, 4, file_handle, frame + 0x30u, frame + 0x28u, frame + 0x20u);
	if (eax != 0u)
	{
		x86_call(xapi_FileTimeToLocalFileTime, 0x0012E312u, 2, frame + 0x20u, frame + 0x10u);
		x86_call(xapi_FileTimeToSystemTime, 0x0012E321u, 2, frame + 0x10u, frame);
		time_byte = local->at_A;
		eax = save_index_2 * 0x98u + storage_device;
		MEM8(eax + 0xCBu) = local->at_8;
		time_part = local->at_C;
		MEM8(eax + 0xCAu) = time_byte;
		time_byte = local->at_6;
		MEM8(eax + 0xC9u) = time_part;
		time_part = local->at_2;
		MEM8(eax + 0xCCu) = time_byte;
		year = local->at_0;
		MEM8(eax + 0xC8u) = 0u;
		MEM8(eax + 0xCDu) = time_part;
		MEM16(eax + 0xCEu) = year;
	}
	x86_call(xapi_CloseHandle, 0x0012E375u, 1, file_handle);
	g_esp = g_esp + 0x13Cu;
	return local->at_18;
}

/* Enumerates the save games of storage device arg0 with XFindFirstSaveGame and XFindNextSaveGame up to
   0x20 entries, fills each entry using StringUtf16ToAnsi and StorageSaveGameReadFileInfo, closes the
   search with XFindClose, and sets vcStorageEvent to 5. */
void StorageDeviceScanSaveGames(uint32_t device)
{
	uint32_t device_2 = 0, eax = 0, edi = 0, found_name_ptr = 0, i = 0, save_count = 0, save_count_2 = 0, storage_device = 0;
	uint32_t device_3 = 0;

	device_3 = device;
	device_2 = device;
	storage_device = device_2 * 0x3DC40u + vcStorageDevices;
	vcStorageEventDevice = device_2;
	i = 0u;
	if (vcStorageDevice_present(storage_device) == 0u || vcStorageDevice_mounted(storage_device) == i)
	{
		vcStorageEventResult = i;
		vcStorageEvent = 5u;
		return;
	}
	StorageDeviceQueryFreeSpace(storage_device);
	vcStorageDevice_save_count(storage_device) = i;
	eax = x86_call(xapi_XFindFirstSaveGame, 0x0012E3E8u, 2, storage_device + 1u, storage_device + 0x983Cu);
	edi = eax;
	if (edi == 0xFFFFFFFFu)
	{
		vcStorageEventResult = i;
		vcStorageEvent = 5u;
		return;
	}
	vcStorageDevice_save_count(storage_device) = 1;
	eax = x86_call(xapi_XFindNextSaveGame, 0x0012E419u, 2, edi, storage_device + 0x9B80u);
	if (eax != 0u)
	{
		do
		{
			save_count_2 = vcStorageDevice_save_count(storage_device) + 1u;
			save_count = save_count_2;
			vcStorageDevice_save_count(storage_device) = save_count_2;
			if ((int32_t)save_count > 0x20)
				break;
			eax = x86_call(xapi_XFindNextSaveGame, 0x0012E442u, 2, edi, save_count * 0x344u + storage_device + 0x983Cu);
		} while (eax != 0u);
	}
	x86_call(xapi_XFindClose, 0x0012E44Cu, 1, edi);
	if (vcStorageDevice_save_count(storage_device) <= (int32_t)i)
	{
		vcStorageEventResult = 1u;
		vcStorageEvent = 5u;
		return;
	}
	found_name_ptr = storage_device + 0x9A80u;
	edi = storage_device + 0xBCu;
	do
	{
		StringUtf16ToAnsi(found_name_ptr, edi - 0x80u);
		eax = device_3;
		eax = StorageSaveGameReadFileInfo(eax, i);
		MEM32(edi) = eax - 0x18u;
		found_name_ptr += 0x344u;
		edi += 0x98u;
		i++;
	} while ((int32_t)i < vcStorageDevice_save_count(storage_device));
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
	uint32_t data_ptr = 0, device_2 = 0, eax = 0, edi = 0, esi = 0, frame = 0, storage_device = 0;
	uint32_t size_3 = 0, buffer_2 = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 0x134u;
	frame = g_esp;
	local = (StorageDeviceReadSaveGame_Locals *)XBOX_PTR(frame);
	buffer_2 = buffer;
	size_3 = size;
	device_2 = device;
	storage_device = device_2 * 0x3DC40u + vcStorageDevices;
	vcStorageEventDevice = device_2;
	if (vcStorageDevice_present(storage_device) == 0u || vcStorageDevice_mounted(storage_device) == 0u)
	{
		x86_call(xapi_GetLastError, 0x0012E59Bu, 0);
		vcStorageEventResult = 0u;
		vcStorageEvent = 0xEu;
		g_esp = g_esp + 0x134u;
		return 0u;
	}
	x86_rep_stos32(frame + 4u, 0u, 6u);
	save_index = (save_index + 0x2Fu) * 0x344u + storage_device;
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
	data_ptr = buffer_2;
	x86_call(xapi_ReadFile, 0x0012E588u, 5, esi, data_ptr, edi, frame, 0u);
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
	storage_device = g_edx;
	SaveGameCalculateSignature(storage_device, data_ptr, edi, frame + 0x1Cu);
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
	uint16_t time_part = 0;
	uint32_t data_ptr = 0, data_size = 0, device_2 = 0, edx = 0, file_handle = 0, frame = 0, i = 0, name_2 = 0, result = 0, result_2 = 0, vc_storage_device = 0;
	uint32_t stack = 0, stack_44C = 0, stack_450 = 0, size_3 = 0, data_3 = 0;

	g_esp = g_esp - 0x434u;
	frame = g_esp;
	local = (StorageDeviceWriteSaveGame_Locals *)XBOX_PTR(frame);
	data_3 = data;
	size_3 = size;
	device_2 = device;
	vc_storage_device = device_2 * 0x3DC40u + vcStorageDevices;
	vcStorageEventDevice = device_2;
	file_handle = 0u;
	if (vcStorageDevice_present(vc_storage_device) == 0u || vcStorageDevice_mounted(vc_storage_device) == 0u)
	{
		result = x86_call(xapi_GetLastError, 0x0012E8A6u, 0);
		vcStorageEventResult = 0u;
		if (result != 0u)
		{
			zero = result - 0x48Fu == 0u;
			vcStorageEvent = (((zero == 0u) - 1u) & 0xCu) + 1u;
		}
		if (file_handle != 0u)
			x86_call(xapi_CloseHandle, 0x0012E8D3u, 1, file_handle);
		g_esp = g_esp + 0x434u;
		return;
	}
	x86_call(xapi_GetLocalTime, 0x0012E655u, 1, frame + 4u);
	name_2 = name;
	g_ebx = ebx;
	x86_call(xapi_wsprintfW, 0x0012E66Cu, 3, frame + 0x2Cu, SavedGameNameFormat_VA, name_2);
	time_part = local->at_C[0];
	if (time_part >= 0xAu)
	{
		if (time_part <= 0xCu)
		{
			stack = time_part - 0xCu;
			stack_44C = SavedGameNameNumberFormat_VA;
			stack_450 = frame + 0x12Cu;
		}
		else
		{
			stack = time_part - 0xCu;
			stack_44C = SavedGameNameNumberFormat_VA;
			stack_450 = frame + 0x12Cu;
		}
	}
	else
	{
		stack = time_part;
		stack_44C = SavedGameNameSmallNumberFormat_VA;
		stack_450 = frame + 0x12Cu;
	}
	g_ebx = ebx;
	x86_call(xapi_wsprintfW, 0x0012E6C2u, 3, stack_450, stack_44C, stack);
	x86_call(crt_wcscat, 0x0012E6D7u, 2, frame + 0x2Cu, frame + 0x12Cu);
	time_part = local->at_C[1];
	if (time_part >= 0xAu)
	{
		stack = time_part;
		stack_44C = SavedGameNameNumberFormat_VA;
		stack_450 = frame + 0x12Cu;
	}
	else
	{
		stack = time_part;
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
	if (vcStorageDevice_save_count(vc_storage_device) > 0)
	{
		do
		{
			result = x86_call(crt_wcscmp, 0x0012E77Au, 2, frame + 0x2Cu, i * 0x344u + vc_storage_device + 0x9A80u);
			if (result == 0u)
			{
				x86_call(crt_wcscat, 0x0012E790u, 2, frame + 0x2Cu, SavedGameNameRepeatSuffix_VA);
				i = 0u;
			}
			i++;
		} while ((int32_t)i < vcStorageDevice_save_count(vc_storage_device));
	}
	result = x86_call(xapi_XCreateSaveGame, 0x0012E7BAu, 6, vc_storage_device + 1u, frame + 0x2Cu, 1u, 0u, frame + 0x330u, 0x104u);
	if (result != 0u)
	{
		result = x86_call(xapi_GetLastError, 0x0012E8A6u, 0);
		vcStorageEventResult = 0u;
		if (result != 0u)
		{
			zero = result - 0x48Fu == 0u;
			vcStorageEvent = (((zero == 0u) - 1u) & 0xCu) + 1u;
		}
		if (file_handle != 0u)
			x86_call(xapi_CloseHandle, 0x0012E8D3u, 1, file_handle);
		g_esp = g_esp + 0x434u;
		return;
	}
	x86_call(xapi_lstrcpynA, 0x0012E7DCu, 3, frame + 0x22Cu, frame + 0x330u, 0x104u);
	x86_call(xapi_lstrcatA, 0x0012E7EEu, 2, frame + 0x22Cu, GameXsvText_VA);
	edx = g_edx;
	g_edx = edx;
	result = x86_call(XCalculateSignatureBegin, 0x0012E7F5u, 1, 0u);
	data_size = size_3;
	data_ptr = data_3;
	result_2 = result;
	if (result_2 != 0xFFFFFFFFu)
	{
		x86_call(xapi_XCalculateSignatureUpdate, 0x0012E812u, 3, result_2, data_ptr, data_size);
		x86_call(xapi_XapipCalculateSaveGameSignatureEnd, 0x0012E81Du, 2, result_2, frame + 0x18u);
	}
	local->at_14 = data_size;
	x86_call(xapi_CreateFileA, 0x0012E83Du, 6, frame + 0x22Cu, 0x40000000u, 0u, 0u, 2u, 0u);
	result = g_eax;
	file_handle = result;
	if (file_handle == 0xFFFFFFFFu)
	{
		result = x86_call(xapi_GetLastError, 0x0012E8A6u, 0);
		vcStorageEventResult = 0u;
		if (result != 0u)
		{
			zero = result - 0x48Fu == 0u;
			vcStorageEvent = (((zero == 0u) - 1u) & 0xCu) + 1u;
		}
		if (file_handle != 0u)
			x86_call(xapi_CloseHandle, 0x0012E8D3u, 1, file_handle);
		g_esp = g_esp + 0x434u;
		return;
	}
	result = x86_call(xapi_WriteFile, 0x0012E858u, 5, file_handle, frame + 0x14u, 0x18u, frame, 0u);
	if (result == 0u || local->at_0 != 0x18u)
	{
		result = x86_call(xapi_GetLastError, 0x0012E8A6u, 0);
		vcStorageEventResult = 0u;
		if (result != 0u)
		{
			zero = result - 0x48Fu == 0u;
			vcStorageEvent = (((zero == 0u) - 1u) & 0xCu) + 1u;
		}
		if (file_handle != 0u)
			x86_call(xapi_CloseHandle, 0x0012E8D3u, 1, file_handle);
		g_esp = g_esp + 0x434u;
		return;
	}
	result = x86_call(xapi_WriteFile, 0x0012E872u, 5, file_handle, data_ptr, data_size, frame, 0u);
	if (result == 0u || data_size != local->at_0)
	{
		result = x86_call(xapi_GetLastError, 0x0012E8A6u, 0);
		vcStorageEventResult = 0u;
		if (result != 0u)
		{
			zero = result - 0x48Fu == 0u;
			vcStorageEvent = (((zero == 0u) - 1u) & 0xCu) + 1u;
		}
		if (file_handle != 0u)
			x86_call(xapi_CloseHandle, 0x0012E8D3u, 1, file_handle);
		g_esp = g_esp + 0x434u;
		return;
	}
	x86_call(xapi_CloseHandle, 0x0012E882u, 1, file_handle);
	vcStorageEventResult = 1u;
	vcStorageEvent = 7u;
	g_esp = g_esp + 0x434u;
}

/* Deletes the save game at index arg1 on storage device arg0 with XDeleteSaveGame and sets
   vcStorageEvent to 8. */
void StorageDeviceDeleteSaveGame(uint32_t device, uint32_t index)
{
	uint32_t device_2 = 0, storage_device = 0;

	device_2 = device;
	storage_device = device_2 * 0x3DC40u + vcStorageDevices;
	vcStorageEventDevice = device_2;
	if (vcStorageDevice_present(storage_device) != 0u && vcStorageDevice_mounted(storage_device) != 0u)
	{
		index = index * 0x344u + storage_device + 0x9A80u;
		x86_call(xapi_XDeleteSaveGame, 0x0012E923u, 2, storage_device + 1u, index);
		vcStorageDevice_save_count(storage_device) = 0;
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
