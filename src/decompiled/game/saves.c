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
	uint32_t edx = 0, esi = 0;
	uint32_t t1 = 0;

	esi = StorageDeviceSavedGamesCount;
	if ((int32_t)esi <= 0)
		return;
	edx = StorageDeviceSavedGames + 0x3708u;
	do
	{
		x86_rep_stos32(edx - 0x3708u, 0u, 0xDC0u);
		MEM32(edx - 4u) = 1u;
		MEM32(edx) = 0u;
		MEM32(edx - 8u) = 0xFFFFFFFFu;
		t1 = esi;
		esi = t1 - 1u;
		edx += 0x370Cu;
	} while (t1 != 1u);
}

/* Searches the saved-game slot selected by ecx for a string equal to name and returns 1 when found. */
uint32_t SavedGamesContainsName(uint32_t slot, uint32_t name)
{
	uint32_t carry = 0;
	uint8_t eax_2 = 0, edx = 0;
	uint32_t device_saved_games = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, esi = 0, i = 0;
	uint8_t t1 = 0, t3 = 0;
	uint32_t t2 = 0;

	device_saved_games = StorageDeviceSavedGames;
	slot = slot * 0x370Cu;
	ebp = MEM32(slot + device_saved_games + 0x3700u);
	slot += device_saved_games;
	eax = 0u;
	i = 0u;
	if ((int32_t)ebp <= 0)
		return eax;
	ebx = slot;
	for (;;)
	{
		ecx = name;
		esi = ebx;
		for (;;)
		{
			eax_2 = MEM8(ecx);
			edx = (uint8_t)eax_2;
			t1 = MEM8(esi);
			carry = eax_2 < t1;
			if (eax_2 != t1)
			{
				t2 = ecx - ecx - carry;
				carry = x86_carry_sub32(ecx, ecx, carry);
				ecx = t2 + 1u - carry;
				break;
			}
			if (edx != 0u)
			{
				eax_2 = MEM8(ecx + 1u);
				edx = (uint8_t)eax_2;
				t3 = MEM8(esi + 1u);
				carry = eax_2 < t3;
				if (eax_2 != t3)
				{
					t2 = ecx - ecx - carry;
					carry = x86_carry_sub32(ecx, ecx, carry);
					ecx = t2 + 1u - carry;
					break;
				}
				ecx += 2u;
				esi += 2u;
				if (edx != 0u)
					continue;
			}
			ecx = 0u;
			break;
		}
		if (ecx == 0u)
			break;
		i++;
		ebx += 0x370u;
		if ((int32_t)ebp <= (int32_t)i)
			return 0u;
	}
	eax = 1u;
	return eax;
}

/* Frees StorageDeviceSavedGames with crt_free when it is non-null. */
uint32_t SavedGamesFree(uint32_t edx)
{
	uint32_t eax = 0;

	eax = StorageDeviceSavedGames;
	if (eax != 0u)
	{
		g_edx = edx;
		x86_call(crt_free, 0x0002E24Fu, 1, eax);
		eax = g_eax;
	}
	return eax;
}

/* The tail of SavedGamesFree (0x2E240, entered 5 bytes in after it loads the saved-games buffer at
   0x1EA5F8 into eax): frees eax with crt_free when it is not null. Nothing calls it: the decompiler
   split it off. */
uint32_t SavedGamesFreeTail(uint32_t eax, uint32_t edx)
{
	if (eax != 0u)
	{
		g_edx = edx;
		x86_call(crt_free, 0x0002E24Fu, 1, eax);
		eax = g_eax;
	}
	return eax;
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
void SavedGameDelete(uint32_t arg0, uint32_t arg1)
{
	uint32_t edi = 0, esi = 0, ignored = 0, ignored_2 = 0;
	double saved_games_task_start_time = 0;

	esi = arg0;
	edi = arg1;
	SavedGamesTask = 6u;
	StorageDeviceDeleteSaveGame(esi, edi);
	x86_rep_stos32(edi * 0x370u + (StorageDeviceSavedGames + esi * 0x370Cu), 0u, 0xDCu);
	PerformanceCounterGetSeconds(&ignored, &ignored_2, &saved_games_task_start_time);
	MEMD(SavedGamesTaskStartTime_VA) = saved_games_task_start_time;
}

/* Resets SavedGamesScanDevice and SavedGamesScanDevicesLeft, then scans saved-game devices calling
   StorageDeviceGetPresent, StorageDeviceIsReady, StorageDeviceScanSaveGames, StorageDeviceGetFreeSpace
   and StorageDeviceGetReadBufferSize until it finds the first device to process. */
uint32_t SavedGamesScanFirstDevice(void)
{
	uint32_t buffer_size = 0, device_saved_games = 0, ebp = 0, ecx = 0, esi = 0, free_space = 0, i = 0, present = 0, ready = 0, saved_games_scan_devices_left = 0;

	saved_games_scan_devices_left = StorageDeviceSavedGamesCount;
	i = 0u;
	ebp = 0u;
	SavedGamesScanDevicesLeft = saved_games_scan_devices_left;
	SavedGamesScanDevice = 0u;
	if ((int32_t)saved_games_scan_devices_left <= 0)
		return ebp;
	device_saved_games = StorageDeviceSavedGames;
	esi = 0xFFFFFFFFu;
	for (;;)
	{
		MEM32(i * 0x370Cu + device_saved_games + 0x3704u) = 0u;
		present = StorageDeviceGetPresent(i);
		if (present == 0u)
		{
			i = SavedGamesScanDevice;
			device_saved_games = StorageDeviceSavedGames;
			ecx = i * 0x370Cu + device_saved_games;
			MEM32(ecx + 0x3700u) = esi;
			MEM32(ecx + 0x3704u) = 1u;
		}
		else
		{
			ready = StorageDeviceIsReady(SavedGamesScanDevice);
			if (ready != 0u)
				break;
			i = SavedGamesScanDevice;
			device_saved_games = StorageDeviceSavedGames;
			ecx = i * 0x370Cu + device_saved_games;
			MEM32(ecx + 0x3700u) = esi;
			MEM32(ecx + 0x3704u) = 2u;
		}
		SavedGamesScanDevicesLeft = SavedGamesScanDevicesLeft - 1u;
		ecx = StorageDeviceSavedGamesCount;
		i++;
		SavedGamesScanDevice = i;
		if ((int32_t)ecx <= (int32_t)i)
			return ebp;
	}
	StorageDeviceScanSaveGames(SavedGamesScanDevice);
	free_space = StorageDeviceGetFreeSpace(SavedGamesScanDevice);
	ecx = SavedGamesScanDevice;
	device_saved_games = StorageDeviceSavedGames;
	MEM32(ecx * 0x370Cu + device_saved_games + 0x3708u) = free_space;
	esi = ecx * 0x370Cu + device_saved_games;
	buffer_size = StorageDeviceGetReadBufferSize(ecx);
	if (MEM32(esi + 0x3708u) < buffer_size + 0x2E4u)
		MEM32(esi + 0x3704u) = 3u;
	return 1u;
}

/* Continues scanning from SavedGamesScanDevice, calling StorageDeviceGetPresent, StorageDeviceIsReady,
   StorageDeviceScanSaveGames, StorageDeviceGetFreeSpace and StorageDeviceGetReadBufferSize, then
   advances SavedGamesScanDevice and decrements SavedGamesScanDevicesLeft. */
uint32_t SavedGamesScanNextDevice(void)
{
	uint32_t buffer_size = 0, device_saved_games = 0, ecx = 0, esi = 0, free_space = 0, i = 0, present = 0, ready = 0, saved_games_scan_device = 0;

	i = SavedGamesScanDevice;
	ecx = 0u;
	if (StorageDeviceSavedGamesCount <= (int32_t)i)
		return ecx;
	device_saved_games = StorageDeviceSavedGames;
	esi = 0xFFFFFFFFu;
	for (;;)
	{
		MEM32(i * 0x370Cu + device_saved_games + 0x3704u) = 0u;
		present = StorageDeviceGetPresent(i);
		if (present == 0u)
		{
			i = SavedGamesScanDevice;
			device_saved_games = StorageDeviceSavedGames;
			ecx = i * 0x370Cu + device_saved_games;
			MEM32(ecx + 0x3700u) = esi;
			MEM32(ecx + 0x3704u) = 1u;
		}
		else
		{
			ready = StorageDeviceIsReady(SavedGamesScanDevice);
			if (ready != 0u)
				break;
			i = SavedGamesScanDevice;
			device_saved_games = StorageDeviceSavedGames;
			ecx = i * 0x370Cu + device_saved_games;
			MEM32(ecx + 0x3700u) = esi;
			MEM32(ecx + 0x3704u) = 2u;
		}
		SavedGamesScanDevicesLeft = SavedGamesScanDevicesLeft - 1u;
		ecx = StorageDeviceSavedGamesCount;
		i++;
		SavedGamesScanDevice = i;
		if ((int32_t)ecx <= (int32_t)i)
			return 0u;
	}
	StorageDeviceScanSaveGames(SavedGamesScanDevice);
	free_space = StorageDeviceGetFreeSpace(SavedGamesScanDevice);
	ecx = SavedGamesScanDevice;
	device_saved_games = StorageDeviceSavedGames;
	MEM32(ecx * 0x370Cu + device_saved_games + 0x3708u) = free_space;
	esi = ecx * 0x370Cu + device_saved_games;
	buffer_size = StorageDeviceGetReadBufferSize(ecx);
	if (MEM32(esi + 0x3708u) < buffer_size + 0x2E4u)
		MEM32(esi + 0x3704u) = 3u;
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
	uint32_t buffer_size = 0, device_index_2 = 0, device_saved_games = 0, device_saved_games_2 = 0, eax = 0, edi = 0, free_space = 0, present = 0, ready = 0;

	device_index_2 = device_index;
	SavedGamesTask = 3u;
	present = StorageDeviceGetPresent(device_index_2);
	if (present == 0u)
	{
		eax = device_index_2 * 0x370Cu + StorageDeviceSavedGames;
		MEM32(eax + 0x3700u) = 0xFFFFFFFFu;
		MEM32(eax + 0x3704u) = 1u;
		SavedGamesTask = 0u;
		return;
	}
	edi = device_index_2 * 0x370Cu;
	MEM32(edi + StorageDeviceSavedGames + 0x3704u) = 0u;
	ready = StorageDeviceIsReady(device_index_2);
	if (ready == 0u)
	{
		device_saved_games = StorageDeviceSavedGames;
		MEM32(edi + device_saved_games + 0x3700u) = 0xFFFFFFFFu;
		MEM32(edi + device_saved_games + 0x3704u) = 2u;
		SavedGamesTask = 0u;
		return;
	}
	StorageDeviceScanSaveGames(device_index_2);
	free_space = StorageDeviceGetFreeSpace(device_index_2);
	device_saved_games_2 = StorageDeviceSavedGames;
	MEM32(edi + device_saved_games_2 + 0x3708u) = free_space;
	edi += device_saved_games_2;
	buffer_size = StorageDeviceGetReadBufferSize(device_index_2);
	if (buffer_size + 0x2E4u <= MEM32(edi + 0x3708u))
		return;
	MEM32(edi + 0x3704u) = 3u;
}

/* Clears the saved-game entry for a device in StorageDeviceSavedGames and sets its status field to 1. */
void SavedGamesClearDevice(uint32_t device_index)
{
	uint32_t edx = 0;

	edx = device_index * 0x370Cu + StorageDeviceSavedGames;
	x86_rep_stos32(edx, 0u, 0xDC0u);
	MEM32(edx + 0x3700u) = 0xFFFFFFFFu;
	MEM32(edx + 0x3704u) = 1u;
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
	uint32_t buffer_size = 0, device_saved_games = 0, ebp = 0, esi = 0, frame = 0, present = 0, ready = 0, saved_games_scan_left = 0;
	uint32_t t1 = 0, t2 = 0;

	g_esp = g_esp - 0x98u;
	frame = g_esp;
	local = (SavedGamesFillDeviceEntry_Locals *)XBOX_PTR(frame);
	SavedGamesScanLeft = 0u;
	present = StorageDeviceGetPresent(device_index);
	if (present == 0u)
	{
		device_saved_games = StorageDeviceSavedGames;
		esi = device_index * 0x370Cu;
		MEM32(esi + device_saved_games + 0x3700u) = 0xFFFFFFFFu;
		MEM32(esi + device_saved_games + 0x3704u) = 1u;
	}
	else
	{
		ready = StorageDeviceIsReady(device_index);
		esi = device_index * 0x370Cu;
		t1 = ready;
		device_saved_games = StorageDeviceSavedGames;
		if (t1 == 0u)
		{
			MEM32(esi + device_saved_games + 0x3700u) = 0xFFFFFFFFu;
			MEM32(esi + device_saved_games + 0x3704u) = 2u;
		}
		else
		{
			t2 = SavedGamesScanLeft;
			MEM32(esi + device_saved_games + 0x3704u) = 0u;
			if (t2 == 0x10u)
				MEM32(esi + device_saved_games + 0x3704u) = 3u;
			ebp = esi + device_saved_games;
			buffer_size = StorageDeviceGetReadBufferSize(device_index);
			if (MEM32(ebp + 0x3708u) < buffer_size + 0x2E4u)
				MEM32(ebp + 0x3704u) = 3u;
			saved_games_scan_left = StorageDeviceGetFileCount(device_index);
			SavedGamesScanLeft = saved_games_scan_left;
			MEM32(esi + StorageDeviceSavedGames + 0x3700u) = 0u;
		}
	}
	if (SavedGamesScanLeft <= 0)
	{
		g_esp = g_esp + 0x98u;
		return 0u;
	}
	StorageDeviceCopyFileEntry(device_index, 0u, frame);
	x86_call(crt_strncpy, 0x0002E975u, 3, esi + StorageDeviceSavedGames, frame, 0x80u);
	device_saved_games = StorageDeviceSavedGames;
	MEM8(esi + device_saved_games + 0x80u) = 0u;
	MEM32(esi + device_saved_games + 0x82u) = local->at_8C[0];
	MEM32(esi + device_saved_games + 0x86u) = local->at_8C[1];
	x86_call(StorageDeviceReadSaveGame_port, 0x0002E9B6u, 4, device_index, 0u, esi + device_saved_games + 0x8Cu, local->at_80);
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
	uint32_t device_saved_games = 0, edi = 0, esi = 0, frame = 0;

	g_esp = g_esp - 0x98u;
	frame = g_esp;
	local = (SavedGamesReadDeviceGame_Locals *)XBOX_PTR(frame);
	esi = device_index * 0x370Cu;
	edi = MEM32(esi + StorageDeviceSavedGames + 0x3700u);
	if (SavedGamesScanLeft <= 0)
	{
		g_esp = g_esp + 0x98u;
		return 0u;
	}
	StorageDeviceCopyFileEntry(device_index, edi, frame);
	esi += edi * 0x370u;
	x86_call(crt_strncpy, 0x0002EA2Fu, 3, esi + StorageDeviceSavedGames, frame, 0x80u);
	device_saved_games = StorageDeviceSavedGames;
	MEM8(esi + device_saved_games + 0x80u) = 0u;
	MEM32(esi + device_saved_games + 0x82u) = local->at_8C[0];
	MEM32(esi + device_saved_games + 0x86u) = local->at_8C[1];
	x86_call(StorageDeviceReadSaveGame_port, 0x0002EA6Fu, 4, device_index, edi, esi + device_saved_games + 0x8Cu, local->at_80);
	g_esp = g_esp + 0x98u;
	return 1u;
}

/* One step of the saved games' work (SavedGamesTask): takes the next storage event (StorageEventTake)
   and scans, reads, creates or clears the device's games; hands back 0 to go on or the number of the
   message to show (8 to 0xC). Every 6th call it asks the memory units for changes. */
uint32_t SavedGamesTaskUpdate(void)
{
	uint8_t ecx = 0;
	uint32_t device_index = 0, device_saved_games = 0, eax = 0, ebx = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, saved_games_event = 0, saved_games_scan_device = 0, string_table = 0, string_table_2 = 0;
	uint32_t device_3 = 0;
	uint32_t t1 = 0;
	double seconds = 0;

	string_table = StringTableGet();
	string_table_2 = string_table;
	eax = SavedGamesTaskTicks;
	if ((int32_t)eax >= 5)
	{
		ebx = 0u;
		SavedGamesTaskTicks = 0u;
		MemoryUnitUpdateDeviceChanges();
	}
	else
	{
		SavedGamesTaskTicks = eax + 1u;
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
		eax = SavedGamesScanFirstDevice();
		if (eax != 0u)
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
		eax = SavedGamesFillDeviceEntry(SavedGamesEventDevice);
		if (eax != 0u)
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
		eax = SavedGamesScanNextDevice();
		if (eax == 0u)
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
			eax = SavedGamesEventDevice * 0x370Cu + StorageDeviceSavedGames + 0x3700u;
			MEM32(eax) = MEM32(eax) + 1u;
			SavedGamesScanLeft = SavedGamesScanLeft - 1u;
		}
		eax = SavedGamesReadDeviceGame(SavedGamesEventDevice);
		if (eax == 0u)
		{
			if ((uint32_t)SavedGamesTask != 2u)
			{
				SavedGamesTask = 0u;
				return SavedGamesTask;
			}
			saved_games_scan_device = SavedGamesScanDevice + 1u;
			SavedGamesScanDevicesLeft = SavedGamesScanDevicesLeft - 1u;
			SavedGamesScanDevice = saved_games_scan_device;
			eax = SavedGamesScanNextDevice();
			if (eax == 0u)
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
		esi = MEM32(SavedGamesEventDevice * 0x370Cu + StorageDeviceSavedGames + 0x3700u);
		vcStringManagerGetText(string_table_2, 0x7EFu, &eax, &ignored, &ignored_2);
		device_saved_games = StorageDeviceSavedGames;
		edx = esi * 0x370u;
		esi = SavedGamesEventDevice * 0x370Cu + edx + device_saved_games + 0x94u;
		do
		{
			ecx = MEM8(eax);
			MEM8(esi) = ecx;
			esi++;
			eax++;
		} while (ecx != ebx);
		MEM32(SavedGamesEventDevice * 0x370Cu + edx + device_saved_games + 0x2E4u) = 0xFFFFFFFFu;
		if ((int32_t)ebx < SavedGamesScanLeft)
		{
			eax = SavedGamesEventDevice * 0x370Cu + device_saved_games + 0x3700u;
			MEM32(eax) = MEM32(eax) + 1u;
			SavedGamesScanLeft = SavedGamesScanLeft - 1u;
		}
		eax = SavedGamesReadDeviceGame(SavedGamesEventDevice);
		if (eax != 0u)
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
		eax = SavedGamesScanNextDevice();
		if (eax == 0u)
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
		eax = SavedGamesTask - 1u;
		if (eax > 5u)
		{
			MEM32(SavedGamesTaskStartTime_VA) = 0u;
			MEM32(SavedGamesTaskStartTime_VA + 0x4u) = 0xBFF00000u;
			SavedGamesTask = ebx;
			return SavedGamesTask;
		}
		switch (eax)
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
	uint8_t ecx = 0;
	uint32_t eax = 0, edx = 0;

	eax = name;
	edx = SavedGameName_VA - eax;
	do
	{
		ecx = MEM8(eax);
		MEM8(edx + eax) = ecx;
		eax++;
	} while (ecx != 0u);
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
	uint32_t controls_invert_sniper = 0, eax = 0, esi = 0, save_game_finished_index = 0, subtitles_on = 0;

	save_game_finished_index = 0u;
	do
	{
		LevelSetFinished(save_game_finished_index, SavedGameFinished(save_game_finished_index));
		if ((int32_t)save_game_finished_index >= 0x3B && (int32_t)save_game_finished_index <= 0x49 && (uint32_t)SavedGameFinished(save_game_finished_index) != 0u)
			LevelUnlock(save_game_finished_index);
		save_game_finished_index++;
	} while ((int32_t)save_game_finished_index < 0x4B);
	esi = 0u;
	do
	{
		StatsSetValue(MEM32(esi + SavedStatIds_VA), 0u, MEM32(esi + SavedGameStats_VA));
		esi += 4u;
	} while ((int32_t)esi < 0x74);
	eax = SavedGameVersion;
	esi = 1u;
	if ((int32_t)eax < 1)
		return;
	VibrationOn = SavedGameVibration;
	PaintDesignsEarned(1) = esi;
	PaintDesignsEarned(2) = esi;
	PaintDesignsEarned(0) = esi;
	if ((int32_t)eax < 4)
		return;
	GameSettingsSetMusicVolume(SavedGameMusicVolume);
	GameSettingsSetSoundVolume(SavedGameSoundVolume);
	GameSettingsSetVibrationKept(VibrationOn);
	subtitles_on = SavedGameSubtitles;
	Difficulty = SavedGameDifficulty;
	eax = SavedGameVersion;
	SubtitlesOn = subtitles_on;
	if ((int32_t)eax < 5)
		SubtitlesOn = esi;
	if ((int32_t)eax < 6)
		Cheats = 0u;
	if ((int32_t)eax < 7)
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
	uint16_t eax = 0;
	uint32_t award_2 = 0;

	award_2 = award;
	if ((int32_t)award_2 >= 0 && (int32_t)award_2 < 0x13)
	{
		eax = (uint16_t)AwardRanks(award_2);
		if (eax != 3u)
		{
			AwardRanks(award_2) = eax + 1u;
			return 1u;
		}
	}
	return 0u;
}

/* After a won mission keeps in SavedGameVeritechUsed the veritech choice it was won with: the first one,
   or 0 once a later one differs. */
void SavedGameRecordVeritechUsed(uint32_t unlock)
{
	uint16_t eax = 0;
	uint32_t unlock_2 = 0;

	eax = (uint16_t)SavedGameVeritechUsed;
	unlock_2 = unlock;
	if (eax != 0xFFFFu)
	{
		SavedGameVeritechUsed = 0u;
		if ((uint32_t)(int16_t)eax == unlock_2)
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
	uint32_t eax = 0;

	eax = (Cheats & mask) - mask;
	carry = eax != 0u;
	eax = 0u - eax;
	eax = eax - eax - carry + 1u;
	return eax;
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
void SavedGamesRescan(uint32_t arg0)
{
	uint32_t frame = 0, ignored = 0, ignored_2 = 0, storage_event = 0;
	uint32_t device_index = 0;
	double saved_games_task_start_time = 0, seconds = 0;

	g_esp = g_esp - 8u;
	frame = g_esp;
	device_index = arg0;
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
	SavedGamesCheckDevice(device_index);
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
	uint8_t ecx = 0;
	uint32_t eax = 0, storage_device_saved_games = 0, storage_device_saved_games_count = 0;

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
	eax = 0u;
	do
	{
		ecx = MEM8(eax + JACKText_VA);
		MEM8(eax + SavedGameName_VA) = ecx;
		eax++;
	} while (ecx != 0u);
	return 1u;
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
	uint8_t at_B;
} SavedGamesScreenUpdateDeviceLabel_Locals;

/* Writes the name of the screen's storage device (its drive letter's name, or the text of its number) in
   the screen's label, and the "unformatted" text when the device's status is 2. */
void SavedGamesScreenUpdateDeviceLabel(uint32_t screen, uint32_t arg1)
{
	SavedGamesScreenUpdateDeviceLabel_Locals *local = NULL;
	uint32_t zero = 0;
	uint8_t ecx = 0;
	uint32_t device = 0, device_2 = 0, eax = 0, ecx_2 = 0, edi = 0, edx = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, load_game_screen = 0, load_game_screen_2 = 0, status = 0, string_table = 0, string_table_2 = 0, text_id = 0, text_id_2 = 0;
	uint32_t saved_arg1 = 0, screen_2 = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 0x104u;
	frame = g_esp;
	local = (SavedGamesScreenUpdateDeviceLabel_Locals *)XBOX_PTR(frame);
	screen_2 = screen;
	saved_arg1 = arg1;
	string_table = StringTableGet();
	load_game_screen = screen;
	string_table_2 = string_table;
	if (LoadGameScreen_device_label(load_game_screen) == 0u)
	{
		g_esp = g_esp + 0x104u;
		return;
	}
	local->at_0 = 0u;
	edi = frame + 2u;
	x86_rep_stos32(edi, 0u, 0x3Fu);
	device_2 = LoadGameScreen_device(load_game_screen);
	MEM16(edi + 0xFCu) = 0u;
	StorageDeviceGetDriveLetterName(device_2, frame);
	esi = frame;
	t1 = x86_repe_cmps8(esi, 0x1A3700u, 1u);
	zero = MEM8(esi + (t1 - 1u)) == MEM8(0x1A3700u + (t1 - 1u));
	load_game_screen_2 = screen_2;
	device = LoadGameScreen_device(load_game_screen_2);
	if (zero == 0u)
	{
		if (device != 0u)
		{
			eax = frame;
			edx = eax + 1u;
			do
			{
				ecx = MEM8(eax);
				eax++;
			} while (ecx != 0u);
			if (eax - edx > 0xBu)
			{
				local->at_B = ecx;
				vcStringManagerGetText(string_table_2, 0x4CBu, &eax, &ignored, &ignored_2);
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
				load_game_screen_2 = screen_2;
			}
		}
		else
		{
			vcStringManagerGetText(string_table_2, SavedGamesDeviceNameTexts(0), &eax, &ignored, &ignored_2);
			edx = frame;
			do
			{
				ecx = MEM8(eax);
				MEM8(edx) = ecx;
				edx++;
				eax++;
			} while (ecx != 0u);
		}
	}
	else if (device == 0u)
	{
		vcStringManagerGetText(string_table_2, SavedGamesDeviceNameTexts(0), &eax, &ignored, &ignored_2);
		edx = frame;
		do
		{
			ecx = MEM8(eax);
			MEM8(edx) = ecx;
			edx++;
			eax++;
		} while (ecx != 0u);
	}
	else
	{
		vcStringManagerGetText(string_table_2, 0x4CCu, &eax, &ignored, &ignored_2);
		edx = frame;
		do
		{
			ecx = MEM8(eax);
			MEM8(edx) = ecx;
			edx++;
			eax++;
		} while (ecx != 0u);
		vcStringManagerGetText(string_table_2, SavedGamesDeviceNameTexts((uint32_t)LoadGameScreen_device(load_game_screen_2)), &eax, &ignored, &ignored_2);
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
		load_game_screen_2 = screen_2;
	}
	text_id = TextLabelElementGetText(LoadGameScreen_device_label(load_game_screen_2));
	text_id_2 = text_id;
	TextLabelElementSetString(LoadGameScreen_device_label(load_game_screen_2), frame, 2u);
	if (saved_arg1 != 0u)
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
	uint8_t ecx = 0, kind = 0;
	uint32_t confirm_label = 0, eax = 0, ebp = 0, ebx = 0, ecx_2 = 0, edx = 0, entry_index = 0, frame = 0, game_count = 0, i = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, list = 0, load_game_screen_level_picture_index = 0, load_label = 0, name = 0, saved_game_slot = 0, saved_game_slot_2 = 0, selection = 0, status = 0, status_2 = 0, string_table = 0;
	uint32_t string_table_2 = 0, saved_ebp = 0, saved_ebx = 0, text_number = 0, name_label = 0;

	g_esp = g_esp - 0x204u;
	frame = g_esp;
	local = (SavedGamesListRefresh_Locals *)XBOX_PTR(frame);
	local->at_0[1] = LoadGameScreen_selection(load_screen);
	local->at_0[0] = 0u;
	string_table = StringTableGet();
	string_table_2 = string_table;
	game_count = SavedGamesGetDeviceGameCount(LoadGameScreen_device(load_screen));
	ebp = game_count;
	saved_ebp = ebp;
	status = SavedGamesGetDeviceStatus(LoadGameScreen_device(load_screen));
	status_2 = status;
	if ((int32_t)ebp > 0)
	{
		SavedGamesScreenUpdateDeviceLabel(load_screen, 0u);
		confirm_label = LoadGameScreen_confirm_label(load_screen);
		if (confirm_label != 0u)
			ScreenElementSetVisible(confirm_label, 1u, &ignored, &ignored_2);
		load_label = LoadGameScreen_load_label(load_screen);
		if (load_label != 0u)
			ScreenElementSetVisible(load_label, 1u, &ignored, &ignored_2);
		i = 0u;
		if ((int32_t)ebp > 0)
		{
			saved_ebx = *p_ebx;
			ebx = load_screen + 0x180u;
			do
			{
				if ((int32_t)i >= 0x20)
					break;
				saved_game_slot = SavedGameGetEntry(LoadGameScreen_device(load_screen), i);
				saved_game_slot_2 = saved_game_slot;
				eax = saved_game_slot_2 + 0x94u;
				edx = frame + 8u - eax;
				do
				{
					ecx = MEM8(eax);
					MEM8(edx + eax) = ecx;
					eax++;
				} while (ecx != 0u);
				edx = frame + 8u;
				TimeFormat12HourString(edx, edx, saved_game_slot_2 + 0x82u);
				entry_index = vcObjectCacheFindStringEntryIndex(string_table_2, frame + 8u);
				MEM32(frame + 0x84u + i * 4u) = entry_index;
				if (entry_index == 0xFFFFFFFFu)
				{
					name = vcGenerateUniqueRandomName(string_table_2);
					ObjectAddString(string_table_2, name, frame + 8u, &eax, &ignored_2);
					MEM32(frame + 0x84u + i * 4u) = eax;
				}
				load_game_screen_level_picture_index = SavedGame_last_level(SavedGameSlot_record_VA(saved_game_slot_2));
				ecx_2 = 0u;
				if ((int32_t)load_game_screen_level_picture_index < 0)
				{
					MEM32(frame + 0x104u + i * 4u) = ecx_2;
					MEM32(frame + 0x184u + i * 4u) = ecx_2;
					MEM32(ebx) = 0xFFFFFFFFu;
				}
				else
				{
					MEM32(frame + 0x104u + i * 4u) = LoadGameScreenLevelPictures(load_game_screen_level_picture_index);
					MEM32(frame + 0x184u + i * 4u) = LoadGameScreenPictureFrameSprite_VA;
					MEM32(ebx) = SavedGame_last_level(SavedGameSlot_record_VA(saved_game_slot_2));
				}
				eax = saved_ebp;
				ebp = eax;
				i++;
				ebx += 4u;
			} while ((int32_t)i < (int32_t)eax);
			*p_ebx = saved_ebx;
		}
		selection = MenuListScreenGetSelected(LoadGameScreen_list(load_screen));
		list = LoadGameScreen_list(load_screen);
		LoadGameScreen_selection(load_screen) = selection;
		MenuListScreenGetText(list, selection, frame, &ignored, &load_screen);
		TextLabelElementSetText(MEM32(load_screen + 0x138u), local->at_0[0], 0x10u, &ignored, &ignored_3);
		zero = local->at_0[1] - MEM32(load_screen + 0x128u) == 0u;
		ScreenElementRefreshTextLength(MEM32(load_screen + 0x138u), zero == 0u);
		kind = 2u;
		MenuListScreenSetTexts(MEM32(load_screen + 0x168u), frame + 0x84u, ebp, kind, p_ebx, &ebp);
		MenuListScreenSetIcons(MEM32(load_screen + 0x168u), frame + 0x104u, ebp);
		MenuListScreenSetIconOverlays(MEM32(load_screen + 0x168u), frame + 0x184u, ebp);
		eax = MEM32(load_screen + MEM32(load_screen + 0x128u) * 4u + 0x180u);
		if (eax == 0xFFFFFFFFu)
		{
			MEM32(load_screen + 0x134u) = 0u;
			g_esp = g_esp + 0x204u;
			*p_load_screen = load_screen;
			return;
		}
		LevelPictureScreenSetLevel(MEM32(load_screen + 0x130u), eax);
		MEM32(load_screen + 0x134u) = 1u;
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
	uint32_t answer = 0, confirm_dialog_screen_handle = 0, confirm_dialog_screen_handle_3 = 0, eax = 0, edx = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, load_game_screen = 0, load_game_screen_handle = 0, message_number = 0, object_handle = 0, selected = 0, string_table = 0, string_table_2 = 0, text = 0;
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
	edx = frame + 4u;
	g_edx = edx;
	x86_call(crt_sprintf, 0x000BBC11u, 3, edx, text, text_3);
	load_game_screen_handle = parent_2;
	ScreenCreateTextObject(load_game_screen_handle, frame + 4u, 6u, 0u, 0u, MEM32(load_game_screen + 0x18u), &answer, &edx);
	if (answer == 2u)
	{
		g_esp = g_esp + 0x108u;
		return;
	}
	LevelMusicPause(edx);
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
	eax = MEM32(load_game_screen + 0x128u) - 1u;
	negative = eax >> 31;
	eax &= (negative ^ overflow) - 1u;
	object_handle = MEM32(load_game_screen + 0x168u);
	MEM32(load_game_screen + 0x128u) = eax;
	MenuListScreenSetSelectedUnchecked(object_handle, eax, &ignored, &ignored_4, &ignored_5);
	SavedGamesListRefresh(&ignored_4, &load_game_screen);
	g_esp = g_esp + 0x108u;
}

/* Builds a saved game slot's localized description by copying string 0x4B0 when field 0x124 is zero,
   otherwise formatting string 0x4B6 with TextLabelElementGetText of field 0x170 via
   vcStringManagerGetText and crt_sprintf, then copying with crt_strncpy. */
uint32_t SavedGamesGetSlotDescription(uint32_t screen, uint32_t buffer, uint32_t size)
{
	uint32_t edx = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, save_game_screen = 0, string_table = 0, string_table_2 = 0, text = 0, text_id = 0;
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
		esi = buffer_3;
		x86_call(crt_strncpy, 0x000BE1C6u, 3, esi, text, size);
		g_esp = g_esp + 0x100u;
		return esi;
	}
	vcStringManagerGetText(string_table_2, 0x4B6u, &text, &ignored, &ignored_2);
	x86_call(crt_strncpy, 0x000BE16Eu, 3, frame, text, 0x100u);
	text_id = TextLabelElementGetText(SaveGameScreen_device_label(save_game_screen));
	vcStringManagerGetText(string_table_2, text_id, &text, &ignored, &ignored_2);
	esi = buffer_3;
	edx = frame;
	g_edx = edx;
	x86_call(crt_sprintf, 0x000BE194u, 3, esi, edx, text);
	g_esp = g_esp + 0x100u;
	return esi;
}

/* Builds a saved game device's description by calling SavedGamesGetDeviceStatus and
   SavedGamesGetDeviceFreeSpace, selecting string 0x4BE and either formatting string 0x4D1 with the size
   or appending string 0x4CD with arg0 via vcStringManagerGetText and crt_sprintf. */
uint32_t SavedGamesGetDeviceDescription(uint32_t buffer, uint32_t device_number)
{
	uint8_t eax_2 = 0, ecx = 0, edx_2 = 0;
	uint32_t device_number_2 = 0, eax = 0, ebp = 0, ecx_2 = 0, edi = 0, edx = 0, esi = 0, frame = 0, free_space = 0, ignored = 0, ignored_2 = 0, status = 0, string_table = 0, string_table_2 = 0;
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
		ebp = free_space >> 14;
	}
	else
		ebp = 0x1F40u;
	vcStringManagerGetText(string_table_2, 0x4BEu, &eax, &ignored, &ignored_2);
	edx = frame;
	do
	{
		ecx = MEM8(eax);
		MEM8(edx) = ecx;
		edx++;
		eax++;
	} while (ecx != 0u);
	edi = frame - 1u;
	do
	{
		eax_2 = MEM8(edi + 1u);
		edi++;
	} while (eax_2 != 0u);
	MEM16(edi) = MEM16(NewlineText_VA);
	if ((int32_t)ebp <= 0xC350)
	{
		vcStringManagerGetText(string_table_2, 0x4D1u, &eax, &ignored, &ignored_2);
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
		esi = buffer_2;
		g_edx = edx;
		x86_call(crt_sprintf, 0x000BE30Eu, 3, esi, frame, ebp);
		g_esp = g_esp + 0x100u;
		return esi;
	}
	vcStringManagerGetText(string_table_2, 0x4CDu, &eax, &ignored, &ignored_2);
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
	edi += ecx_2 * 4u;
	esi += ecx_2 * 4u;
	ecx = (uint8_t)eax;
	eax = buffer_2;
	x86_rep_movs8(edi, esi, ecx & 3u);
	ecx_2 = frame;
	esi = eax - frame;
	do
	{
		edx_2 = MEM8(ecx_2);
		MEM8(esi + ecx_2) = edx_2;
		ecx_2++;
	} while (edx_2 != 0u);
	g_esp = g_esp + 0x100u;
	return eax;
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
