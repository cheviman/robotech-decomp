/**
 *    Name:        game/saves.c
 *    Description: the saved games: the profiles, the devices and what a save holds
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* Clears each of StorageDeviceSavedGamesCount saved-game entries in StorageDeviceSavedGames and marks
   them empty. */
void SavedGamesResetSlots(void)
{
	uint32_t devices_left = 0, free_space_ptr = 0;
	uint32_t t1 = 0;

	devices_left = StorageDeviceSavedGamesCount;
	if ((int32_t)devices_left <= 0)
		return;
	free_space_ptr = StorageDeviceSavedGames + 0x3708u;
	do
	{
		x86_rep_stos32(free_space_ptr - 0x3708u, 0u, 0xDC0u);
		MEM32(free_space_ptr - 4u) = 1u;
		MEM32(free_space_ptr) = 0u;
		MEM32(free_space_ptr - 8u) = 0xFFFFFFFFu;
		t1 = devices_left;
		devices_left = t1 - 1u;
		free_space_ptr += 0x370Cu;
	} while (t1 != 1u);
}

/* Searches the saved-game slot selected by ecx for a string equal to name and returns 1 when found. */
uint32_t SavedGamesContainsName(uint32_t slot, uint32_t name)
{
	uint32_t carry = 0;
	uint8_t name_byte = 0, name_char = 0;
	uint32_t device_saved_games = 0, difference = 0, found = 0, game_count = 0, game_record = 0, i = 0, name_cursor = 0, record_name_ptr = 0;
	uint8_t t1 = 0, t3 = 0;
	uint32_t t2 = 0;

	device_saved_games = StorageDeviceSavedGames;
	slot = slot * 0x370Cu;
	game_count = MEM32(slot + device_saved_games + 0x3700u);
	slot += device_saved_games;
	found = 0u;
	i = 0u;
	if ((int32_t)game_count <= 0)
		return found;
	game_record = slot;
	for (;;)
	{
		name_cursor = name;
		record_name_ptr = game_record;
		for (;;)
		{
			name_byte = MEM8(name_cursor);
			name_char = (uint8_t)name_byte;
			t1 = MEM8(record_name_ptr);
			carry = name_byte < t1;
			if (name_byte != t1)
			{
				t2 = name_cursor - name_cursor - carry;
				carry = x86_carry_sub32(name_cursor, name_cursor, carry);
				difference = t2 + 1u - carry;
				break;
			}
			if (name_char != 0u)
			{
				name_byte = MEM8(name_cursor + 1u);
				name_char = (uint8_t)name_byte;
				t3 = MEM8(record_name_ptr + 1u);
				carry = name_byte < t3;
				if (name_byte != t3)
				{
					t2 = name_cursor - name_cursor - carry;
					carry = x86_carry_sub32(name_cursor, name_cursor, carry);
					difference = t2 + 1u - carry;
					break;
				}
				name_cursor += 2u;
				record_name_ptr += 2u;
				if (name_char != 0u)
					continue;
			}
			difference = 0u;
			break;
		}
		if (difference == 0u)
			break;
		i++;
		game_record += 0x370u;
		if ((int32_t)game_count <= (int32_t)i)
		{
			found = 0u;
			return found;
		}
	}
	found = 1u;
	return found;
}

/* Frees StorageDeviceSavedGames with crt_free when it is non-null. */
uint32_t SavedGamesFree(uint32_t edx)
{
	uint32_t block = 0;

	block = StorageDeviceSavedGames;
	if (block != 0u)
	{
		g_edx = edx;
		x86_call(crt_free, 0x0002E24Fu, 1, block);
		block = g_eax;
	}
	return block;
}

/* The tail of SavedGamesFree (0x2E240, entered 5 bytes in after it loads the saved-games buffer at
   0x1EA5F8 into eax): frees eax with crt_free when it is not null. Nothing calls it: the decompiler
   split it off. */
uint32_t SavedGamesFreeTail(uint32_t block, uint32_t edx)
{
	if (block != 0u)
	{
		g_edx = edx;
		x86_call(crt_free, 0x0002E24Fu, 1, block);
		block = g_eax;
	}
	return block;
}

/* Resets saved-game slots, sets SavedGamesTask to 2, calls MemoryUnitUpdateDeviceChanges, and stores a
   double from PerformanceCounterGetSeconds at 0x1B09C0. */
uint32_t SavedGamesTaskStart(void)
{
	uint32_t eax = 0, ignored = 0;
	double saved_games_task_start_time = 0;

	StorageDevicesEnumerate();
	SavedGamesResetSlots();
	SavedGamesTask = 2u;
	MemoryUnitUpdateDeviceChanges();
	SavedGamesTaskTicks = 0u;
	PerformanceCounterGetSeconds(&eax, &ignored, &saved_games_task_start_time);
	MEMD(SavedGamesTaskStartTime_VA) = saved_games_task_start_time;
	return eax;
}

/* Jumps to the engine's function that unmounts each memory unit still mounted (XUnmountMU), clears its
   record and forgets the units inserted and removed; the game's three exits call it. */
uint32_t MemoryUnitsUnmountAll(void)
{
	return StorageDevicesUnmountAll();
}

/* Deletes the saved game number arg1 of device arg0 (SavedGamesTask 6, StorageDeviceDeleteSaveGame),
   clears its slot in the table and notes the time (0x1B09C0). */
void SavedGameDelete(uint32_t device_index, uint32_t game_index)
{
	uint32_t device = 0, game = 0, ignored = 0, ignored_2 = 0;
	double saved_games_task_start_time = 0;

	device = device_index;
	game = game_index;
	SavedGamesTask = 6u;
	StorageDeviceDeleteSaveGame(device, game);
	x86_rep_stos32(game * 0x370u + (StorageDeviceSavedGames + device * 0x370Cu), 0u, 0xDCu);
	PerformanceCounterGetSeconds(&ignored, &ignored_2, &saved_games_task_start_time);
	MEMD(SavedGamesTaskStartTime_VA) = saved_games_task_start_time;
}

/* Resets SavedGamesScanDevice and SavedGamesScanDevicesLeft, then scans saved-game devices calling
   StorageDeviceGetPresent, StorageDeviceIsReady, StorageDeviceScanSaveGames, StorageDeviceGetFreeSpace
   and StorageDeviceGetReadBufferSize until it finds the first device to process. */
uint32_t SavedGamesScanFirstDevice(void)
{
	uint32_t buffer_size = 0, count = 0, device_count = 0, device_index = 0, device_record = 0, device_record_2 = 0, device_saved_games = 0, ebp = 0, free_space = 0, i = 0, present = 0, ready = 0, saved_games_scan_devices_left = 0;

	saved_games_scan_devices_left = StorageDeviceSavedGamesCount;
	i = 0u;
	ebp = 0u;
	SavedGamesScanDevicesLeft = saved_games_scan_devices_left;
	SavedGamesScanDevice = 0u;
	if ((int32_t)saved_games_scan_devices_left <= 0)
		return ebp;
	device_saved_games = StorageDeviceSavedGames;
	count = 0xFFFFFFFFu;
	for (;;)
	{
		MEM32(i * 0x370Cu + device_saved_games + 0x3704u) = 0u;
		present = StorageDeviceGetPresent(i);
		if (present == 0u)
		{
			i = SavedGamesScanDevice;
			device_saved_games = StorageDeviceSavedGames;
			device_record = i * 0x370Cu + device_saved_games;
			DeviceSavedGames_count(device_record) = count;
			DeviceSavedGames_status(device_record) = 1;
		}
		else
		{
			ready = StorageDeviceIsReady(SavedGamesScanDevice);
			if (ready != 0u)
				break;
			i = SavedGamesScanDevice;
			device_saved_games = StorageDeviceSavedGames;
			device_record = i * 0x370Cu + device_saved_games;
			DeviceSavedGames_count(device_record) = count;
			DeviceSavedGames_status(device_record) = 2;
		}
		SavedGamesScanDevicesLeft = SavedGamesScanDevicesLeft - 1u;
		device_count = StorageDeviceSavedGamesCount;
		i++;
		SavedGamesScanDevice = i;
		if ((int32_t)device_count <= (int32_t)i)
			return ebp;
	}
	StorageDeviceScanSaveGames(SavedGamesScanDevice);
	free_space = StorageDeviceGetFreeSpace(SavedGamesScanDevice);
	device_index = SavedGamesScanDevice;
	device_saved_games = StorageDeviceSavedGames;
	MEM32(device_index * 0x370Cu + device_saved_games + 0x3708u) = free_space;
	device_record_2 = device_index * 0x370Cu + device_saved_games;
	buffer_size = StorageDeviceGetReadBufferSize(device_index);
	if ((uint32_t)DeviceSavedGames_free_space(device_record_2) < buffer_size + 0x2E4u)
		DeviceSavedGames_status(device_record_2) = 3;
	return 1u;
}

/* Continues scanning from SavedGamesScanDevice, calling StorageDeviceGetPresent, StorageDeviceIsReady,
   StorageDeviceScanSaveGames, StorageDeviceGetFreeSpace and StorageDeviceGetReadBufferSize, then
   advances SavedGamesScanDevice and decrements SavedGamesScanDevicesLeft. */
uint32_t SavedGamesScanNextDevice(void)
{
	uint32_t buffer_size = 0, count = 0, device_count = 0, device_index = 0, device_record = 0, device_record_2 = 0, device_saved_games = 0, ecx = 0, free_space = 0, i = 0, present = 0, ready = 0, saved_games_scan_device = 0;

	i = SavedGamesScanDevice;
	ecx = 0u;
	if (StorageDeviceSavedGamesCount <= (int32_t)i)
		return ecx;
	device_saved_games = StorageDeviceSavedGames;
	count = 0xFFFFFFFFu;
	for (;;)
	{
		MEM32(i * 0x370Cu + device_saved_games + 0x3704u) = 0u;
		present = StorageDeviceGetPresent(i);
		if (present == 0u)
		{
			i = SavedGamesScanDevice;
			device_saved_games = StorageDeviceSavedGames;
			device_record = i * 0x370Cu + device_saved_games;
			DeviceSavedGames_count(device_record) = count;
			DeviceSavedGames_status(device_record) = 1;
		}
		else
		{
			ready = StorageDeviceIsReady(SavedGamesScanDevice);
			if (ready != 0u)
				break;
			i = SavedGamesScanDevice;
			device_saved_games = StorageDeviceSavedGames;
			device_record = i * 0x370Cu + device_saved_games;
			DeviceSavedGames_count(device_record) = count;
			DeviceSavedGames_status(device_record) = 2;
		}
		SavedGamesScanDevicesLeft = SavedGamesScanDevicesLeft - 1u;
		device_count = StorageDeviceSavedGamesCount;
		i++;
		SavedGamesScanDevice = i;
		if ((int32_t)device_count <= (int32_t)i)
			return 0u;
	}
	StorageDeviceScanSaveGames(SavedGamesScanDevice);
	free_space = StorageDeviceGetFreeSpace(SavedGamesScanDevice);
	device_index = SavedGamesScanDevice;
	device_saved_games = StorageDeviceSavedGames;
	MEM32(device_index * 0x370Cu + device_saved_games + 0x3708u) = free_space;
	device_record_2 = device_index * 0x370Cu + device_saved_games;
	buffer_size = StorageDeviceGetReadBufferSize(device_index);
	if ((uint32_t)DeviceSavedGames_free_space(device_record_2) < buffer_size + 0x2E4u)
		DeviceSavedGames_status(device_record_2) = 3;
	saved_games_scan_device = SavedGamesScanDevice + 1u;
	SavedGamesScanDevicesLeft = SavedGamesScanDevicesLeft - 1u;
	SavedGamesScanDevice = saved_games_scan_device;
	return 1u;
}

/* Checks one saved-game device with StorageDeviceGetPresent, StorageDeviceIsReady,
   StorageDeviceScanSaveGames, StorageDeviceGetFreeSpace and StorageDeviceGetReadBufferSize, setting the
   device status to 1, 2 or 3 and SavedGamesTask to 3 while checking. */
void SavedGamesCheckDevice(uint32_t device_index)
{
	uint32_t buffer_size = 0, device_index_2 = 0, device_record = 0, device_record_2 = 0, device_saved_games = 0, device_saved_games_2 = 0, free_space = 0, present = 0, ready = 0;

	device_index_2 = device_index;
	SavedGamesTask = 3u;
	present = StorageDeviceGetPresent(device_index_2);
	if (present == 0u)
	{
		device_record = device_index_2 * 0x370Cu + StorageDeviceSavedGames;
		DeviceSavedGames_count(device_record) = -1;
		DeviceSavedGames_status(device_record) = 1;
		SavedGamesTask = 0u;
		return;
	}
	device_record_2 = device_index_2 * 0x370Cu;
	MEM32(device_record_2 + StorageDeviceSavedGames + 0x3704u) = 0u;
	ready = StorageDeviceIsReady(device_index_2);
	if (ready == 0u)
	{
		device_saved_games = StorageDeviceSavedGames;
		MEM32(device_record_2 + device_saved_games + 0x3700u) = 0xFFFFFFFFu;
		MEM32(device_record_2 + device_saved_games + 0x3704u) = 2u;
		SavedGamesTask = 0u;
		return;
	}
	StorageDeviceScanSaveGames(device_index_2);
	free_space = StorageDeviceGetFreeSpace(device_index_2);
	device_saved_games_2 = StorageDeviceSavedGames;
	MEM32(device_record_2 + device_saved_games_2 + 0x3708u) = free_space;
	device_record_2 += device_saved_games_2;
	buffer_size = StorageDeviceGetReadBufferSize(device_index_2);
	if (buffer_size + 0x2E4u <= MEM32(device_record_2 + 0x3708u))
		return;
	MEM32(device_record_2 + 0x3704u) = 3u;
}

/* Clears the saved-game entry for a device in StorageDeviceSavedGames and sets its status field to 1. */
void SavedGamesClearDevice(uint32_t device_index)
{
	uint32_t device_record = 0;

	device_record = device_index * 0x370Cu + StorageDeviceSavedGames;
	x86_rep_stos32(device_record, 0u, 0xDC0u);
	DeviceSavedGames_count(device_record) = -1;
	DeviceSavedGames_status(device_record) = 1;
}

typedef volatile struct
{
	uint8_t gap_0[128];
	uint32_t at_80;
	uint8_t gap_84[8];
	uint32_t at_8C[2];
} SavedGamesFillDeviceEntry_Locals;

/* sets SavedGamesScanLeft to 0, queries the storage device with StorageDeviceGetPresent and
   StorageDeviceIsReady, fills the StorageDeviceSavedGames entry for device edi with status and copied
   name/data via StorageDeviceCopyFileEntry, crt_strncpy and StorageDeviceReadSaveGame, and returns 1 if
   SavedGamesScanLeft is positive. */
uint32_t SavedGamesFillDeviceEntry(uint32_t device_index)
{
	SavedGamesFillDeviceEntry_Locals *local = NULL;
	uint32_t buffer_size = 0, device_offset = 0, device_record = 0, device_saved_games = 0, frame = 0, present = 0, ready = 0, saved_games_scan_left = 0;
	uint32_t t1 = 0, t2 = 0;

	g_esp = g_esp - 0x98u;
	frame = g_esp;
	local = (SavedGamesFillDeviceEntry_Locals *)XBOX_PTR(frame);
	SavedGamesScanLeft = 0u;
	present = StorageDeviceGetPresent(device_index);
	if (present == 0u)
	{
		device_saved_games = StorageDeviceSavedGames;
		device_offset = device_index * 0x370Cu;
		MEM32(device_offset + device_saved_games + 0x3700u) = 0xFFFFFFFFu;
		MEM32(device_offset + device_saved_games + 0x3704u) = 1u;
	}
	else
	{
		ready = StorageDeviceIsReady(device_index);
		device_offset = device_index * 0x370Cu;
		t1 = ready;
		device_saved_games = StorageDeviceSavedGames;
		if (t1 == 0u)
		{
			MEM32(device_offset + device_saved_games + 0x3700u) = 0xFFFFFFFFu;
			MEM32(device_offset + device_saved_games + 0x3704u) = 2u;
		}
		else
		{
			t2 = SavedGamesScanLeft;
			MEM32(device_offset + device_saved_games + 0x3704u) = 0u;
			if (t2 == 0x10u)
				MEM32(device_offset + device_saved_games + 0x3704u) = 3u;
			device_record = device_offset + device_saved_games;
			buffer_size = StorageDeviceGetReadBufferSize(device_index);
			if ((uint32_t)DeviceSavedGames_free_space(device_record) < buffer_size + 0x2E4u)
				DeviceSavedGames_status(device_record) = 3;
			saved_games_scan_left = StorageDeviceGetFileCount(device_index);
			SavedGamesScanLeft = saved_games_scan_left;
			MEM32(device_offset + StorageDeviceSavedGames + 0x3700u) = 0u;
		}
	}
	if (SavedGamesScanLeft <= 0)
	{
		g_esp = g_esp + 0x98u;
		return 0u;
	}
	StorageDeviceCopyFileEntry(device_index, 0u, frame);
	x86_call(crt_strncpy, 0x0002E975u, 3, device_offset + StorageDeviceSavedGames, frame, 0x80u);
	device_saved_games = StorageDeviceSavedGames;
	MEM8(SavedGameSlot_data_size_VA(device_saved_games + device_offset)) = 0u;
	MEM32(SavedGameSlot_data_size_VA(device_saved_games + device_offset) + 0x2u) = local->at_8C[0];
	MEM32(SavedGameSlot_unused_after_data_size_VA(device_saved_games + device_offset) + 0x2u) = local->at_8C[1];
	x86_call(StorageDeviceReadSaveGame_port, 0x0002E9B6u, 4, device_index, 0u, device_offset + device_saved_games + 0x8Cu, local->at_80);
	g_esp = g_esp + 0x98u;
	return 1u;
}

typedef volatile struct
{
	uint8_t gap_0[128];
	uint32_t at_80;
	uint8_t gap_84[8];
	uint32_t at_8C[2];
} SavedGamesReadDeviceGame_Locals;

/* uses the index in StorageDeviceSavedGames[ebx]+0x3700, calls StorageDeviceCopyFileEntry, crt_strncpy
   and StorageDeviceReadSaveGame to copy the saved game name and data into the device's game slot, and
   returns 1 unless SavedGamesScanLeft is non-positive. */
uint32_t SavedGamesReadDeviceGame(uint32_t device_index)
{
	SavedGamesReadDeviceGame_Locals *local = NULL;
	uint32_t device_saved_games = 0, frame = 0, game_index = 0, slot_offset = 0;

	g_esp = g_esp - 0x98u;
	frame = g_esp;
	local = (SavedGamesReadDeviceGame_Locals *)XBOX_PTR(frame);
	slot_offset = device_index * 0x370Cu;
	game_index = MEM32(slot_offset + StorageDeviceSavedGames + 0x3700u);
	if (SavedGamesScanLeft <= 0)
	{
		g_esp = g_esp + 0x98u;
		return 0u;
	}
	StorageDeviceCopyFileEntry(device_index, game_index, frame);
	slot_offset += game_index * 0x370u;
	x86_call(crt_strncpy, 0x0002EA2Fu, 3, slot_offset + StorageDeviceSavedGames, frame, 0x80u);
	device_saved_games = StorageDeviceSavedGames;
	MEM8(SavedGameSlot_data_size_VA(device_saved_games + slot_offset)) = 0u;
	MEM32(SavedGameSlot_data_size_VA(device_saved_games + slot_offset) + 0x2u) = local->at_8C[0];
	MEM32(SavedGameSlot_unused_after_data_size_VA(device_saved_games + slot_offset) + 0x2u) = local->at_8C[1];
	x86_call(StorageDeviceReadSaveGame_port, 0x0002EA6Fu, 4, device_index, game_index, slot_offset + device_saved_games + 0x8Cu, local->at_80);
	g_esp = g_esp + 0x98u;
	return 1u;
}

/* One step of the saved games' work (SavedGamesTask): takes the next storage event (StorageEventTake)
   and scans, reads, creates or clears the device's games; hands back 0 to go on or the number of the
   message to show (8 to 0xC). Every 6th call it asks the memory units for changes. */
uint32_t SavedGamesTaskUpdate(void)
{
	uint8_t character = 0;
	uint32_t answer = 0, device_index = 0, device_saved_games = 0, ebx = 0, game_count = 0, game_count_ptr = 0, game_offset = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, name_dest = 0, saved_games_event = 0, saved_games_scan_device = 0, string_table = 0, string_table_2 = 0, task_case = 0, task_ticks = 0, text = 0;
	uint32_t device_3 = 0;
	uint32_t t1 = 0;
	double seconds = 0;

	string_table = StringTableGet();
	string_table_2 = string_table;
	task_ticks = SavedGamesTaskTicks;
	if ((int32_t)task_ticks >= 5)
	{
		ebx = 0u;
		SavedGamesTaskTicks = 0u;
		MemoryUnitUpdateDeviceChanges();
	}
	else
	{
		SavedGamesTaskTicks = task_ticks + 1u;
		ebx = 0u;
	}
	saved_games_event = StorageEventTake(SavedGamesEventResult_VA, SavedGamesEventDevice_VA);
	SavedGamesEvent = saved_games_event;
	if (saved_games_event > 0xEu)
	{
		if ((uint32_t)SavedGamesTask != ebx && MEMD(SavedGamesTaskStartTime_VA) > 0.0)
		{
			PerformanceCounterGetSeconds(&ignored_3, &ignored_2, &seconds);
			if (x87_round(MEMD(SavedGamesTaskStartTime_VA) + 30.0) < seconds)
			{
				MEM32(SavedGamesTaskStartTime_VA) = 0u;
				MEM32(SavedGamesTaskStartTime_VA + 0x4u) = 0xBFF00000u;
				SavedGamesTask = ebx;
			}
		}
		return SavedGamesTask;
	}
	switch (saved_games_event)
	{
	case 0:
	case 3:
		t1 = SavedGamesTask;
		SavedGamesEventSeen = 1u;
		if (t1 != 2u)
		{
			if ((uint32_t)SavedGamesTask != ebx && MEMD(SavedGamesTaskStartTime_VA) > 0.0)
			{
				PerformanceCounterGetSeconds(&ignored_3, &ignored_2, &seconds);
				if (x87_round(MEMD(SavedGamesTaskStartTime_VA) + 30.0) < seconds)
				{
					MEM32(SavedGamesTaskStartTime_VA) = 0u;
					MEM32(SavedGamesTaskStartTime_VA + 0x4u) = 0xBFF00000u;
					SavedGamesTask = ebx;
				}
			}
			return SavedGamesTask;
		}
		answer = SavedGamesScanFirstDevice();
		if (answer != 0u)
		{
			if ((uint32_t)SavedGamesTask != ebx && MEMD(SavedGamesTaskStartTime_VA) > 0.0)
			{
				PerformanceCounterGetSeconds(&ignored_3, &ignored_2, &seconds);
				if (x87_round(MEMD(SavedGamesTaskStartTime_VA) + 30.0) < seconds)
				{
					MEM32(SavedGamesTaskStartTime_VA) = 0u;
					MEM32(SavedGamesTaskStartTime_VA + 0x4u) = 0xBFF00000u;
					SavedGamesTask = ebx;
				}
			}
			return SavedGamesTask;
		}
		MEM32(SavedGamesTaskStartTime_VA) = 0u;
		MEM32(SavedGamesTaskStartTime_VA + 0x4u) = 0xBFF00000u;
		SavedGamesTask = ebx;
		return SavedGamesTask;
	case 11:
		device_index = SavedGamesEventDevice;
		SavedGamesEventSeen = ebx;
		SavedGamesCheckDevice(device_index);
		if ((uint32_t)SavedGamesTask != ebx && MEMD(SavedGamesTaskStartTime_VA) > 0.0)
		{
			PerformanceCounterGetSeconds(&ignored_3, &ignored_2, &seconds);
			if (x87_round(MEMD(SavedGamesTaskStartTime_VA) + 30.0) < seconds)
			{
				MEM32(SavedGamesTaskStartTime_VA) = 0u;
				MEM32(SavedGamesTaskStartTime_VA + 0x4u) = 0xBFF00000u;
				SavedGamesTask = ebx;
			}
		}
		return SavedGamesTask;
	case 12:
		SavedGamesClearDevice(SavedGamesEventDevice);
		if ((uint32_t)SavedGamesTask != ebx && MEMD(SavedGamesTaskStartTime_VA) > 0.0)
		{
			PerformanceCounterGetSeconds(&ignored_3, &ignored_2, &seconds);
			if (x87_round(MEMD(SavedGamesTaskStartTime_VA) + 30.0) < seconds)
			{
				MEM32(SavedGamesTaskStartTime_VA) = 0u;
				MEM32(SavedGamesTaskStartTime_VA + 0x4u) = 0xBFF00000u;
				SavedGamesTask = ebx;
			}
		}
		return SavedGamesTask;
	case 5:
		answer = SavedGamesFillDeviceEntry(SavedGamesEventDevice);
		if (answer != 0u)
		{
			if ((uint32_t)SavedGamesTask != ebx && MEMD(SavedGamesTaskStartTime_VA) > 0.0)
			{
				PerformanceCounterGetSeconds(&ignored_3, &ignored_2, &seconds);
				if (x87_round(MEMD(SavedGamesTaskStartTime_VA) + 30.0) < seconds)
				{
					MEM32(SavedGamesTaskStartTime_VA) = 0u;
					MEM32(SavedGamesTaskStartTime_VA + 0x4u) = 0xBFF00000u;
					SavedGamesTask = ebx;
				}
			}
			return SavedGamesTask;
		}
		if ((uint32_t)SavedGamesTask != 2u)
		{
			SavedGamesTask = ebx;
			return SavedGamesTask;
		}
		saved_games_scan_device = SavedGamesScanDevice + 1u;
		SavedGamesScanDevicesLeft = SavedGamesScanDevicesLeft - 1u;
		SavedGamesScanDevice = saved_games_scan_device;
		answer = SavedGamesScanNextDevice();
		if (answer == 0u)
		{
			SavedGamesTask = ebx;
			return ebx;
		}
		if ((uint32_t)SavedGamesTask != ebx && MEMD(SavedGamesTaskStartTime_VA) > 0.0)
		{
			PerformanceCounterGetSeconds(&ignored_3, &ignored_2, &seconds);
			if (x87_round(MEMD(SavedGamesTaskStartTime_VA) + 30.0) < seconds)
			{
				MEM32(SavedGamesTaskStartTime_VA) = 0u;
				MEM32(SavedGamesTaskStartTime_VA + 0x4u) = 0xBFF00000u;
				SavedGamesTask = ebx;
			}
		}
		return SavedGamesTask;
	case 6:
		if ((int32_t)ebx < SavedGamesScanLeft)
		{
			game_count_ptr = SavedGamesEventDevice * 0x370Cu + StorageDeviceSavedGames + 0x3700u;
			MEM32(game_count_ptr) = MEM32(game_count_ptr) + 1u;
			SavedGamesScanLeft = SavedGamesScanLeft - 1u;
		}
		answer = SavedGamesReadDeviceGame(SavedGamesEventDevice);
		if (answer == 0u)
		{
			if ((uint32_t)SavedGamesTask != 2u)
			{
				SavedGamesTask = 0u;
				return SavedGamesTask;
			}
			saved_games_scan_device = SavedGamesScanDevice + 1u;
			SavedGamesScanDevicesLeft = SavedGamesScanDevicesLeft - 1u;
			SavedGamesScanDevice = saved_games_scan_device;
			answer = SavedGamesScanNextDevice();
			if (answer == 0u)
			{
				SavedGamesTask = 0u;
				return SavedGamesTask;
			}
		}
		ebx = 0u;
		if ((uint32_t)SavedGamesTask != ebx && MEMD(SavedGamesTaskStartTime_VA) > 0.0)
		{
			PerformanceCounterGetSeconds(&ignored_3, &ignored_2, &seconds);
			if (x87_round(MEMD(SavedGamesTaskStartTime_VA) + 30.0) < seconds)
			{
				MEM32(SavedGamesTaskStartTime_VA) = 0u;
				MEM32(SavedGamesTaskStartTime_VA + 0x4u) = 0xBFF00000u;
				SavedGamesTask = ebx;
			}
		}
		return SavedGamesTask;
	case 14:
		game_count = MEM32(SavedGamesEventDevice * 0x370Cu + StorageDeviceSavedGames + 0x3700u);
		vcStringManagerGetText(string_table_2, 0x7EFu, &text, &ignored, &ignored_2);
		device_saved_games = StorageDeviceSavedGames;
		game_offset = game_count * 0x370u;
		name_dest = SavedGamesEventDevice * 0x370Cu + game_offset + device_saved_games + 0x94u;
		do
		{
			character = MEM8(text);
			MEM8(name_dest) = character;
			name_dest++;
			text++;
		} while (character != ebx);
		SavedGame_last_level(SavedGameSlot_record_VA(device_saved_games + SavedGamesEventDevice * 0x370Cu + game_offset)) = -1;
		if ((int32_t)ebx < SavedGamesScanLeft)
		{
			game_count_ptr = SavedGamesEventDevice * 0x370Cu + device_saved_games + 0x3700u;
			MEM32(game_count_ptr) = MEM32(game_count_ptr) + 1u;
			SavedGamesScanLeft = SavedGamesScanLeft - 1u;
		}
		answer = SavedGamesReadDeviceGame(SavedGamesEventDevice);
		if (answer != 0u)
		{
			ebx = 0u;
			if ((uint32_t)SavedGamesTask != ebx && MEMD(SavedGamesTaskStartTime_VA) > 0.0)
			{
				PerformanceCounterGetSeconds(&ignored_3, &ignored_2, &seconds);
				if (x87_round(MEMD(SavedGamesTaskStartTime_VA) + 30.0) < seconds)
				{
					MEM32(SavedGamesTaskStartTime_VA) = 0u;
					MEM32(SavedGamesTaskStartTime_VA + 0x4u) = 0xBFF00000u;
					SavedGamesTask = ebx;
				}
			}
			return SavedGamesTask;
		}
		if ((uint32_t)SavedGamesTask != 2u)
		{
			SavedGamesTask = 0u;
			return SavedGamesTask;
		}
		saved_games_scan_device = SavedGamesScanDevice + 1u;
		SavedGamesScanDevicesLeft = SavedGamesScanDevicesLeft - 1u;
		SavedGamesScanDevice = saved_games_scan_device;
		answer = SavedGamesScanNextDevice();
		if (answer == 0u)
		{
			SavedGamesTask = 0u;
			return SavedGamesTask;
		}
		ebx = 0u;
		if ((uint32_t)SavedGamesTask != ebx && MEMD(SavedGamesTaskStartTime_VA) > 0.0)
		{
			PerformanceCounterGetSeconds(&ignored_3, &ignored_2, &seconds);
			if (x87_round(MEMD(SavedGamesTaskStartTime_VA) + 30.0) < seconds)
			{
				MEM32(SavedGamesTaskStartTime_VA) = 0u;
				MEM32(SavedGamesTaskStartTime_VA + 0x4u) = 0xBFF00000u;
				SavedGamesTask = ebx;
			}
		}
		return SavedGamesTask;
	case 7:
		device_3 = SavedGamesEventDevice;
		StorageDeviceScanSaveGames(device_3);
		SavedGamesCheckDevice(SavedGamesEventDevice);
		if ((uint32_t)SavedGamesTask != ebx && MEMD(SavedGamesTaskStartTime_VA) > 0.0)
		{
			PerformanceCounterGetSeconds(&ignored_3, &ignored_2, &seconds);
			if (x87_round(MEMD(SavedGamesTaskStartTime_VA) + 30.0) < seconds)
			{
				MEM32(SavedGamesTaskStartTime_VA) = 0u;
				MEM32(SavedGamesTaskStartTime_VA + 0x4u) = 0xBFF00000u;
				SavedGamesTask = ebx;
			}
		}
		return SavedGamesTask;
	case 8:
		if ((uint32_t)SavedGamesTask == 4u)
		{
			StorageDeviceCreateSaveGame(ebx, SavedGamesEventDevice, 0xFFFFFFFFu);
			if ((uint32_t)SavedGamesTask != ebx && MEMD(SavedGamesTaskStartTime_VA) > 0.0)
			{
				PerformanceCounterGetSeconds(&ignored_3, &ignored_2, &seconds);
				if (x87_round(MEMD(SavedGamesTaskStartTime_VA) + 30.0) < seconds)
				{
					MEM32(SavedGamesTaskStartTime_VA) = 0u;
					MEM32(SavedGamesTaskStartTime_VA + 0x4u) = 0xBFF00000u;
					SavedGamesTask = ebx;
				}
			}
			return SavedGamesTask;
		}
		device_3 = SavedGamesEventDevice;
		StorageDeviceScanSaveGames(device_3);
		SavedGamesCheckDevice(SavedGamesEventDevice);
		if ((uint32_t)SavedGamesTask != ebx && MEMD(SavedGamesTaskStartTime_VA) > 0.0)
		{
			PerformanceCounterGetSeconds(&ignored_3, &ignored_2, &seconds);
			if (x87_round(MEMD(SavedGamesTaskStartTime_VA) + 30.0) < seconds)
			{
				MEM32(SavedGamesTaskStartTime_VA) = 0u;
				MEM32(SavedGamesTaskStartTime_VA + 0x4u) = 0xBFF00000u;
				SavedGamesTask = ebx;
			}
		}
		return SavedGamesTask;
	case 13:
		SavedGamesClearDevice(SavedGamesEventDevice);
		SavedGamesTask = ebx;
		MEM32(SavedGamesTaskStartTime_VA) = 0u;
		MEM32(SavedGamesTaskStartTime_VA + 0x4u) = 0xBFF00000u;
		return 8u;
	case 1:
		task_case = SavedGamesTask - 1u;
		if (task_case > 5u)
		{
			MEM32(SavedGamesTaskStartTime_VA) = 0u;
			MEM32(SavedGamesTaskStartTime_VA + 0x4u) = 0xBFF00000u;
			SavedGamesTask = ebx;
			return SavedGamesTask;
		}
		switch (task_case)
		{
		case 0:
		case 1:
		case 2:
			SavedGamesTask = ebx;
			MEM32(SavedGamesTaskStartTime_VA) = 0u;
			MEM32(SavedGamesTaskStartTime_VA + 0x4u) = 0xBFF00000u;
			return 0xAu;
		case 4:
			SavedGamesTask = ebx;
			MEM32(SavedGamesTaskStartTime_VA) = 0u;
			MEM32(SavedGamesTaskStartTime_VA + 0x4u) = 0xBFF00000u;
			return 0xBu;
		case 5:
			SavedGamesTask = ebx;
			MEM32(SavedGamesTaskStartTime_VA) = 0u;
			MEM32(SavedGamesTaskStartTime_VA + 0x4u) = 0xBFF00000u;
			return 0xCu;
		case 3:
			SavedGamesTask = ebx;
			MEM32(SavedGamesTaskStartTime_VA) = 0u;
			MEM32(SavedGamesTaskStartTime_VA + 0x4u) = 0xBFF00000u;
			return 9u;
		}
		break;
	case 2:
	case 9:
	case 10:
		if ((uint32_t)SavedGamesTask != ebx && MEMD(SavedGamesTaskStartTime_VA) > 0.0)
		{
			PerformanceCounterGetSeconds(&ignored_3, &ignored_2, &seconds);
			if (x87_round(MEMD(SavedGamesTaskStartTime_VA) + 30.0) < seconds)
			{
				MEM32(SavedGamesTaskStartTime_VA) = 0u;
				MEM32(SavedGamesTaskStartTime_VA + 0x4u) = 0xBFF00000u;
				SavedGamesTask = ebx;
			}
		}
		return SavedGamesTask;
	case 4:
		SavedGamesTask = ebx;
		return SavedGamesTask;
	}
	unreachable();
}

/* returns the status field at offset 0x3704 of the StorageDeviceSavedGames entry for device
   device_index. */
uint32_t SavedGamesGetDeviceStatus(uint32_t device_index)
{
	return MEM32(device_index * 0x370Cu + StorageDeviceSavedGames + 0x3704u);
}

/* How many saved games the device's list holds. */
uint32_t SavedGamesGetDeviceGameCount(uint32_t device_index)
{
	return MEM32(device_index * 0x370Cu + StorageDeviceSavedGames + 0x3700u);
}

/* The free space of a storage device's list. */
uint32_t SavedGamesGetDeviceFreeSpace(uint32_t device)
{
	return MEM32(device * 0x370Cu + StorageDeviceSavedGames + 0x3708u);
}

/* copies 0xDC dwords from the saved game entry at StorageDeviceSavedGames[device] + slot*0x370 into
   0x1EA288 and sets SavedGameDevice to device. */
void SavedGameLoad(uint32_t device, uint32_t slot)
{
	uint32_t device_2 = 0;

	device_2 = device;
	x86_rep_movs32(SavedGameLoadedFileName_VA, slot * 0x370u + (StorageDeviceSavedGames + device_2 * 0x370Cu), 0xDCu);
	SavedGameDevice = device_2;
}

/* returns the pointer to the saved game entry at StorageDeviceSavedGames[device] + slot*0x370. */
uint32_t SavedGameGetEntry(uint32_t device, uint32_t slot)
{
	return slot * 0x370u + (StorageDeviceSavedGames + device * 0x370Cu);
}

/* returns the constant address 0x1EA31C, the buffer that SavedGameSetName copies a saved game name into. */
uint32_t SavedGameGetNameBuffer(void)
{
	return SavedGameName_VA;
}

/* copies the NUL-terminated string at name into the saved game name buffer at 0x1EA31C and returns the
   address after the copied terminator. */
void SavedGameSetName(uint32_t name)
{
	uint8_t character = 0;
	uint32_t copy_offset = 0, name_ptr = 0;

	name_ptr = name;
	copy_offset = SavedGameName_VA - name_ptr;
	do
	{
		character = MEM8(name_ptr);
		MEM8(copy_offset + name_ptr) = character;
		name_ptr++;
	} while (character != 0u);
}

/* Sets the saved game's finished flag of a level to a value (CompleteObjectiveAction's end of a level
   passes 1) and remembers the level as the last one marked. */
void SavedGameSetLevelFinished(uint32_t level, uint32_t finished)
{
	uint32_t level_2 = 0;

	level_2 = level;
	SavedGameFinished(level_2) = finished;
	SavedGameLastLevel = level_2;
}

/* Applies the loaded save block at 0x1EA288 by setting every level's finished flag with
   LevelSetFinished, calling LevelUnlock for finished campaign levels 0x3B-0x49, restoring the
   vibration/award/difficulty settings, and only applying the later settings when the progress counter at
   0x1EA33C reaches the required value. */
void SavedGameDataApply(void)
{
	uint32_t controls_invert_sniper = 0, esi = 0, save_game_finished_index = 0, stat_offset = 0, subtitles_on = 0, version = 0;

	save_game_finished_index = 0u;
	do
	{
		LevelSetFinished(save_game_finished_index, SavedGameFinished(save_game_finished_index));
		if ((int32_t)save_game_finished_index >= 0x3B && (int32_t)save_game_finished_index <= 0x49 && (uint32_t)SavedGameFinished(save_game_finished_index) != 0u)
			LevelUnlock(save_game_finished_index);
		save_game_finished_index++;
	} while ((int32_t)save_game_finished_index < 0x4B);
	stat_offset = 0u;
	do
	{
		StatsSetValue(MEM32(stat_offset + SavedStatIds_VA), 0u, MEM32(stat_offset + SavedGameStats_VA));
		stat_offset += 4u;
	} while ((int32_t)stat_offset < 0x74);
	version = SavedGameVersion;
	esi = 1u;
	if ((int32_t)version < 1)
		return;
	VibrationOn = SavedGameVibration;
	PaintDesignsEarned(1) = esi;
	PaintDesignsEarned(2) = esi;
	PaintDesignsEarned(0) = esi;
	if ((int32_t)version < 4)
		return;
	GameSettingsSetMusicVolume(SavedGameMusicVolume);
	GameSettingsSetSoundVolume(SavedGameSoundVolume);
	GameSettingsSetVibrationKept(VibrationOn);
	subtitles_on = SavedGameSubtitles;
	Difficulty = SavedGameDifficulty;
	version = SavedGameVersion;
	SubtitlesOn = subtitles_on;
	if ((int32_t)version < 5)
		SubtitlesOn = esi;
	if ((int32_t)version < 6)
		Cheats = 0u;
	if ((int32_t)version < 7)
	{
		ControlsInvertFlight = 0u;
		ControlsInvertSniper = 0u;
		return;
	}
	controls_invert_sniper = SavedGameInvertSniper;
	ControlsInvertFlight = SavedGameInvertFlight;
	ControlsInvertSniper = controls_invert_sniper;
}

/* Captures the current game state into the save block after calling StatsSlotValuesRestoreOrAllocate,
   storing VibrationOn, the values returned by GameSettingsGetMusicVolume and GameSettingsGetSoundVolume,
   Difficulty, and the settings at 0x1B7710, 0x1BC49C and 0x1BC4A0. */
void SavedGameDataCapture(void)
{
	uint32_t saved_game_difficulty = 0, saved_game_invert_flight = 0, saved_game_invert_sniper = 0, saved_game_music_volume = 0, saved_game_sound_volume = 0, saved_game_subtitles = 0;

	StatsSlotValuesRestoreOrAllocate(1u);
	SavedGameVibration = VibrationOn;
	saved_game_music_volume = GameSettingsGetMusicVolume();
	SavedGameMusicVolume = saved_game_music_volume;
	saved_game_sound_volume = GameSettingsGetSoundVolume();
	saved_game_subtitles = SubtitlesOn;
	saved_game_difficulty = Difficulty;
	SavedGameSoundVolume = saved_game_sound_volume;
	saved_game_invert_flight = ControlsInvertFlight;
	SavedGameSubtitles = saved_game_subtitles;
	saved_game_invert_sniper = ControlsInvertSniper;
	SavedGameDifficulty = saved_game_difficulty;
	SavedGameInvertFlight = saved_game_invert_flight;
	SavedGameInvertSniper = saved_game_invert_sniper;
}

/* Marks a paint design earned (PaintDesignsEarned). */
void PaintDesignEarn(uint32_t design)
{
	uint32_t design_2 = 0;

	design_2 = design;
	if ((int32_t)design_2 >= 0 && (int32_t)design_2 < 0xB)
		PaintDesignsEarned(design_2) = 1u;
}

/* Whether a paint design is earned (PaintDesignsEarned); 0 for a number out of 0 to 10. */
uint32_t PaintDesignIsEarned(uint32_t design)
{
	uint32_t design_2 = 0;

	design_2 = design;
	if ((int32_t)design_2 < 0 || (int32_t)design_2 >= 0xB)
		return 0u;
	return PaintDesignsEarned(design_2);
}

/* An award's rank in AwardRanks, 0 for one not won up to 3, and 0 for a number out of 0 to 18; 3 for
   every one under WHERESMAX's cheat (Cheats' 0x2000). */
uint32_t AwardRank(uint32_t award)
{
	uint32_t award_rank_index = 0, eax = 0;

	eax = Cheats;
	if (((eax >> 8) & 0x20u) != 0u)
	{
		eax = (eax & ~0xFFFFu) | 3u;
		return eax;
	}
	award_rank_index = award;
	if ((int32_t)award_rank_index < 0 || (int32_t)award_rank_index >= 0x13)
	{
		award_rank_index &= ~0xFFFFu;
		return award_rank_index;
	}
	eax = (award_rank_index & ~0xFFFFu) | (uint16_t)AwardRanks(award_rank_index);
	return eax;
}

/* Increments AwardRanks for the given award slot when its value is below 3 and returns 1, otherwise
   returns 0. */
uint32_t AwardRankIncrement(uint32_t award)
{
	uint16_t rank = 0;
	uint32_t award_2 = 0;

	award_2 = award;
	if ((int32_t)award_2 >= 0 && (int32_t)award_2 < 0x13)
	{
		rank = (uint16_t)AwardRanks(award_2);
		if (rank != 3u)
		{
			AwardRanks(award_2) = rank + 1u;
			return 1u;
		}
	}
	return 0u;
}

/* After a won mission keeps in SavedGameVeritechUsed the veritech choice it was won with: the first one,
   or 0 once a later one differs. */
void SavedGameRecordVeritechUsed(uint32_t unlock)
{
	uint16_t recorded_veritech = 0;
	uint32_t unlock_2 = 0;

	recorded_veritech = (uint16_t)SavedGameVeritechUsed;
	unlock_2 = unlock;
	if (recorded_veritech != 0xFFFFu)
	{
		SavedGameVeritechUsed = 0u;
		if ((uint32_t)(int16_t)recorded_veritech == unlock_2)
			SavedGameVeritechUsed = unlock_2;
		return;
	}
	SavedGameVeritechUsed = unlock_2;
}

/* Promotes the pilot: keeps the rank given when it is above the one saved and hands back 1, else 0
   (AwardCheckUnlocks, 1 to 5 after five missions). */
uint32_t PilotRankRaise(uint16_t value)
{
	uint16_t saved_game_pilot_rank = 0;

	saved_game_pilot_rank = (uint16_t)value;
	if ((int16_t)saved_game_pilot_rank <= SavedGamePilotRank)
		return 0u;
	SavedGamePilotRank = saved_game_pilot_rank;
	return 1u;
}

/* The pilot's rank in the saved game, 0 to 5. */
uint32_t PilotRankGet(uint32_t pilot_rank)
{
	pilot_rank = (pilot_rank & ~0xFFFFu) | (uint16_t)SavedGamePilotRank;
	return pilot_rank;
}

/* Whether every bit of a mask is on in Cheats. */
uint32_t CheatIsOn(uint32_t mask)
{
	uint32_t carry = 0;
	uint32_t is_on = 0;

	is_on = (Cheats & mask) - mask;
	carry = is_on != 0u;
	is_on = 0u - is_on;
	is_on = is_on - is_on - carry + 1u;
	return is_on;
}

/* Turns a mask's bits on in Cheats. */
uint32_t CheatSet(uint32_t mask)
{
	uint32_t mask_2 = 0;

	mask_2 = mask;
	Cheats = Cheats | mask_2;
	return mask_2;
}

/* Turns every cheat off. */
void CheatsClear(void)
{
	Cheats = 0u;
}

/* Copies Cheats to CheatsKept. */
uint32_t CheatsKeep(void)
{
	uint32_t cheats_kept = 0;

	cheats_kept = Cheats;
	CheatsKept = cheats_kept;
	return cheats_kept;
}

/* Copies CheatsKept back to Cheats. */
uint32_t CheatsRestore(void)
{
	uint32_t cheats = 0;

	cheats = CheatsKept;
	Cheats = cheats;
	return cheats;
}

/* Lists a device's saved games again: empties the slots, updates the storage devices
   (MemoryUnitUpdateDeviceChanges), takes the storage events that are waiting for up to the time at
   0x18F950, then checks the device (SavedGamesCheckDevice). */
void SavedGamesRescan(uint32_t device_index)
{
	uint32_t frame = 0, ignored = 0, ignored_2 = 0, storage_event = 0;
	uint32_t device_index_3 = 0;
	double saved_games_task_start_time = 0, seconds = 0;

	g_esp = g_esp - 8u;
	frame = g_esp;
	device_index_3 = device_index;
	SavedGamesResetSlots();
	MemoryUnitUpdateDeviceChanges();
	PerformanceCounterGetSeconds(&ignored, &ignored_2, &saved_games_task_start_time);
	MEMD(SavedGamesTaskStartTime_VA) = saved_games_task_start_time;
	storage_event = StorageEventTake(frame + 4u, frame);
	if (storage_event != 0u)
	{
		do
		{
			PerformanceCounterGetSeconds(&ignored, &ignored_2, &seconds);
			if (x87_round(MEMD(SavedGamesTaskStartTime_VA) + 30.0) < seconds)
				break;
			storage_event = StorageEventTake(frame + 4u, frame);
		} while (storage_event != 0u);
	}
	MEM32(SavedGamesTaskStartTime_VA) = 0u;
	MEM32(SavedGamesTaskStartTime_VA + 0x4u) = 0xBFF00000u;
	SavedGamesCheckDevice(device_index_3);
	g_esp = g_esp + 8u;
}

/* Resets campaign progress by clearing the save block at 0x1EA288, marking level 0x3B finished through
   LevelSetFinished and LevelUnlock, setting the three PaintDesignsEarned entries to 1 and setting
   0x1EA5D8 to 0xFFFF. */
void CampaignProgressReset(void)
{
	x86_rep_stos32(SavedGameLoadedFileName_VA, 0u, 0xDCu);
	SavedGameFinished(59) = 1u;
	LevelSetFinished(0x3Bu, 1u);
	LevelUnlock(0x3Bu);
	PaintDesignsEarned(1) = 1u;
	PaintDesignsEarned(2) = 1u;
	PaintDesignsEarned(0) = 1u;
	SavedGameVeritechUsed = 0xFFFFu;
}

/* Allocates the saved-games buffer with crt_calloc, resets campaign progress through
   CampaignProgressReset, and copies the JACKText string into the state block at 0x1EA31C. */
uint32_t SavedGamesInit(uint32_t edx)
{
	uint8_t character = 0;
	uint32_t i = 0, storage_device_saved_games = 0, storage_device_saved_games_count = 0;

	storage_device_saved_games_count = StorageDeviceGetCount();
	StorageDeviceSavedGamesCount = storage_device_saved_games_count;
	g_edx = edx;
	x86_call(crt_calloc, 0x0002F4B5u, 2, storage_device_saved_games_count, 0x370Cu);
	storage_device_saved_games = g_eax;
	StorageDeviceSavedGames = storage_device_saved_games;
	if (storage_device_saved_games == 0u)
		return storage_device_saved_games;
	SavedGamesResetSlots();
	CampaignProgressReset();
	i = 0u;
	do
	{
		character = MEM8(i + JACKText_VA);
		MEM8(i + SavedGameName_VA) = character;
		i++;
	} while (character != 0u);
	i = 1u;
	return i;
}

/* A jump to SavedGamesTaskUpdate (0x2EA80); nothing calls it. */
uint32_t SavedGamesTaskUpdateThunk(void)
{
	return SavedGamesTaskUpdate();
}

/* Shows a message over the screen while the saved games' task runs: "Loading data. Please don't turn off
   your Xbox console." (0x4B7) for 0, "Checking data..." (0x7FE) otherwise; renders it twice, runs
   SavedGamesTaskUpdate until it is done and keeps the message up for a minimum time (sound still
   updating). */
void SavedGamesShowBusyMessage(uint32_t checking)
{
	uint32_t confirm_dialog_screen_handle = 0, confirm_dialog_screen_handle_3 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, message_number = 0, string_table = 0, string_table_2 = 0, text = 0;
	uint32_t number = 0, checking_2 = 0;
	uint64_t stack_C = 0, stack = 0;
	double ignored64 = 0, seconds = 0;

	checking_2 = checking;
	string_table = StringTableGet();
	string_table_2 = string_table;
	ignored64 = vcTextSetSize(0x41800000u);
	if (checking_2 == 0u)
		number = 0x4B7u;
	else
		number = 0x7FEu;
	vcStringManagerGetText(string_table_2, number, &text, &ignored_2, &ignored_3);
	confirm_dialog_screen_handle = ScreenCreateTextObjectFromEntity(0u, text, 4u, 0u);
	confirm_dialog_screen_handle_3 = confirm_dialog_screen_handle;
	GameFrameRender(0u, confirm_dialog_screen_handle_3);
	GameFrameRender(ignored_4, confirm_dialog_screen_handle_3);
	PerformanceCounterGetSeconds(&ignored, &ignored_3, &seconds);
	stack = double_to_bits(seconds);
	do
	{
		message_number = SavedGamesTaskUpdate();
	} while (message_number != 0u);
	if (confirm_dialog_screen_handle_3 != 0u)
	{
		stack = double_to_bits(x87_round(double_from_bits(stack) + 3.0));
		PerformanceCounterGetSeconds(&ignored, &ignored_3, &seconds);
		if (seconds < double_from_bits(stack))
		{
			do
			{
				PerformanceCounterGetSeconds(&ignored, &ignored_3, &seconds);
				stack_C = double_to_bits(seconds);
				SoundUpdate(&ignored, &ignored_3);
			} while (double_from_bits(stack_C) < double_from_bits(stack));
		}
	}
	GameObjectDestroy(confirm_dialog_screen_handle_3, &ignored, &ignored_2, &ignored_3);
}

/* Calls SavedGamesGetDeviceStatus(0) and, when it returns 1, calls ConfirmDialogScreenGetOpenHandle and
   ScreenSetModalResult with that handle and 1. */
uint32_t SavedGamesCheckDeviceAndContinue(void)
{
	uint32_t confirm_dialog_screen_handle = 0, eax = 0;
	uint32_t result = 0;

	SavedGamesTaskUpdate();
	eax = SavedGamesGetDeviceStatus(0u);
	if (eax == 1u)
	{
		result = eax;
		confirm_dialog_screen_handle = ConfirmDialogScreenGetOpenHandle();
		eax = ScreenSetModalResult(confirm_dialog_screen_handle, result);
	}
	return eax;
}

typedef volatile struct
{
	uint16_t at_0;
	uint8_t gap_2[9];
	uint8_t character;
} SavedGamesScreenUpdateDeviceLabel_Locals;

/* Writes the name of the screen's storage device (its drive letter's name, or the text of its number) in
   the screen's label, and the "unformatted" text when the device's status is 2. */
void SavedGamesScreenUpdateDeviceLabel(uint32_t screen, uint32_t force)
{
	SavedGamesScreenUpdateDeviceLabel_Locals *local = NULL;
	uint32_t zero = 0;
	uint8_t character = 0;
	uint32_t append_ptr = 0, clear_ptr = 0, dest_ptr = 0, device = 0, device_2 = 0, drive_name = 0, dword_count = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, length_scan = 0, load_game_screen = 0, load_game_screen_2 = 0, source_ptr = 0, source_start = 0, status = 0, string_table = 0, string_table_2 = 0, text_id = 0, text_id_2 = 0;
	uint32_t force_2 = 0, screen_2 = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 0x104u;
	frame = g_esp;
	local = (SavedGamesScreenUpdateDeviceLabel_Locals *)XBOX_PTR(frame);
	screen_2 = screen;
	force_2 = force;
	string_table = StringTableGet();
	load_game_screen = screen;
	string_table_2 = string_table;
	if (LoadGameScreen_device_label(load_game_screen) == 0u)
	{
		g_esp = g_esp + 0x104u;
		return;
	}
	local->at_0 = 0u;
	clear_ptr = frame + 2u;
	x86_rep_stos32(clear_ptr, 0u, 0x3Fu);
	device_2 = LoadGameScreen_device(load_game_screen);
	MEM16(clear_ptr + 0xFCu) = 0u;
	StorageDeviceGetDriveLetterName(device_2, frame);
	drive_name = frame;
	t1 = x86_repe_cmps8(drive_name, 0x1A3700u, 1u);
	zero = MEM8(drive_name + (t1 - 1u)) == MEM8(0x1A3700u + (t1 - 1u));
	load_game_screen_2 = screen_2;
	device = LoadGameScreen_device(load_game_screen_2);
	if (zero == 0u)
	{
		if (device != 0u)
		{
			length_scan = frame;
			source_start = length_scan + 1u;
			do
			{
				character = MEM8(length_scan);
				length_scan++;
			} while (character != 0u);
			if (length_scan - source_start > 0xBu)
			{
				local->character = character;
				vcStringManagerGetText(string_table_2, 0x4CBu, &length_scan, &ignored, &ignored_2);
				source_start = length_scan;
				do
				{
					character = MEM8(length_scan);
					length_scan++;
				} while (character != 0u);
				length_scan -= source_start;
				append_ptr = frame - 1u;
				do
				{
					character = MEM8(append_ptr + 1u);
					append_ptr++;
				} while (character != 0u);
				dword_count = length_scan >> 2;
				source_ptr = source_start;
				x86_rep_movs32(append_ptr, source_ptr, dword_count);
				x86_rep_movs8(append_ptr + dword_count * 4u, source_ptr + dword_count * 4u, length_scan & 3u);
				load_game_screen_2 = screen_2;
			}
		}
		else
		{
			vcStringManagerGetText(string_table_2, SavedGamesDeviceNameTexts(0), &length_scan, &ignored, &ignored_2);
			dest_ptr = frame;
			do
			{
				character = MEM8(length_scan);
				MEM8(dest_ptr) = character;
				dest_ptr++;
				length_scan++;
			} while (character != 0u);
		}
	}
	else if (device == 0u)
	{
		vcStringManagerGetText(string_table_2, SavedGamesDeviceNameTexts(0), &length_scan, &ignored, &ignored_2);
		dest_ptr = frame;
		do
		{
			character = MEM8(length_scan);
			MEM8(dest_ptr) = character;
			dest_ptr++;
			length_scan++;
		} while (character != 0u);
	}
	else
	{
		vcStringManagerGetText(string_table_2, 0x4CCu, &length_scan, &ignored, &ignored_2);
		dest_ptr = frame;
		do
		{
			character = MEM8(length_scan);
			MEM8(dest_ptr) = character;
			dest_ptr++;
			length_scan++;
		} while (character != 0u);
		vcStringManagerGetText(string_table_2, SavedGamesDeviceNameTexts((uint32_t)LoadGameScreen_device(load_game_screen_2)), &length_scan, &ignored, &ignored_2);
		source_start = length_scan;
		do
		{
			character = MEM8(length_scan);
			length_scan++;
		} while (character != 0u);
		length_scan -= source_start;
		append_ptr = frame - 1u;
		do
		{
			character = MEM8(append_ptr + 1u);
			append_ptr++;
		} while (character != 0u);
		dword_count = length_scan >> 2;
		source_ptr = source_start;
		x86_rep_movs32(append_ptr, source_ptr, dword_count);
		x86_rep_movs8(append_ptr + dword_count * 4u, source_ptr + dword_count * 4u, length_scan & 3u);
		load_game_screen_2 = screen_2;
	}
	text_id = TextLabelElementGetText(LoadGameScreen_device_label(load_game_screen_2));
	text_id_2 = text_id;
	TextLabelElementSetString(LoadGameScreen_device_label(load_game_screen_2), frame, 2u);
	if (force_2 != 0u)
		TextLabelElementSetString(LoadGameScreen_device_label(load_game_screen_2), frame, 2u);
	else
	{
		text_id = TextLabelElementGetText(LoadGameScreen_device_label(load_game_screen_2));
		if (text_id_2 != text_id)
		{
			TextLabelElementSetString(LoadGameScreen_device_label(load_game_screen_2), frame, 2u);
			status = SavedGamesGetDeviceStatus(LoadGameScreen_device(load_game_screen_2));
			if (status == 2u)
				TextLabelElementSetText(LoadGameScreen_name_label(load_game_screen_2), 0x4CEu, 0x10u, &ignored_3, &ignored);
			g_esp = g_esp + 0x104u;
			return;
		}
		ScreenElementRefreshTextLength(LoadGameScreen_device_label(load_game_screen_2), 0u);
	}
	status = SavedGamesGetDeviceStatus(LoadGameScreen_device(load_game_screen_2));
	if (status == 2u)
		TextLabelElementSetText(LoadGameScreen_name_label(load_game_screen_2), 0x4CEu, 0x10u, &ignored_3, &ignored);
	g_esp = g_esp + 0x104u;
}

typedef volatile struct
{
	uint32_t at_0[2];
} SavedGamesListRefresh_Locals;

/* Refreshes the saved games list UI by calling SavedGamesGetDeviceStatus and
   SavedGamesGetDeviceGameCount, filling entries via SavedGameGetEntry, formatting times with
   TimeFormat12HourString, and setting text with TextLabelElementSetText. */
void SavedGamesListRefresh(uint32_t *p_ebx, uint32_t *p_load_screen)
{
	SavedGamesListRefresh_Locals *local = NULL;
	uint32_t load_screen = *p_load_screen;
	uint32_t zero = 0;
	uint8_t character = 0, kind = 0;
	uint32_t confirm_label = 0, copy_offset = 0, ebx = 0, ecx = 0, entry_index = 0, frame = 0, game_count = 0, game_count_2 = 0, i = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, list = 0, load_game_screen_level_picture_index = 0, load_label = 0, name = 0, name_buffer = 0, name_source = 0, picture_level = 0, saved_game_slot = 0, saved_game_slot_2 = 0, selection = 0, status = 0, status_2 = 0, string_index = 0, string_table = 0;
	uint32_t string_table_2 = 0, game_count_3 = 0, saved_ebx = 0, text_number = 0, name_label = 0;

	g_esp = g_esp - 0x204u;
	frame = g_esp;
	local = (SavedGamesListRefresh_Locals *)XBOX_PTR(frame);
	local->at_0[1] = LoadGameScreen_selection(load_screen);
	local->at_0[0] = 0u;
	string_table = StringTableGet();
	string_table_2 = string_table;
	game_count = SavedGamesGetDeviceGameCount(LoadGameScreen_device(load_screen));
	game_count_2 = game_count;
	game_count_3 = game_count_2;
	status = SavedGamesGetDeviceStatus(LoadGameScreen_device(load_screen));
	status_2 = status;
	if ((int32_t)game_count_2 > 0)
	{
		SavedGamesScreenUpdateDeviceLabel(load_screen, 0u);
		confirm_label = LoadGameScreen_confirm_label(load_screen);
		if (confirm_label != 0u)
			ScreenElementSetVisible(confirm_label, 1u, &ignored, &ignored_2);
		load_label = LoadGameScreen_load_label(load_screen);
		if (load_label != 0u)
			ScreenElementSetVisible(load_label, 1u, &ignored, &ignored_2);
		i = 0u;
		if ((int32_t)game_count_2 > 0)
		{
			saved_ebx = *p_ebx;
			ebx = load_screen + 0x180u;
			do
			{
				if ((int32_t)i >= 0x20)
					break;
				saved_game_slot = SavedGameGetEntry(LoadGameScreen_device(load_screen), i);
				saved_game_slot_2 = saved_game_slot;
				name_source = saved_game_slot_2 + 0x94u;
				copy_offset = frame + 8u - name_source;
				do
				{
					character = MEM8(name_source);
					MEM8(copy_offset + name_source) = character;
					name_source++;
				} while (character != 0u);
				name_buffer = frame + 8u;
				TimeFormat12HourString(name_buffer, name_buffer, saved_game_slot_2 + 0x82u);
				entry_index = vcObjectCacheFindStringEntryIndex(string_table_2, frame + 8u);
				MEM32(frame + 0x84u + i * 4u) = entry_index;
				if (entry_index == 0xFFFFFFFFu)
				{
					name = vcGenerateUniqueRandomName(string_table_2);
					ObjectAddString(string_table_2, name, frame + 8u, &string_index, &ignored_2);
					MEM32(frame + 0x84u + i * 4u) = string_index;
				}
				load_game_screen_level_picture_index = SavedGame_last_level(SavedGameSlot_record_VA(saved_game_slot_2));
				ecx = 0u;
				if ((int32_t)load_game_screen_level_picture_index < 0)
				{
					MEM32(frame + 0x104u + i * 4u) = ecx;
					MEM32(frame + 0x184u + i * 4u) = ecx;
					MEM32(ebx) = 0xFFFFFFFFu;
				}
				else
				{
					MEM32(frame + 0x104u + i * 4u) = LoadGameScreenLevelPictures(load_game_screen_level_picture_index);
					MEM32(frame + 0x184u + i * 4u) = LoadGameScreenPictureFrameSprite_VA;
					MEM32(ebx) = SavedGame_last_level(SavedGameSlot_record_VA(saved_game_slot_2));
				}
				game_count = game_count_3;
				game_count_2 = game_count;
				i++;
				ebx += 4u;
			} while ((int32_t)i < (int32_t)game_count);
			*p_ebx = saved_ebx;
		}
		selection = MenuListScreenGetSelected(LoadGameScreen_list(load_screen));
		list = LoadGameScreen_list(load_screen);
		LoadGameScreen_selection(load_screen) = selection;
		MenuListScreenGetText(list, selection, frame, &ignored, &load_screen);
		TextLabelElementSetText(LoadGameScreen_name_label(load_screen), local->at_0[0], 0x10u, &ignored, &ignored_3);
		zero = local->at_0[1] - LoadGameScreen_selection(load_screen) == 0u;
		ScreenElementRefreshTextLength(LoadGameScreen_name_label(load_screen), zero == 0u);
		kind = 2u;
		MenuListScreenSetTexts(LoadGameScreen_list(load_screen), frame + 0x84u, game_count_2, kind, p_ebx, &game_count_2);
		MenuListScreenSetIcons(LoadGameScreen_list(load_screen), frame + 0x104u, game_count_2);
		MenuListScreenSetIconOverlays(LoadGameScreen_list(load_screen), frame + 0x184u, game_count_2);
		picture_level = LoadGameScreen_game_levels(load_screen)[(int32_t)((uint32_t)LoadGameScreen_selection(load_screen))];
		if (picture_level == 0xFFFFFFFFu)
		{
			LoadGameScreen_picture_shown(load_screen) = 0u;
			g_esp = g_esp + 0x204u;
			*p_load_screen = load_screen;
			return;
		}
		LevelPictureScreenSetLevel(LoadGameScreen_level_picture_handle(load_screen), picture_level);
		LoadGameScreen_picture_shown(load_screen) = 1u;
		g_esp = g_esp + 0x204u;
		*p_load_screen = load_screen;
		return;
	}
	MenuListScreenClear(LoadGameScreen_list(load_screen));
	confirm_label = LoadGameScreen_confirm_label(load_screen);
	if (confirm_label != 0u)
		ScreenElementSetVisible(confirm_label, 0u, &ignored, &ignored_2);
	load_label = LoadGameScreen_load_label(load_screen);
	if (load_label != 0u)
		ScreenElementSetVisible(load_label, 0u, &ignored, &ignored_2);
	if (status_2 == 2u)
	{
		TextLabelElementSetText(LoadGameScreen_name_label(load_screen), 0x4CEu, 0x10u, &ignored, &ignored_3);
		TextLabelElementSetText(LoadGameScreen_device_label(load_screen), 0x4CEu, status_2, &ignored, &ignored_3);
		ScreenElementRefreshTextLength(LoadGameScreen_name_label(load_screen), 0u);
		ScreenElementRefreshTextLength(LoadGameScreen_device_label(load_screen), 0u);
		g_esp = g_esp + 0x204u;
		return;
	}
	if (status_2 == 1u)
	{
		TextLabelElementSetText(LoadGameScreen_name_label(load_screen), 0x4D3u, 0x10u, &ignored, &ignored_3);
		TextLabelElementSetText(LoadGameScreen_device_label(load_screen), 0x4D3u, 2u, &ignored, &ignored_3);
		ScreenElementRefreshTextLength(LoadGameScreen_name_label(load_screen), 0u);
		ScreenElementRefreshTextLength(LoadGameScreen_device_label(load_screen), 0u);
		g_esp = g_esp + 0x204u;
		return;
	}
	if (status_2 != 3u)
	{
		if (status_2 != 0u)
		{
			ScreenElementRefreshTextLength(LoadGameScreen_name_label(load_screen), 0u);
			ScreenElementRefreshTextLength(LoadGameScreen_device_label(load_screen), 0u);
			g_esp = g_esp + 0x204u;
			return;
		}
		text_number = 0xFFFFFFFFu;
		name_label = LoadGameScreen_name_label(load_screen);
		TextLabelElementSetText(name_label, text_number, 0x10u, &ignored, &ignored_3);
		SavedGamesScreenUpdateDeviceLabel(load_screen, 0u);
		ScreenElementRefreshTextLength(LoadGameScreen_name_label(load_screen), 0u);
		ScreenElementRefreshTextLength(LoadGameScreen_device_label(load_screen), 0u);
		g_esp = g_esp + 0x204u;
		return;
	}
	text_number = 0x6D9u;
	name_label = LoadGameScreen_name_label(load_screen);
	TextLabelElementSetText(name_label, text_number, 0x10u, &ignored, &ignored_3);
	SavedGamesScreenUpdateDeviceLabel(load_screen, 0u);
	ScreenElementRefreshTextLength(LoadGameScreen_name_label(load_screen), 0u);
	ScreenElementRefreshTextLength(LoadGameScreen_device_label(load_screen), 0u);
	g_esp = g_esp + 0x204u;
}

/* Asks to delete the selected saved game (text 0x4BD with its name), shows the "deleting" text (0x7E3),
   deletes it with SavedGameDelete, waits for the job, and selects the one before in the refreshed list. */
void SavedGamesScreenDeleteSelected(uint32_t parent, uint32_t screen)
{
	uint32_t negative = 0, overflow = 0;
	uint32_t answer = 0, confirm_dialog_screen_handle = 0, confirm_dialog_screen_handle_3 = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, load_game_screen = 0, load_game_screen_handle = 0, message_buffer = 0, message_number = 0, new_selection = 0, object_handle = 0, selected = 0, string_table = 0, string_table_2 = 0, text = 0;
	uint32_t text_3 = 0, parent_2 = 0;
	uint64_t stack = 0, stack_11C = 0;
	double seconds = 0;

	g_esp = g_esp - 0x108u;
	frame = g_esp;
	parent_2 = parent;
	load_game_screen = screen;
	SavedGamesGetDeviceGameCount(LoadGameScreen_device(load_game_screen));
	string_table = StringTableGet();
	string_table_2 = string_table;
	SavedGamesGetDeviceStatus(LoadGameScreen_device(load_game_screen));
	selected = MenuListScreenGetSelected(LoadGameScreen_list(load_game_screen));
	MenuListScreenGetText(LoadGameScreen_list(load_game_screen), selected, frame, &text, &load_game_screen);
	text_3 = text;
	vcStringManagerGetText(string_table_2, 0x4BDu, &text, &ignored_2, &ignored_3);
	message_buffer = frame + 4u;
	g_edx = message_buffer;
	x86_call(crt_sprintf, 0x000BBC11u, 3, message_buffer, text, text_3);
	load_game_screen_handle = parent_2;
	ScreenCreateTextObject(load_game_screen_handle, frame + 4u, 6u, 0u, 0u, MEM32(load_game_screen + 0x18u), &answer, &message_buffer);
	if (answer == 2u)
	{
		g_esp = g_esp + 0x108u;
		return;
	}
	LevelMusicPause(message_buffer);
	string_table = StringTableGet();
	vcStringManagerGetText(string_table, 0x7E3u, &text, &ignored_2, &ignored_3);
	x86_call(crt_strncpy, 0x000BBC61u, 3, frame + 4u, text, 0x100u);
	confirm_dialog_screen_handle = ScreenCreateTextObjectFromEntity(load_game_screen_handle, frame + 4u, 4u, 0u);
	confirm_dialog_screen_handle_3 = confirm_dialog_screen_handle;
	PerformanceCounterGetSeconds(&ignored, &ignored_3, &seconds);
	stack_11C = double_to_bits(seconds);
	GameFrameRender(0u, confirm_dialog_screen_handle_3);
	GameFrameRender(ignored_4, confirm_dialog_screen_handle_3);
	SavedGameDelete(MEM32(load_game_screen + 0x124u), MEM32(load_game_screen + 0x128u));
	if (confirm_dialog_screen_handle_3 != 0u)
	{
		stack_11C = double_to_bits(x87_round(double_from_bits(stack_11C) + 3.0));
		PerformanceCounterGetSeconds(&ignored, &ignored_3, &seconds);
		if (seconds < double_from_bits(stack_11C))
		{
			do
			{
				PerformanceCounterGetSeconds(&ignored, &ignored_3, &seconds);
				stack = double_to_bits(seconds);
				SoundUpdate(&ignored, &ignored_3);
			} while (double_from_bits(stack) < double_from_bits(stack_11C));
		}
	}
	do
	{
		message_number = SavedGamesTaskUpdate();
		if (message_number == 0xCu)
		{
			GameObjectDestroy(confirm_dialog_screen_handle_3, &ignored, &ignored_2, &ignored_3);
			break;
		}
	} while (message_number != 0u && confirm_dialog_screen_handle_3 != 0u);
	LevelMusicResume();
	MenuListScreenClearChosen(MEM32(load_game_screen + 0x168u));
	overflow = 0u;
	new_selection = MEM32(load_game_screen + 0x128u) - 1u;
	negative = new_selection >> 31;
	new_selection &= (negative ^ overflow) - 1u;
	object_handle = MEM32(load_game_screen + 0x168u);
	MEM32(load_game_screen + 0x128u) = new_selection;
	MenuListScreenSetSelectedUnchecked(object_handle, new_selection, &ignored, &ignored_4, &ignored_5);
	SavedGamesListRefresh(&ignored_4, &load_game_screen);
	g_esp = g_esp + 0x108u;
}

/* Builds a saved game slot's localized description by copying string 0x4B0 when field 0x124 is zero,
   otherwise formatting string 0x4B6 with TextLabelElementGetText of field 0x170 via
   vcStringManagerGetText and crt_sprintf, then copying with crt_strncpy. */
uint32_t SavedGamesGetSlotDescription(uint32_t screen, uint32_t buffer, uint32_t size)
{
	uint32_t format = 0, frame = 0, ignored = 0, ignored_2 = 0, result_buffer = 0, save_game_screen = 0, string_table = 0, string_table_2 = 0, text = 0, text_id = 0;
	uint32_t buffer_3 = 0;

	g_esp = g_esp - 0x100u;
	frame = g_esp;
	buffer_3 = buffer;
	string_table = StringTableGet();
	save_game_screen = screen;
	string_table_2 = string_table;
	if ((uint32_t)SaveGameScreen_device(save_game_screen) == 0u)
	{
		vcStringManagerGetText(string_table_2, 0x4B0u, &text, &ignored, &ignored_2);
		result_buffer = buffer_3;
		x86_call(crt_strncpy, 0x000BE1C6u, 3, result_buffer, text, size);
		g_esp = g_esp + 0x100u;
		return result_buffer;
	}
	vcStringManagerGetText(string_table_2, 0x4B6u, &text, &ignored, &ignored_2);
	x86_call(crt_strncpy, 0x000BE16Eu, 3, frame, text, 0x100u);
	text_id = TextLabelElementGetText(SaveGameScreen_device_label(save_game_screen));
	vcStringManagerGetText(string_table_2, text_id, &text, &ignored, &ignored_2);
	result_buffer = buffer_3;
	format = frame;
	g_edx = format;
	x86_call(crt_sprintf, 0x000BE194u, 3, result_buffer, format, text);
	g_esp = g_esp + 0x100u;
	return result_buffer;
}

/* Builds a saved game device's description by calling SavedGamesGetDeviceStatus and
   SavedGamesGetDeviceFreeSpace, selecting string 0x4BE and either formatting string 0x4D1 with the size
   or appending string 0x4CD with arg0 via vcStringManagerGetText and crt_sprintf. */
uint32_t SavedGamesGetDeviceDescription(uint32_t buffer, uint32_t device_number)
{
	uint8_t character = 0, character_2 = 0, character_3 = 0, tail_length = 0;
	uint32_t append_ptr = 0, copy_offset = 0, dest_ptr = 0, device_number_2 = 0, dword_count = 0, eax = 0, frame = 0, free_blocks = 0, free_space = 0, ignored = 0, ignored_2 = 0, out_buffer = 0, result_buffer = 0, source_ptr = 0, source_start = 0, status = 0, string_table = 0, string_table_2 = 0, text_ptr = 0;
	uint32_t buffer_2 = 0;

	g_esp = g_esp - 0x100u;
	frame = g_esp;
	buffer_2 = buffer;
	string_table = StringTableGet();
	device_number_2 = device_number;
	string_table_2 = string_table;
	status = SavedGamesGetDeviceStatus(device_number_2);
	if (status != 2u)
	{
		free_space = SavedGamesGetDeviceFreeSpace(device_number_2);
		free_blocks = free_space >> 14;
	}
	else
		free_blocks = 0x1F40u;
	vcStringManagerGetText(string_table_2, 0x4BEu, &eax, &ignored, &ignored_2);
	dest_ptr = frame;
	do
	{
		character_2 = MEM8(eax);
		MEM8(dest_ptr) = character_2;
		dest_ptr++;
		eax++;
	} while (character_2 != 0u);
	append_ptr = frame - 1u;
	do
	{
		character = MEM8(append_ptr + 1u);
		append_ptr++;
	} while (character != 0u);
	MEM16(append_ptr) = MEM16(NewlineText_VA);
	if ((int32_t)free_blocks <= 0xC350)
	{
		vcStringManagerGetText(string_table_2, 0x4D1u, &eax, &ignored, &ignored_2);
		source_start = eax;
		do
		{
			character_2 = MEM8(eax);
			eax++;
		} while (character_2 != 0u);
		eax -= source_start;
		append_ptr = frame - 1u;
		do
		{
			character_2 = MEM8(append_ptr + 1u);
			append_ptr++;
		} while (character_2 != 0u);
		dword_count = eax >> 2;
		source_ptr = source_start;
		x86_rep_movs32(append_ptr, source_ptr, dword_count);
		x86_rep_movs8(append_ptr + dword_count * 4u, source_ptr + dword_count * 4u, eax & 3u);
		result_buffer = buffer_2;
		g_edx = source_start;
		x86_call(crt_sprintf, 0x000BE30Eu, 3, result_buffer, frame, free_blocks);
		g_esp = g_esp + 0x100u;
		return result_buffer;
	}
	vcStringManagerGetText(string_table_2, 0x4CDu, &eax, &ignored, &ignored_2);
	source_start = eax;
	do
	{
		character_2 = MEM8(eax);
		eax++;
	} while (character_2 != 0u);
	eax -= source_start;
	append_ptr = frame - 1u;
	do
	{
		character_2 = MEM8(append_ptr + 1u);
		append_ptr++;
	} while (character_2 != 0u);
	dword_count = eax >> 2;
	source_ptr = source_start;
	x86_rep_movs32(append_ptr, source_ptr, dword_count);
	append_ptr += dword_count * 4u;
	source_ptr += dword_count * 4u;
	tail_length = (uint8_t)eax;
	out_buffer = buffer_2;
	x86_rep_movs8(append_ptr, source_ptr, tail_length & 3u);
	text_ptr = frame;
	copy_offset = out_buffer - frame;
	do
	{
		character_3 = MEM8(text_ptr);
		MEM8(copy_offset + text_ptr) = character_3;
		text_ptr++;
	} while (character_3 != 0u);
	g_esp = g_esp + 0x100u;
	return out_buffer;
}

void SavedGamesResetSlots_entry(void)
{
	SavedGamesResetSlots();
	g_esp += 4u;
}

void SavedGamesContainsName_entry(void)
{
	g_eax = SavedGamesContainsName(g_ecx, ARG32(0));
	g_esp += 4u;
}

void SavedGamesFree_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SavedGamesFree(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SavedGamesFreeTail_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SavedGamesFreeTail(g_eax, g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SavedGamesTaskStart_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SavedGamesTaskStart();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MemoryUnitsUnmountAll_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MemoryUnitsUnmountAll();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SavedGameDelete_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SavedGameDelete(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SavedGamesScanFirstDevice_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SavedGamesScanFirstDevice();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SavedGamesScanNextDevice_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SavedGamesScanNextDevice();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SavedGamesCheckDevice_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SavedGamesCheckDevice(g_eax);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SavedGamesClearDevice_entry(void)
{
	SavedGamesClearDevice(g_eax);
	g_esp += 4u;
}

void SavedGamesFillDeviceEntry_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SavedGamesFillDeviceEntry(g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SavedGamesReadDeviceGame_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SavedGamesReadDeviceGame(g_ebx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SavedGamesTaskUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SavedGamesTaskUpdate();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SavedGamesGetDeviceStatus_entry(void)
{
	g_eax = SavedGamesGetDeviceStatus(ARG32(0));
	g_esp += 4u;
}

void SavedGamesGetDeviceGameCount_entry(void)
{
	g_eax = SavedGamesGetDeviceGameCount(ARG32(0));
	g_esp += 4u;
}

void SavedGamesGetDeviceFreeSpace_entry(void)
{
	g_eax = SavedGamesGetDeviceFreeSpace(ARG32(0));
	g_esp += 4u;
}

void SavedGameLoad_entry(void)
{
	SavedGameLoad(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void SavedGameGetEntry_entry(void)
{
	g_eax = SavedGameGetEntry(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void SavedGameGetNameBuffer_entry(void)
{
	g_eax = SavedGameGetNameBuffer();
	g_esp += 4u;
}

void SavedGameSetName_entry(void)
{
	SavedGameSetName(ARG32(0));
	g_esp += 4u;
}

void SavedGameSetLevelFinished_entry(void)
{
	SavedGameSetLevelFinished(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void SavedGameDataApply_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SavedGameDataApply();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SavedGameDataCapture_entry(void)
{
	SavedGameDataCapture();
	g_esp += 4u;
}

void PaintDesignEarn_entry(void)
{
	PaintDesignEarn(ARG32(0));
	g_esp += 4u;
}

void PaintDesignIsEarned_entry(void)
{
	g_eax = PaintDesignIsEarned(ARG32(0));
	g_esp += 4u;
}

void AwardRank_entry(void)
{
	g_eax = AwardRank(ARG32(0));
	g_esp += 4u;
}

void AwardRankIncrement_entry(void)
{
	g_eax = AwardRankIncrement(ARG32(0));
	g_esp += 4u;
}

void SavedGameRecordVeritechUsed_entry(void)
{
	SavedGameRecordVeritechUsed(ARG32(0));
	g_esp += 4u;
}

void PilotRankRaise_entry(void)
{
	g_eax = PilotRankRaise(ARG32(0));
	g_esp += 4u;
}

void PilotRankGet_entry(void)
{
	g_eax = PilotRankGet(g_eax);
	g_esp += 4u;
}

void CheatIsOn_entry(void)
{
	g_eax = CheatIsOn(ARG32(0));
	g_esp += 4u;
}

void CheatSet_entry(void)
{
	g_eax = CheatSet(ARG32(0));
	g_esp += 4u;
}

void CheatsClear_entry(void)
{
	CheatsClear();
	g_esp += 4u;
}

void CheatsKeep_entry(void)
{
	g_eax = CheatsKeep();
	g_esp += 4u;
}

void CheatsRestore_entry(void)
{
	g_eax = CheatsRestore();
	g_esp += 4u;
}

void SavedGamesRescan_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SavedGamesRescan(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CampaignProgressReset_entry(void)
{
	CampaignProgressReset();
	g_esp += 4u;
}

void SavedGamesInit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SavedGamesInit(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SavedGamesTaskUpdateThunk_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SavedGamesTaskUpdateThunk();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SavedGamesShowBusyMessage_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SavedGamesShowBusyMessage(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SavedGamesCheckDeviceAndContinue_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SavedGamesCheckDeviceAndContinue();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SavedGamesScreenUpdateDeviceLabel_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SavedGamesScreenUpdateDeviceLabel(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SavedGamesListRefresh_entry(void)
{
	uint32_t ebp_kept = g_ebp, edi_kept = g_edi;
	uint32_t ebx_out = g_ebx;
	uint32_t esi_out = g_esi;
	SavedGamesListRefresh(&ebx_out, &esi_out);
	g_ebp = ebp_kept;
	g_edi = edi_kept;
	g_ebx = ebx_out;
	g_esi = esi_out;
	g_esp += 4u;
}

void SavedGamesScreenDeleteSelected_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SavedGamesScreenDeleteSelected(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SavedGamesGetSlotDescription_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SavedGamesGetSlotDescription(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SavedGamesGetDeviceDescription_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SavedGamesGetDeviceDescription(ARG32(0), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
