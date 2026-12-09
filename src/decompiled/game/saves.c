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
	uint8_t eax_2 = 0, edx_2 = 0;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0;
	uint8_t t1 = 0, t3 = 0;
	uint32_t t2 = 0;

	edx = StorageDeviceSavedGames;
	slot = slot * 0x370Cu;
	ebp = MEM32(slot + edx + 0x3700u);
	slot += edx;
	eax = 0u;
	edi = 0u;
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
			edx_2 = (uint8_t)eax_2;
			t1 = MEM8(esi);
			carry = eax_2 < t1;
			if (eax_2 != t1)
			{
				t2 = ecx - ecx - carry;
				carry = x86_carry_sub32(ecx, ecx, carry);
				ecx = t2 + 1u - carry;
				break;
			}
			if (edx_2 != 0u)
			{
				eax_2 = MEM8(ecx + 1u);
				edx_2 = (uint8_t)eax_2;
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
				if (edx_2 != 0u)
					continue;
			}
			ecx = 0u;
			break;
		}
		if (ecx == 0u)
			break;
		edi++;
		ebx += 0x370u;
		if ((int32_t)ebp <= (int32_t)edi)
		{
			eax = 0u;
			return eax;
		}
	}
	eax = 1u;
	return eax;
}

/* Frees StorageDeviceSavedGames with crt_free when it is non-null. */
uint32_t SavedGamesFree(uint32_t edx)
{
	uint32_t eax = 0, ignored = 0, ptr = 0;

	eax = StorageDeviceSavedGames;
	if (eax != 0u)
	{
		ptr = eax;
		g_edx = edx;
		x86_call(crt_free, 0x0002E24Fu, 1, ptr);
		eax = g_eax;
		ignored = g_ecx;
		edx = g_edx;
	}
	return eax;
}

/* The tail of SavedGamesFree (0x2E240, entered 5 bytes in after it loads the saved-games buffer at
   0x1EA5F8 into eax): frees eax with crt_free when it is not null. Nothing calls it: the decompiler
   split it off. */
uint32_t SavedGamesFreeTail(uint32_t eax, uint32_t edx)
{
	uint32_t ignored = 0, ptr = 0;

	if (eax != 0u)
	{
		ptr = eax;
		g_edx = edx;
		x86_call(crt_free, 0x0002E24Fu, 1, ptr);
		eax = g_eax;
		ignored = g_ecx;
		edx = g_edx;
	}
	return eax;
}

/* Resets saved-game slots, sets SavedGamesTask to 2, calls MemoryUnitUpdateDeviceChanges, and stores a
   double from PerformanceCounterGetSeconds at 0x1B09C0. */
uint32_t SavedGamesTaskStart(void)
{
	uint32_t eax = 0, ignored = 0;
	double f0 = 0;

	StorageDevicesEnumerate();
	SavedGamesResetSlots();
	SavedGamesTask = 2u;
	MemoryUnitUpdateDeviceChanges();
	SavedGamesTaskTicks = 0u;
	PerformanceCounterGetSeconds(&eax, &ignored, &f0);
	MEMD(SavedGamesTaskStartTime_VA) = f0;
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
	uint32_t device = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0, index = 0;
	double f0 = 0;

	esi = arg0;
	edi = arg1;
	index = edi;
	device = esi;
	SavedGamesTask = 6u;
	StorageDeviceDeleteSaveGame(device, index);
	x86_rep_stos32(edi * 0x370u + (StorageDeviceSavedGames + esi * 0x370Cu), 0u, 0xDCu);
	PerformanceCounterGetSeconds(&ignored, &ignored_2, &f0);
	MEMD(SavedGamesTaskStartTime_VA) = f0;
}

/* Resets SavedGamesScanDevice and SavedGamesScanDevicesLeft, then scans saved-game devices calling
   StorageDeviceGetPresent, StorageDeviceIsReady, StorageDeviceScanSaveGames, StorageDeviceGetFreeSpace
   and StorageDeviceGetReadBufferSize until it finds the first device to process. */
uint32_t SavedGamesScanFirstDevice(void)
{
	uint32_t device = 0, eax = 0, ebp = 0, ecx = 0, edx = 0, esi = 0;

	ecx = StorageDeviceSavedGamesCount;
	eax = 0u;
	ebp = 0u;
	SavedGamesScanDevicesLeft = ecx;
	SavedGamesScanDevice = 0u;
	if ((int32_t)ecx <= 0)
	{
		eax = ebp;
		return eax;
	}
	edx = StorageDeviceSavedGames;
	esi = 0xFFFFFFFFu;
	for (;;)
	{
		device = eax;
		MEM32(eax * 0x370Cu + edx + 0x3704u) = 0u;
		eax = StorageDeviceGetPresent(device);
		if (eax == 0u)
		{
			eax = SavedGamesScanDevice;
			edx = StorageDeviceSavedGames;
			ecx = eax * 0x370Cu + edx;
			MEM32(ecx + 0x3700u) = esi;
			MEM32(ecx + 0x3704u) = 1u;
		}
		else
		{
			device = SavedGamesScanDevice;
			eax = StorageDeviceIsReady(device);
			if (eax != 0u)
				break;
			eax = SavedGamesScanDevice;
			edx = StorageDeviceSavedGames;
			ecx = eax * 0x370Cu + edx;
			MEM32(ecx + 0x3700u) = esi;
			MEM32(ecx + 0x3704u) = 2u;
		}
		SavedGamesScanDevicesLeft = SavedGamesScanDevicesLeft - 1u;
		ecx = StorageDeviceSavedGamesCount;
		eax++;
		SavedGamesScanDevice = eax;
		if ((int32_t)ecx <= (int32_t)eax)
		{
			eax = ebp;
			return eax;
		}
	}
	device = SavedGamesScanDevice;
	StorageDeviceScanSaveGames(device);
	device = SavedGamesScanDevice;
	eax = StorageDeviceGetFreeSpace(device);
	ecx = SavedGamesScanDevice;
	edx = StorageDeviceSavedGames;
	MEM32(ecx * 0x370Cu + edx + 0x3708u) = eax;
	device = ecx;
	esi = ecx * 0x370Cu + edx;
	eax = StorageDeviceGetReadBufferSize(device);
	if (MEM32(esi + 0x3708u) < eax + 0x2E4u)
		MEM32(esi + 0x3704u) = 3u;
	eax = 1u;
	return eax;
}

/* Continues scanning from SavedGamesScanDevice, calling StorageDeviceGetPresent, StorageDeviceIsReady,
   StorageDeviceScanSaveGames, StorageDeviceGetFreeSpace and StorageDeviceGetReadBufferSize, then
   advances SavedGamesScanDevice and decrements SavedGamesScanDevicesLeft. */
uint32_t SavedGamesScanNextDevice(void)
{
	uint32_t device = 0, eax = 0, ecx = 0, edx = 0, esi = 0;

	eax = SavedGamesScanDevice;
	ecx = 0u;
	if (StorageDeviceSavedGamesCount <= (int32_t)eax)
	{
		eax = ecx;
		return eax;
	}
	edx = StorageDeviceSavedGames;
	esi = 0xFFFFFFFFu;
	for (;;)
	{
		device = eax;
		MEM32(eax * 0x370Cu + edx + 0x3704u) = 0u;
		eax = StorageDeviceGetPresent(device);
		if (eax == 0u)
		{
			eax = SavedGamesScanDevice;
			edx = StorageDeviceSavedGames;
			ecx = eax * 0x370Cu + edx;
			MEM32(ecx + 0x3700u) = esi;
			MEM32(ecx + 0x3704u) = 1u;
		}
		else
		{
			device = SavedGamesScanDevice;
			eax = StorageDeviceIsReady(device);
			if (eax != 0u)
				break;
			eax = SavedGamesScanDevice;
			edx = StorageDeviceSavedGames;
			ecx = eax * 0x370Cu + edx;
			MEM32(ecx + 0x3700u) = esi;
			MEM32(ecx + 0x3704u) = 2u;
		}
		SavedGamesScanDevicesLeft = SavedGamesScanDevicesLeft - 1u;
		ecx = StorageDeviceSavedGamesCount;
		eax++;
		SavedGamesScanDevice = eax;
		if ((int32_t)ecx <= (int32_t)eax)
		{
			eax = 0u;
			return eax;
		}
	}
	device = SavedGamesScanDevice;
	StorageDeviceScanSaveGames(device);
	device = SavedGamesScanDevice;
	eax = StorageDeviceGetFreeSpace(device);
	ecx = SavedGamesScanDevice;
	edx = StorageDeviceSavedGames;
	MEM32(ecx * 0x370Cu + edx + 0x3708u) = eax;
	device = ecx;
	esi = ecx * 0x370Cu + edx;
	eax = StorageDeviceGetReadBufferSize(device);
	if (MEM32(esi + 0x3708u) < eax + 0x2E4u)
		MEM32(esi + 0x3704u) = 3u;
	ecx = SavedGamesScanDevice + 1u;
	eax = 1u;
	SavedGamesScanDevicesLeft = SavedGamesScanDevicesLeft - 1u;
	SavedGamesScanDevice = ecx;
	return eax;
}

/* Checks one saved-game device with StorageDeviceGetPresent, StorageDeviceIsReady,
   StorageDeviceScanSaveGames, StorageDeviceGetFreeSpace and StorageDeviceGetReadBufferSize, setting the
   device status to 1, 2 or 3 and SavedGamesTask to 3 while checking. */
void SavedGamesCheckDevice(uint32_t device_index)
{
	uint32_t device = 0, eax = 0, ecx = 0, edi = 0, esi = 0;

	esi = device_index;
	device = esi;
	SavedGamesTask = 3u;
	eax = StorageDeviceGetPresent(device);
	if (eax == 0u)
	{
		eax = esi * 0x370Cu + StorageDeviceSavedGames;
		MEM32(eax + 0x3700u) = 0xFFFFFFFFu;
		MEM32(eax + 0x3704u) = 1u;
		SavedGamesTask = 0u;
		return;
	}
	edi = esi * 0x370Cu;
	device = esi;
	MEM32(edi + StorageDeviceSavedGames + 0x3704u) = 0u;
	eax = StorageDeviceIsReady(device);
	if (eax == 0u)
	{
		eax = StorageDeviceSavedGames;
		MEM32(edi + eax + 0x3700u) = 0xFFFFFFFFu;
		MEM32(edi + eax + 0x3704u) = 2u;
		SavedGamesTask = 0u;
		return;
	}
	device = esi;
	StorageDeviceScanSaveGames(device);
	device = esi;
	eax = StorageDeviceGetFreeSpace(device);
	ecx = StorageDeviceSavedGames;
	MEM32(edi + ecx + 0x3708u) = eax;
	device = esi;
	edi += ecx;
	eax = StorageDeviceGetReadBufferSize(device);
	if (eax + 0x2E4u <= MEM32(edi + 0x3708u))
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

/* sets SavedGamesScanLeft to 0, queries the storage device with StorageDeviceGetPresent and
   StorageDeviceIsReady, fills the StorageDeviceSavedGames entry for device edi with status and copied
   name/data via StorageDeviceCopyFileEntry, crt_strncpy and StorageDeviceReadSaveGame, and returns 1 if
   SavedGamesScanLeft is positive. */
uint32_t SavedGamesFillDeviceEntry(uint32_t device_index)
{
	uint32_t buffer = 0, count = 0, destination = 0, destination_2 = 0, device = 0, eax = 0, ebp = 0, esi = 0, frame = 0, ignored = 0, index = 0, save_index = 0, size = 0, source = 0;
	uint32_t t1 = 0, t2 = 0;

	g_esp = g_esp - 0x98u;
	frame = g_esp;
	device = device_index;
	SavedGamesScanLeft = 0u;
	eax = StorageDeviceGetPresent(device);
	if (eax == 0u)
	{
		eax = StorageDeviceSavedGames;
		esi = device_index * 0x370Cu;
		MEM32(esi + eax + 0x3700u) = 0xFFFFFFFFu;
		MEM32(esi + eax + 0x3704u) = 1u;
	}
	else
	{
		device = device_index;
		eax = StorageDeviceIsReady(device);
		esi = device_index * 0x370Cu;
		t1 = eax;
		eax = StorageDeviceSavedGames;
		if (t1 == 0u)
		{
			MEM32(esi + eax + 0x3700u) = 0xFFFFFFFFu;
			MEM32(esi + eax + 0x3704u) = 2u;
		}
		else
		{
			t2 = SavedGamesScanLeft;
			MEM32(esi + eax + 0x3704u) = 0u;
			if (t2 == 0x10u)
				MEM32(esi + eax + 0x3704u) = 3u;
			device = device_index;
			ebp = esi + eax;
			eax = StorageDeviceGetReadBufferSize(device);
			if (MEM32(ebp + 0x3708u) < eax + 0x2E4u)
				MEM32(ebp + 0x3704u) = 3u;
			device = device_index;
			eax = StorageDeviceGetFileCount(device);
			SavedGamesScanLeft = eax;
			MEM32(esi + StorageDeviceSavedGames + 0x3700u) = 0u;
		}
	}
	if (SavedGamesScanLeft <= 0)
	{
		eax = 0u;
		g_esp = g_esp + 0x98u;
		return eax;
	}
	destination_2 = frame;
	index = 0u;
	device = device_index;
	StorageDeviceCopyFileEntry(device, index, destination_2);
	count = 0x80u;
	source = frame;
	destination = esi + StorageDeviceSavedGames;
	x86_call(crt_strncpy, 0x0002E975u, 3, destination, source, count);
	ignored = g_edx;
	eax = StorageDeviceSavedGames;
	MEM8(esi + eax + 0x80u) = 0u;
	MEM32(esi + eax + 0x82u) = MEM32(frame + 0x8Cu);
	MEM32(esi + eax + 0x86u) = MEM32(frame + 0x90u);
	size = MEM32(frame + 0x80u);
	buffer = esi + eax + 0x8Cu;
	save_index = 0u;
	device = device_index;
	x86_call(StorageDeviceReadSaveGame_port, 0x0002E9B6u, 4, device, save_index, buffer, size);
	eax = 1u;
	g_esp = g_esp + 0x98u;
	return eax;
}

/* uses the index in StorageDeviceSavedGames[ebx]+0x3700, calls StorageDeviceCopyFileEntry, crt_strncpy
   and StorageDeviceReadSaveGame to copy the saved game name and data into the device's game slot, and
   returns 1 unless SavedGamesScanLeft is non-positive. */
uint32_t SavedGamesReadDeviceGame(uint32_t device_index)
{
	uint32_t buffer = 0, count = 0, destination = 0, destination_2 = 0, device = 0, eax = 0, edi = 0, esi = 0, frame = 0, ignored = 0, index = 0, save_index = 0, size = 0, source = 0;

	g_esp = g_esp - 0x98u;
	frame = g_esp;
	esi = device_index * 0x370Cu;
	edi = MEM32(esi + StorageDeviceSavedGames + 0x3700u);
	if (SavedGamesScanLeft <= 0)
	{
		eax = 0u;
		g_esp = g_esp + 0x98u;
		return eax;
	}
	destination = frame;
	index = edi;
	device = device_index;
	StorageDeviceCopyFileEntry(device, index, destination);
	esi += edi * 0x370u;
	count = 0x80u;
	source = frame;
	destination_2 = esi + StorageDeviceSavedGames;
	x86_call(crt_strncpy, 0x0002EA2Fu, 3, destination_2, source, count);
	ignored = g_edx;
	eax = StorageDeviceSavedGames;
	MEM8(esi + eax + 0x80u) = 0u;
	MEM32(esi + eax + 0x82u) = MEM32(frame + 0x8Cu);
	MEM32(esi + eax + 0x86u) = MEM32(frame + 0x90u);
	size = MEM32(frame + 0x80u);
	buffer = esi + eax + 0x8Cu;
	save_index = edi;
	device = device_index;
	x86_call(StorageDeviceReadSaveGame_port, 0x0002EA6Fu, 4, device, save_index, buffer, size);
	eax = 1u;
	g_esp = g_esp + 0x98u;
	return eax;
}

/* One step of the saved games' work (SavedGamesTask): takes the next storage event (StorageEventTake)
   and scans, reads, creates or clears the device's games; hands back 0 to go on or the number of the
   message to show (8 to 0xC). Every 6th call it asks the memory units for changes. */
uint32_t SavedGamesTaskUpdate(void)
{
	uint8_t ecx = 0;
	uint32_t device = 0, device_2 = 0, device_index = 0, device_index_2 = 0, device_index_3 = 0, eax = 0, ebx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, manager = 0, number = 0, result = 0, slot = 0;
	uint32_t stack = 0;
	uint32_t t1 = 0;
	double f0 = 0;

	eax = StringTableGet();
	edi = eax;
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
	device = SavedGamesEventDevice_VA;
	result = SavedGamesEventResult_VA;
	eax = StorageEventTake(result, device);
	SavedGamesEvent = eax;
	if (eax > 0xEu)
	{
		if ((uint32_t)SavedGamesTask != ebx && MEMD(SavedGamesTaskStartTime_VA) > 0.0)
		{
			PerformanceCounterGetSeconds(&ignored_3, &ignored_2, &f0);
			if (x87_round(MEMD(SavedGamesTaskStartTime_VA) + 30.0) < f0)
			{
				MEM32(SavedGamesTaskStartTime_VA) = 0u;
				MEM32(SavedGamesTaskStartTime_VA + 0x4u) = 0xBFF00000u;
				SavedGamesTask = ebx;
			}
		}
		eax = SavedGamesTask;
		return eax;
	}
	switch (eax)
	{
	case 0:
	case 3:
		t1 = SavedGamesTask;
		SavedGamesEventSeen = 1u;
		if (t1 != 2u)
		{
			if ((uint32_t)SavedGamesTask != ebx && MEMD(SavedGamesTaskStartTime_VA) > 0.0)
			{
				PerformanceCounterGetSeconds(&ignored_3, &ignored_2, &f0);
				if (x87_round(MEMD(SavedGamesTaskStartTime_VA) + 30.0) < f0)
				{
					MEM32(SavedGamesTaskStartTime_VA) = 0u;
					MEM32(SavedGamesTaskStartTime_VA + 0x4u) = 0xBFF00000u;
					SavedGamesTask = ebx;
				}
			}
			eax = SavedGamesTask;
			return eax;
		}
		eax = SavedGamesScanFirstDevice();
		if (eax != 0u)
		{
			if ((uint32_t)SavedGamesTask != ebx && MEMD(SavedGamesTaskStartTime_VA) > 0.0)
			{
				PerformanceCounterGetSeconds(&ignored_3, &ignored_2, &f0);
				if (x87_round(MEMD(SavedGamesTaskStartTime_VA) + 30.0) < f0)
				{
					MEM32(SavedGamesTaskStartTime_VA) = 0u;
					MEM32(SavedGamesTaskStartTime_VA + 0x4u) = 0xBFF00000u;
					SavedGamesTask = ebx;
				}
			}
			eax = SavedGamesTask;
			return eax;
		}
		MEM32(SavedGamesTaskStartTime_VA) = 0u;
		MEM32(SavedGamesTaskStartTime_VA + 0x4u) = 0xBFF00000u;
		SavedGamesTask = ebx;
		eax = SavedGamesTask;
		return eax;
	case 11:
		device_index = SavedGamesEventDevice;
		SavedGamesEventSeen = ebx;
		SavedGamesCheckDevice(device_index);
		if ((uint32_t)SavedGamesTask != ebx && MEMD(SavedGamesTaskStartTime_VA) > 0.0)
		{
			PerformanceCounterGetSeconds(&ignored_3, &ignored_2, &f0);
			if (x87_round(MEMD(SavedGamesTaskStartTime_VA) + 30.0) < f0)
			{
				MEM32(SavedGamesTaskStartTime_VA) = 0u;
				MEM32(SavedGamesTaskStartTime_VA + 0x4u) = 0xBFF00000u;
				SavedGamesTask = ebx;
			}
		}
		eax = SavedGamesTask;
		return eax;
	case 12:
		device_index = SavedGamesEventDevice;
		SavedGamesClearDevice(device_index);
		if ((uint32_t)SavedGamesTask != ebx && MEMD(SavedGamesTaskStartTime_VA) > 0.0)
		{
			PerformanceCounterGetSeconds(&ignored_3, &ignored_2, &f0);
			if (x87_round(MEMD(SavedGamesTaskStartTime_VA) + 30.0) < f0)
			{
				MEM32(SavedGamesTaskStartTime_VA) = 0u;
				MEM32(SavedGamesTaskStartTime_VA + 0x4u) = 0xBFF00000u;
				SavedGamesTask = ebx;
			}
		}
		eax = SavedGamesTask;
		return eax;
	case 5:
		device_index_2 = SavedGamesEventDevice;
		eax = SavedGamesFillDeviceEntry(device_index_2);
		if (eax != 0u)
		{
			if ((uint32_t)SavedGamesTask != ebx && MEMD(SavedGamesTaskStartTime_VA) > 0.0)
			{
				PerformanceCounterGetSeconds(&ignored_3, &ignored_2, &f0);
				if (x87_round(MEMD(SavedGamesTaskStartTime_VA) + 30.0) < f0)
				{
					MEM32(SavedGamesTaskStartTime_VA) = 0u;
					MEM32(SavedGamesTaskStartTime_VA + 0x4u) = 0xBFF00000u;
					SavedGamesTask = ebx;
				}
			}
			eax = SavedGamesTask;
			return eax;
		}
		if ((uint32_t)SavedGamesTask != 2u)
		{
			SavedGamesTask = ebx;
			eax = SavedGamesTask;
			return eax;
		}
		edx = SavedGamesScanDevice + 1u;
		SavedGamesScanDevicesLeft = SavedGamesScanDevicesLeft - 1u;
		SavedGamesScanDevice = edx;
		eax = SavedGamesScanNextDevice();
		if (eax == 0u)
		{
			SavedGamesTask = ebx;
			eax = ebx;
			return eax;
		}
		if ((uint32_t)SavedGamesTask != ebx && MEMD(SavedGamesTaskStartTime_VA) > 0.0)
		{
			PerformanceCounterGetSeconds(&ignored_3, &ignored_2, &f0);
			if (x87_round(MEMD(SavedGamesTaskStartTime_VA) + 30.0) < f0)
			{
				MEM32(SavedGamesTaskStartTime_VA) = 0u;
				MEM32(SavedGamesTaskStartTime_VA + 0x4u) = 0xBFF00000u;
				SavedGamesTask = ebx;
			}
		}
		eax = SavedGamesTask;
		return eax;
	case 6:
		if ((int32_t)ebx < SavedGamesScanLeft)
		{
			eax = SavedGamesEventDevice * 0x370Cu + StorageDeviceSavedGames + 0x3700u;
			MEM32(eax) = MEM32(eax) + 1u;
			SavedGamesScanLeft = SavedGamesScanLeft - 1u;
		}
		device_index_3 = SavedGamesEventDevice;
		eax = SavedGamesReadDeviceGame(device_index_3);
		if (eax == 0u)
		{
			if ((uint32_t)SavedGamesTask != 2u)
			{
				SavedGamesTask = 0u;
				eax = SavedGamesTask;
				return eax;
			}
			edx = SavedGamesScanDevice + 1u;
			SavedGamesScanDevicesLeft = SavedGamesScanDevicesLeft - 1u;
			SavedGamesScanDevice = edx;
			eax = SavedGamesScanNextDevice();
			if (eax == 0u)
			{
				SavedGamesTask = 0u;
				eax = SavedGamesTask;
				return eax;
			}
		}
		ebx = 0u;
		if ((uint32_t)SavedGamesTask != ebx && MEMD(SavedGamesTaskStartTime_VA) > 0.0)
		{
			PerformanceCounterGetSeconds(&ignored_3, &ignored_2, &f0);
			if (x87_round(MEMD(SavedGamesTaskStartTime_VA) + 30.0) < f0)
			{
				MEM32(SavedGamesTaskStartTime_VA) = 0u;
				MEM32(SavedGamesTaskStartTime_VA + 0x4u) = 0xBFF00000u;
				SavedGamesTask = ebx;
			}
		}
		eax = SavedGamesTask;
		return eax;
	case 14:
		esi = MEM32(SavedGamesEventDevice * 0x370Cu + StorageDeviceSavedGames + 0x3700u);
		number = 0x7EFu;
		manager = edi;
		vcStringManagerGetText(manager, number, &eax, &ignored, &ignored_2);
		edi = StorageDeviceSavedGames;
		edx = esi * 0x370u;
		esi = SavedGamesEventDevice * 0x370Cu + edx + edi + 0x94u;
		do
		{
			ecx = MEM8(eax);
			MEM8(esi) = ecx;
			esi++;
			eax++;
		} while (ecx != ebx);
		MEM32(SavedGamesEventDevice * 0x370Cu + edx + edi + 0x2E4u) = 0xFFFFFFFFu;
		if ((int32_t)ebx < SavedGamesScanLeft)
		{
			eax = SavedGamesEventDevice * 0x370Cu + edi + 0x3700u;
			MEM32(eax) = MEM32(eax) + 1u;
			SavedGamesScanLeft = SavedGamesScanLeft - 1u;
		}
		device_index_3 = SavedGamesEventDevice;
		eax = SavedGamesReadDeviceGame(device_index_3);
		if (eax != 0u)
		{
			ebx = 0u;
			if ((uint32_t)SavedGamesTask != ebx && MEMD(SavedGamesTaskStartTime_VA) > 0.0)
			{
				PerformanceCounterGetSeconds(&ignored_3, &ignored_2, &f0);
				if (x87_round(MEMD(SavedGamesTaskStartTime_VA) + 30.0) < f0)
				{
					MEM32(SavedGamesTaskStartTime_VA) = 0u;
					MEM32(SavedGamesTaskStartTime_VA + 0x4u) = 0xBFF00000u;
					SavedGamesTask = ebx;
				}
			}
			eax = SavedGamesTask;
			return eax;
		}
		if ((uint32_t)SavedGamesTask != 2u)
		{
			SavedGamesTask = 0u;
			eax = SavedGamesTask;
			return eax;
		}
		edx = SavedGamesScanDevice + 1u;
		SavedGamesScanDevicesLeft = SavedGamesScanDevicesLeft - 1u;
		SavedGamesScanDevice = edx;
		eax = SavedGamesScanNextDevice();
		if (eax == 0u)
		{
			SavedGamesTask = 0u;
			eax = SavedGamesTask;
			return eax;
		}
		ebx = 0u;
		if ((uint32_t)SavedGamesTask != ebx && MEMD(SavedGamesTaskStartTime_VA) > 0.0)
		{
			PerformanceCounterGetSeconds(&ignored_3, &ignored_2, &f0);
			if (x87_round(MEMD(SavedGamesTaskStartTime_VA) + 30.0) < f0)
			{
				MEM32(SavedGamesTaskStartTime_VA) = 0u;
				MEM32(SavedGamesTaskStartTime_VA + 0x4u) = 0xBFF00000u;
				SavedGamesTask = ebx;
			}
		}
		eax = SavedGamesTask;
		return eax;
	case 7:
		stack = SavedGamesEventDevice;
		device_2 = stack;
		StorageDeviceScanSaveGames(device_2);
		device_index = SavedGamesEventDevice;
		SavedGamesCheckDevice(device_index);
		if ((uint32_t)SavedGamesTask != ebx && MEMD(SavedGamesTaskStartTime_VA) > 0.0)
		{
			PerformanceCounterGetSeconds(&ignored_3, &ignored_2, &f0);
			if (x87_round(MEMD(SavedGamesTaskStartTime_VA) + 30.0) < f0)
			{
				MEM32(SavedGamesTaskStartTime_VA) = 0u;
				MEM32(SavedGamesTaskStartTime_VA + 0x4u) = 0xBFF00000u;
				SavedGamesTask = ebx;
			}
		}
		eax = SavedGamesTask;
		return eax;
	case 8:
		if ((uint32_t)SavedGamesTask == 4u)
		{
			slot = 0xFFFFFFFFu;
			device_2 = SavedGamesEventDevice;
			StorageDeviceCreateSaveGame(ebx, device_2, slot);
			if ((uint32_t)SavedGamesTask != ebx && MEMD(SavedGamesTaskStartTime_VA) > 0.0)
			{
				PerformanceCounterGetSeconds(&ignored_3, &ignored_2, &f0);
				if (x87_round(MEMD(SavedGamesTaskStartTime_VA) + 30.0) < f0)
				{
					MEM32(SavedGamesTaskStartTime_VA) = 0u;
					MEM32(SavedGamesTaskStartTime_VA + 0x4u) = 0xBFF00000u;
					SavedGamesTask = ebx;
				}
			}
			eax = SavedGamesTask;
			return eax;
		}
		stack = SavedGamesEventDevice;
		device_2 = stack;
		StorageDeviceScanSaveGames(device_2);
		device_index = SavedGamesEventDevice;
		SavedGamesCheckDevice(device_index);
		if ((uint32_t)SavedGamesTask != ebx && MEMD(SavedGamesTaskStartTime_VA) > 0.0)
		{
			PerformanceCounterGetSeconds(&ignored_3, &ignored_2, &f0);
			if (x87_round(MEMD(SavedGamesTaskStartTime_VA) + 30.0) < f0)
			{
				MEM32(SavedGamesTaskStartTime_VA) = 0u;
				MEM32(SavedGamesTaskStartTime_VA + 0x4u) = 0xBFF00000u;
				SavedGamesTask = ebx;
			}
		}
		eax = SavedGamesTask;
		return eax;
	case 13:
		device_index = SavedGamesEventDevice;
		SavedGamesClearDevice(device_index);
		SavedGamesTask = ebx;
		MEM32(SavedGamesTaskStartTime_VA) = 0u;
		MEM32(SavedGamesTaskStartTime_VA + 0x4u) = 0xBFF00000u;
		eax = 8u;
		return eax;
	case 1:
		eax = SavedGamesTask - 1u;
		if (eax > 5u)
		{
			MEM32(SavedGamesTaskStartTime_VA) = 0u;
			MEM32(SavedGamesTaskStartTime_VA + 0x4u) = 0xBFF00000u;
			SavedGamesTask = ebx;
			eax = SavedGamesTask;
			return eax;
		}
		switch (eax)
		{
		case 0:
		case 1:
		case 2:
			SavedGamesTask = ebx;
			MEM32(SavedGamesTaskStartTime_VA) = 0u;
			MEM32(SavedGamesTaskStartTime_VA + 0x4u) = 0xBFF00000u;
			eax = 0xAu;
			return eax;
		case 4:
			SavedGamesTask = ebx;
			MEM32(SavedGamesTaskStartTime_VA) = 0u;
			MEM32(SavedGamesTaskStartTime_VA + 0x4u) = 0xBFF00000u;
			eax = 0xBu;
			return eax;
		case 5:
			SavedGamesTask = ebx;
			MEM32(SavedGamesTaskStartTime_VA) = 0u;
			MEM32(SavedGamesTaskStartTime_VA + 0x4u) = 0xBFF00000u;
			eax = 0xCu;
			return eax;
		case 3:
			SavedGamesTask = ebx;
			MEM32(SavedGamesTaskStartTime_VA) = 0u;
			MEM32(SavedGamesTaskStartTime_VA + 0x4u) = 0xBFF00000u;
			eax = 9u;
			return eax;
		}
		break;
	case 2:
	case 9:
	case 10:
		if ((uint32_t)SavedGamesTask != ebx && MEMD(SavedGamesTaskStartTime_VA) > 0.0)
		{
			PerformanceCounterGetSeconds(&ignored_3, &ignored_2, &f0);
			if (x87_round(MEMD(SavedGamesTaskStartTime_VA) + 30.0) < f0)
			{
				MEM32(SavedGamesTaskStartTime_VA) = 0u;
				MEM32(SavedGamesTaskStartTime_VA + 0x4u) = 0xBFF00000u;
				SavedGamesTask = ebx;
			}
		}
		eax = SavedGamesTask;
		return eax;
	case 4:
		SavedGamesTask = ebx;
		eax = SavedGamesTask;
		return eax;
	}
	unreachable();
}

/* returns the status field at offset 0x3704 of the StorageDeviceSavedGames entry for device
   device_index. */
uint32_t SavedGamesGetDeviceStatus(uint32_t device_index)
{
	uint32_t eax = 0;

	eax = MEM32(device_index * 0x370Cu + StorageDeviceSavedGames + 0x3704u);
	return eax;
}

/* How many saved games the device's list holds. */
uint32_t SavedGamesGetDeviceGameCount(uint32_t device_index)
{
	uint32_t eax = 0;

	eax = MEM32(device_index * 0x370Cu + StorageDeviceSavedGames + 0x3700u);
	return eax;
}

/* The free space of a storage device's list. */
uint32_t SavedGamesGetDeviceFreeSpace(uint32_t device)
{
	uint32_t eax = 0;

	eax = MEM32(device * 0x370Cu + StorageDeviceSavedGames + 0x3708u);
	return eax;
}

/* copies 0xDC dwords from the saved game entry at StorageDeviceSavedGames[device] + slot*0x370 into
   0x1EA288 and sets SavedGameDevice to device. */
void SavedGameLoad(uint32_t device, uint32_t slot)
{
	uint32_t eax = 0;

	eax = device;
	x86_rep_movs32(SavedGameLoadedFileName_VA, slot * 0x370u + (StorageDeviceSavedGames + eax * 0x370Cu), 0xDCu);
	SavedGameDevice = eax;
}

/* returns the pointer to the saved game entry at StorageDeviceSavedGames[device] + slot*0x370. */
uint32_t SavedGameGetEntry(uint32_t device, uint32_t slot)
{
	uint32_t eax = 0;

	eax = slot * 0x370u + (StorageDeviceSavedGames + device * 0x370Cu);
	return eax;
}

/* returns the constant address 0x1EA31C, the buffer that SavedGameSetName copies a saved game name into. */
uint32_t SavedGameGetNameBuffer(void)
{
	uint32_t eax = 0;

	eax = SavedGameName_VA;
	return eax;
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
	uint32_t eax = 0;

	eax = level;
	SavedGameFinished(eax) = finished;
	SavedGameLastLevel = eax;
}

/* Applies the loaded save block at 0x1EA288 by setting every level's finished flag with
   LevelSetFinished, calling LevelUnlock for finished campaign levels 0x3B-0x49, restoring the
   vibration/award/difficulty settings, and only applying the later settings when the progress counter at
   0x1EA33C reaches the required value. */
void SavedGameDataApply(void)
{
	uint32_t count = 0, eax = 0, edx = 0, esi = 0, finished = 0, kept = 0, level = 0, level_index = 0, music_volume = 0, sound_volume = 0, stat_index = 0, sum = 0;

	esi = 0u;
	do
	{
		finished = SavedGameFinished(esi);
		level = esi;
		LevelSetFinished(level, finished);
		if ((int32_t)esi >= 0x3B && (int32_t)esi <= 0x49 && (uint32_t)SavedGameFinished(esi) != 0u)
		{
			level_index = esi;
			LevelUnlock(level_index);
		}
		esi++;
	} while ((int32_t)esi < 0x4B);
	esi = 0u;
	do
	{
		count = MEM32(esi + SavedGameStats_VA);
		sum = 0u;
		stat_index = MEM32(esi + SavedStatIds_VA);
		StatsSetValue(stat_index, sum, count);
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
	music_volume = SavedGameMusicVolume;
	GameSettingsSetMusicVolume(music_volume);
	sound_volume = SavedGameSoundVolume;
	GameSettingsSetSoundVolume(sound_volume);
	kept = VibrationOn;
	GameSettingsSetVibrationKept(kept);
	edx = SavedGameSubtitles;
	Difficulty = SavedGameDifficulty;
	eax = SavedGameVersion;
	SubtitlesOn = edx;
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
	edx = SavedGameInvertSniper;
	ControlsInvertFlight = SavedGameInvertFlight;
	ControlsInvertSniper = edx;
}

/* Captures the current game state into the save block after calling StatsSlotValuesRestoreOrAllocate,
   storing VibrationOn, the values returned by GameSettingsGetMusicVolume and GameSettingsGetSoundVolume,
   Difficulty, and the settings at 0x1B7710, 0x1BC49C and 0x1BC4A0. */
void SavedGameDataCapture(void)
{
	uint32_t allocate = 0, eax = 0, ecx = 0, edx = 0;

	allocate = 1u;
	StatsSlotValuesRestoreOrAllocate(allocate);
	SavedGameVibration = VibrationOn;
	eax = GameSettingsGetMusicVolume();
	SavedGameMusicVolume = eax;
	eax = GameSettingsGetSoundVolume();
	ecx = SubtitlesOn;
	edx = Difficulty;
	SavedGameSoundVolume = eax;
	eax = ControlsInvertFlight;
	SavedGameSubtitles = ecx;
	ecx = ControlsInvertSniper;
	SavedGameDifficulty = edx;
	SavedGameInvertFlight = eax;
	SavedGameInvertSniper = ecx;
}

/* Marks a paint design earned (PaintDesignsEarned). */
void PaintDesignEarn(uint32_t design)
{
	uint32_t eax = 0;

	eax = design;
	if ((int32_t)eax >= 0 && (int32_t)eax < 0xB)
		PaintDesignsEarned(eax) = 1u;
}

/* Whether a paint design is earned (PaintDesignsEarned); 0 for a number out of 0 to 10. */
uint32_t PaintDesignIsEarned(uint32_t design)
{
	uint32_t eax = 0;

	eax = design;
	if ((int32_t)eax < 0 || (int32_t)eax >= 0xB)
	{
		eax = 0u;
		return eax;
	}
	eax = PaintDesignsEarned(eax);
	return eax;
}

/* An award's rank in AwardRanks, 0 for one not won up to 3, and 0 for a number out of 0 to 18; 3 for
   every one under WHERESMAX's cheat (Cheats' 0x2000). */
uint32_t AwardRank(uint32_t award)
{
	uint32_t eax = 0;

	eax = Cheats;
	if (((eax >> 8) & 0x20u) != 0u)
	{
		eax = (eax & ~0xFFFFu) | 3u;
		return eax;
	}
	eax = award;
	if ((int32_t)eax < 0 || (int32_t)eax >= 0x13)
	{
		eax &= ~0xFFFFu;
		return eax;
	}
	eax = (eax & ~0xFFFFu) | (uint16_t)AwardRanks(eax);
	return eax;
}

/* Increments AwardRanks for the given award slot when its value is below 3 and returns 1, otherwise
   returns 0. */
uint32_t AwardRankIncrement(uint32_t award)
{
	uint16_t eax = 0;
	uint32_t eax_2 = 0, ecx = 0;

	ecx = award;
	if ((int32_t)ecx >= 0 && (int32_t)ecx < 0x13)
	{
		eax = (uint16_t)AwardRanks(ecx);
		if (eax != 3u)
		{
			AwardRanks(ecx) = eax + 1u;
			eax_2 = 1u;
			return eax_2;
		}
	}
	eax_2 = 0u;
	return eax_2;
}

/* After a won mission keeps in SavedGameVeritechUsed the veritech choice it was won with: the first one,
   or 0 once a later one differs. */
void SavedGameRecordVeritechUsed(uint32_t unlock)
{
	uint16_t eax = 0;
	uint32_t ecx = 0;

	eax = (uint16_t)SavedGameVeritechUsed;
	ecx = unlock;
	if (eax != 0xFFFFu)
	{
		SavedGameVeritechUsed = 0u;
		if ((uint32_t)(int16_t)eax == ecx)
			SavedGameVeritechUsed = ecx;
		return;
	}
	SavedGameVeritechUsed = ecx;
}

/* Promotes the pilot: keeps the rank given when it is above the one saved and hands back 1, else 0
   (AwardCheckUnlocks, 1 to 5 after five missions). */
uint32_t PilotRankRaise(uint16_t value)
{
	uint16_t eax = 0;
	uint32_t eax_2 = 0;

	eax = (uint16_t)value;
	if ((int16_t)eax <= SavedGamePilotRank)
	{
		eax_2 = 0u;
		return eax_2;
	}
	SavedGamePilotRank = eax;
	eax_2 = 1u;
	return eax_2;
}

/* The pilot's rank in the saved game, 0 to 5. */
uint32_t PilotRankGet(uint32_t eax)
{
	eax = (eax & ~0xFFFFu) | (uint16_t)SavedGamePilotRank;
	return eax;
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
	uint32_t eax = 0;

	eax = mask;
	Cheats = Cheats | eax;
	return eax;
}

/* Turns every cheat off. */
void CheatsClear(void)
{
	Cheats = 0u;
}

/* Copies Cheats to CheatsKept. */
uint32_t CheatsKeep(void)
{
	uint32_t eax = 0;

	eax = Cheats;
	CheatsKept = eax;
	return eax;
}

/* Copies CheatsKept back to Cheats. */
uint32_t CheatsRestore(void)
{
	uint32_t eax = 0;

	eax = CheatsKept;
	Cheats = eax;
	return eax;
}

/* Lists a device's saved games again: empties the slots, updates the storage devices
   (MemoryUnitUpdateDeviceChanges), takes the storage events that are waiting for up to the time at
   0x18F950, then checks the device (SavedGamesCheckDevice). */
void SavedGamesRescan(uint32_t arg0)
{
	uint32_t device = 0, device_index = 0, eax = 0, frame = 0, ignored = 0, ignored_2 = 0, result = 0;
	uint32_t saved_arg0 = 0;
	double f0 = 0;

	g_esp = g_esp - 8u;
	frame = g_esp;
	saved_arg0 = arg0;
	SavedGamesResetSlots();
	MemoryUnitUpdateDeviceChanges();
	PerformanceCounterGetSeconds(&ignored, &ignored_2, &f0);
	MEMD(SavedGamesTaskStartTime_VA) = f0;
	device = frame;
	result = frame + 4u;
	eax = StorageEventTake(result, device);
	if (eax != 0u)
	{
		do
		{
			PerformanceCounterGetSeconds(&ignored, &ignored_2, &f0);
			if (x87_round(MEMD(SavedGamesTaskStartTime_VA) + 30.0) < f0)
				break;
			device = frame;
			result = frame + 4u;
			eax = StorageEventTake(result, device);
		} while (eax != 0u);
	}
	device_index = saved_arg0;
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
	uint32_t finished = 0, level = 0, level_index = 0;

	x86_rep_stos32(SavedGameLoadedFileName_VA, 0u, 0xDCu);
	level = 0x3Bu;
	SavedGameFinished(59) = 1u;
	finished = 1u;
	LevelSetFinished(level, finished);
	level_index = 0x3Bu;
	LevelUnlock(level_index);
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
	uint32_t count = 0, eax = 0, ignored = 0, size = 0;

	eax = StorageDeviceGetCount();
	size = 0x370Cu;
	count = eax;
	StorageDeviceSavedGamesCount = eax;
	g_edx = edx;
	x86_call(crt_calloc, 0x0002F4B5u, 2, count, size);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	StorageDeviceSavedGames = eax;
	if (eax == 0u)
		return eax;
	SavedGamesResetSlots();
	CampaignProgressReset();
	eax = 0u;
	do
	{
		ecx = MEM8(eax + JACKText_VA);
		MEM8(eax + SavedGameName_VA) = ecx;
		eax++;
	} while (ecx != 0u);
	eax = 1u;
	return eax;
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
	uint32_t arg2 = 0, eax = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, manager = 0, mode = 0, number = 0, parent = 0, screen = 0, size = 0, text = 0;
	uint32_t stack_28 = 0, saved_checking = 0;
	uint64_t stack_C = 0, stack = 0;
	double f0 = 0, ignored64 = 0;

	saved_checking = checking;
	eax = StringTableGet();
	size = 0x41800000u;
	esi = eax;
	x86_call(vcTextSetSize_entry, 0x000BB49Bu, 1, size);
	ignored = g_eax;
	ignored64 = x87_pop();
	if (saved_checking == 0u)
		stack_28 = 0x4B7u;
	else
		stack_28 = 0x7FEu;
	manager = esi;
	number = stack_28;
	vcStringManagerGetText(manager, number, &eax, &ignored_2, &ignored_3);
	text = eax;
	parent = 0u;
	arg2 = 4u;
	mode = 0u;
	eax = ScreenCreateTextObjectFromEntity(parent, text, arg2, mode);
	esi = eax;
	screen = esi;
	GameFrameRender(0u, screen);
	screen = esi;
	GameFrameRender(ignored_4, screen);
	PerformanceCounterGetSeconds(&ignored, &ignored_3, &f0);
	stack = double_to_bits(f0);
	do
	{
		eax = SavedGamesTaskUpdate();
	} while (eax != 0u);
	if (esi != 0u)
	{
		stack = double_to_bits(x87_round(double_from_bits(stack) + 3.0));
		PerformanceCounterGetSeconds(&ignored, &ignored_3, &f0);
		if (f0 < double_from_bits(stack))
		{
			do
			{
				PerformanceCounterGetSeconds(&ignored, &ignored_3, &f0);
				stack_C = double_to_bits(f0);
				SoundUpdate(&ignored, &ignored_3);
			} while (double_from_bits(stack_C) < double_from_bits(stack));
		}
	}
	handle = esi;
	GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
}

/* Calls SavedGamesGetDeviceStatus(0) and, when it returns 1, calls ConfirmDialogScreenGetOpenHandle and
   ScreenSetModalResult with that handle and 1. */
uint32_t SavedGamesCheckDeviceAndContinue(void)
{
	uint32_t device_index = 0, eax = 0, result = 0, screen = 0;
	uint32_t saved_eax = 0;

	SavedGamesTaskUpdate();
	device_index = 0u;
	eax = SavedGamesGetDeviceStatus(device_index);
	if (eax == 1u)
	{
		saved_eax = eax;
		eax = ConfirmDialogScreenGetOpenHandle();
		screen = eax;
		result = saved_eax;
		eax = ScreenSetModalResult(screen, result);
	}
	return eax;
}

/* Writes the name of the screen's storage device (its drive letter's name, or the text of its number) in
   the screen's label, and the "unformatted" text when the device's status is 2. */
void SavedGamesScreenUpdateDeviceLabel(uint32_t screen, uint32_t arg1)
{
	uint32_t zero = 0;
	uint8_t ecx_2 = 0;
	uint32_t alignment = 0, clear_length = 0, device = 0, device_index = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, element_handle = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, manager = 0, name = 0, number = 0, object_handle = 0, text = 0, text_number = 0;
	uint32_t saved_arg1 = 0, saved_screen = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 0x104u;
	frame = g_esp;
	saved_screen = screen;
	saved_arg1 = arg1;
	eax = StringTableGet();
	edx = screen;
	ebx = eax;
	if (MEM32(edx + 0x16Cu) == 0u)
	{
		g_esp = g_esp + 0x104u;
		return;
	}
	MEM16(frame) = 0u;
	edi = frame + 2u;
	x86_rep_stos32(edi, 0u, 0x3Fu);
	ecx = MEM32(edx + 0x124u);
	MEM16(edi + 0xFCu) = 0u;
	name = frame;
	device = ecx;
	StorageDeviceGetDriveLetterName(device, name);
	esi = frame;
	t1 = x86_repe_cmps8(esi, 0x1A3700u, 1u);
	zero = MEM8(esi + (t1 - 1u)) == MEM8(0x1A3700u + (t1 - 1u));
	edi = saved_screen;
	eax = MEM32(edi + 0x124u);
	if (zero == 0u)
	{
		if (eax != 0u)
		{
			eax = frame;
			edx = eax + 1u;
			do
			{
				ecx_2 = MEM8(eax);
				eax++;
			} while (ecx_2 != 0u);
			if (eax - edx > 0xBu)
			{
				number = 0x4CBu;
				manager = ebx;
				MEM8(frame + 0xBu) = ecx_2;
				vcStringManagerGetText(manager, number, &eax, &ignored, &ignored_2);
				edx = eax;
				do
				{
					ecx_2 = MEM8(eax);
					eax++;
				} while (ecx_2 != 0u);
				eax -= edx;
				edi = frame - 1u;
				do
				{
					ecx_2 = MEM8(edi + 1u);
					edi++;
				} while (ecx_2 != 0u);
				ecx = eax >> 2;
				esi = edx;
				x86_rep_movs32(edi, esi, ecx);
				x86_rep_movs8(edi + ecx * 4u, esi + ecx * 4u, eax & 3u);
				edi = saved_screen;
			}
		}
		else
		{
			number = SavedGamesDeviceNameTexts(0);
			manager = ebx;
			vcStringManagerGetText(manager, number, &eax, &ignored, &ignored_2);
			edx = frame;
			do
			{
				ecx_2 = MEM8(eax);
				MEM8(edx) = ecx_2;
				edx++;
				eax++;
			} while (ecx_2 != 0u);
		}
	}
	else if (eax == 0u)
	{
		number = SavedGamesDeviceNameTexts(0);
		manager = ebx;
		vcStringManagerGetText(manager, number, &eax, &ignored, &ignored_2);
		edx = frame;
		do
		{
			ecx_2 = MEM8(eax);
			MEM8(edx) = ecx_2;
			edx++;
			eax++;
		} while (ecx_2 != 0u);
	}
	else
	{
		number = 0x4CCu;
		manager = ebx;
		vcStringManagerGetText(manager, number, &eax, &ignored, &ignored_2);
		edx = frame;
		do
		{
			ecx_2 = MEM8(eax);
			MEM8(edx) = ecx_2;
			edx++;
			eax++;
		} while (ecx_2 != 0u);
		number = SavedGamesDeviceNameTexts(MEM32(edi + 0x124u));
		manager = ebx;
		vcStringManagerGetText(manager, number, &eax, &ignored, &ignored_2);
		edx = eax;
		do
		{
			ecx_2 = MEM8(eax);
			eax++;
		} while (ecx_2 != 0u);
		eax -= edx;
		edi = frame - 1u;
		do
		{
			ecx_2 = MEM8(edi + 1u);
			edi++;
		} while (ecx_2 != 0u);
		ecx = eax >> 2;
		esi = edx;
		x86_rep_movs32(edi, esi, ecx);
		x86_rep_movs8(edi + ecx * 4u, esi + ecx * 4u, eax & 3u);
		edi = saved_screen;
	}
	element_handle = MEM32(edi + 0x16Cu);
	eax = TextLabelElementGetText(element_handle);
	alignment = 2u;
	text = frame;
	object_handle = MEM32(edi + 0x16Cu);
	esi = eax;
	TextLabelElementSetString(object_handle, text, alignment);
	if (saved_arg1 != 0u)
	{
		alignment = 2u;
		text = frame;
		object_handle = MEM32(edi + 0x16Cu);
		TextLabelElementSetString(object_handle, text, alignment);
	}
	else
	{
		element_handle = MEM32(edi + 0x16Cu);
		eax = TextLabelElementGetText(element_handle);
		if (esi != eax)
		{
			alignment = 2u;
			text = frame;
			object_handle = MEM32(edi + 0x16Cu);
			TextLabelElementSetString(object_handle, text, alignment);
			device_index = MEM32(edi + 0x124u);
			eax = SavedGamesGetDeviceStatus(device_index);
			if (eax == 2u)
			{
				alignment = 0x10u;
				text_number = 0x4CEu;
				element_handle = MEM32(edi + 0x138u);
				TextLabelElementSetText(element_handle, text_number, alignment, &ignored_3, &ignored);
			}
			g_esp = g_esp + 0x104u;
			return;
		}
		clear_length = 0u;
		element_handle = MEM32(edi + 0x16Cu);
		ScreenElementRefreshTextLength(element_handle, clear_length);
	}
	device_index = MEM32(edi + 0x124u);
	eax = SavedGamesGetDeviceStatus(device_index);
	if (eax == 2u)
	{
		alignment = 0x10u;
		text_number = 0x4CEu;
		element_handle = MEM32(edi + 0x138u);
		TextLabelElementSetText(element_handle, text_number, alignment, &ignored_3, &ignored);
	}
	g_esp = g_esp + 0x104u;
}

/* Refreshes the saved games list UI by calling SavedGamesGetDeviceStatus and
   SavedGamesGetDeviceGameCount, filling entries via SavedGameGetEntry, formatting times with
   TimeFormat12HourString, and setting text with TextLabelElementSetText. */
void SavedGamesListRefresh(uint32_t *p_ebx, uint32_t *p_load_screen)
{
	uint32_t load_screen = *p_load_screen;
	uint32_t zero = 0;
	uint8_t ecx = 0, kind = 0;
	uint32_t alignment = 0, arg1 = 0, buffer = 0, clear_length = 0, count = 0, datetime = 0, device = 0, device_index = 0, eax = 0, ebp = 0, ebx = 0, ecx_2 = 0, edi = 0, edx = 0, element_handle = 0, frame = 0, icons = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, index = 0, level_index = 0, list = 0, name = 0, object_handle = 0, out = 0, overlays = 0, screen = 0, search_handle = 0, slot = 0, text = 0, text_2 = 0, text_number = 0, texts = 0, visible = 0;
	uint32_t saved_eax = 0, saved_ebp = 0, saved_ebx = 0, stack_21C = 0, stack = 0;

	g_esp = g_esp - 0x204u;
	frame = g_esp;
	MEM32(frame + 4u) = LoadGameScreen_selection(load_screen);
	MEM32(frame) = 0u;
	eax = StringTableGet();
	device_index = LoadGameScreen_device(load_screen);
	saved_eax = eax;
	eax = SavedGamesGetDeviceGameCount(device_index);
	ebp = eax;
	device_index = LoadGameScreen_device(load_screen);
	saved_ebp = ebp;
	eax = SavedGamesGetDeviceStatus(device_index);
	edi = eax;
	if ((int32_t)ebp > 0)
	{
		arg1 = 0u;
		screen = load_screen;
		SavedGamesScreenUpdateDeviceLabel(screen, arg1);
		eax = LoadGameScreen_confirm_label(load_screen);
		if (eax != 0u)
		{
			visible = 1u;
			element_handle = eax;
			ScreenElementSetVisible(element_handle, visible, &ignored, &ignored_2);
		}
		eax = LoadGameScreen_load_label(load_screen);
		if (eax != 0u)
		{
			visible = 1u;
			element_handle = eax;
			ScreenElementSetVisible(element_handle, visible, &ignored, &ignored_2);
		}
		edi = 0u;
		if ((int32_t)ebp > 0)
		{
			saved_ebx = *p_ebx;
			ebx = load_screen + 0x180u;
			do
			{
				if ((int32_t)edi >= 0x20)
					break;
				slot = edi;
				device = LoadGameScreen_device(load_screen);
				eax = SavedGameGetEntry(device, slot);
				ebp = eax;
				eax = ebp + 0x94u;
				edx = frame + 8u - eax;
				do
				{
					ecx = MEM8(eax);
					MEM8(edx + eax) = ecx;
					eax++;
				} while (ecx != 0u);
				datetime = ebp + 0x82u;
				edx = frame + 8u;
				buffer = edx;
				TimeFormat12HourString(edx, buffer, datetime);
				text = frame + 8u;
				object_handle = saved_eax;
				eax = vcObjectCacheFindStringEntryIndex(object_handle, text);
				MEM32(frame + 0x84u + edi * 4u) = eax;
				if (eax == 0xFFFFFFFFu)
				{
					search_handle = saved_eax;
					eax = vcGenerateUniqueRandomName(search_handle);
					name = eax;
					object_handle = saved_eax;
					text_2 = frame + 8u;
					ObjectAddString(object_handle, name, text_2, &eax, &ignored_2);
					MEM32(frame + 0x84u + edi * 4u) = eax;
				}
				eax = SavedGame_last_level(SavedGameSlot_record_VA(ebp));
				ecx_2 = 0u;
				if ((int32_t)eax < 0)
				{
					MEM32(frame + 0x104u + edi * 4u) = ecx_2;
					MEM32(frame + 0x184u + edi * 4u) = ecx_2;
					MEM32(ebx) = 0xFFFFFFFFu;
				}
				else
				{
					MEM32(frame + 0x104u + edi * 4u) = LoadGameScreenLevelPictures(eax);
					MEM32(frame + 0x184u + edi * 4u) = LoadGameScreenPictureFrameSprite_VA;
					MEM32(ebx) = SavedGame_last_level(SavedGameSlot_record_VA(ebp));
				}
				eax = saved_ebp;
				ebp = eax;
				edi++;
				ebx += 4u;
			} while ((int32_t)edi < (int32_t)eax);
			*p_ebx = saved_ebx;
		}
		object_handle = LoadGameScreen_list(load_screen);
		eax = MenuListScreenGetSelected(object_handle);
		out = frame;
		index = eax;
		object_handle = LoadGameScreen_list(load_screen);
		LoadGameScreen_selection(load_screen) = eax;
		MenuListScreenGetText(object_handle, index, out, &ignored, &load_screen);
		alignment = 0x10u;
		text_number = MEM32(frame);
		element_handle = MEM32(load_screen + 0x138u);
		TextLabelElementSetText(element_handle, text_number, alignment, &ignored, &ignored_3);
		zero = MEM32(frame + 4u) - MEM32(load_screen + 0x128u) == 0u;
		clear_length = zero == 0u;
		element_handle = MEM32(load_screen + 0x138u);
		ScreenElementRefreshTextLength(element_handle, clear_length);
		kind = 2u;
		count = ebp;
		texts = frame + 0x84u;
		list = MEM32(load_screen + 0x168u);
		MenuListScreenSetTexts(list, texts, count, kind, p_ebx, &ebp);
		count = ebp;
		icons = frame + 0x104u;
		list = MEM32(load_screen + 0x168u);
		MenuListScreenSetIcons(list, icons, count);
		count = ebp;
		overlays = frame + 0x184u;
		list = MEM32(load_screen + 0x168u);
		MenuListScreenSetIconOverlays(list, overlays, count);
		eax = MEM32(load_screen + MEM32(load_screen + 0x128u) * 4u + 0x180u);
		if (eax == 0xFFFFFFFFu)
		{
			MEM32(load_screen + 0x134u) = 0u;
			g_esp = g_esp + 0x204u;
			*p_load_screen = load_screen;
			return;
		}
		level_index = eax;
		screen = MEM32(load_screen + 0x130u);
		LevelPictureScreenSetLevel(screen, level_index);
		MEM32(load_screen + 0x134u) = 1u;
		g_esp = g_esp + 0x204u;
		*p_load_screen = load_screen;
		return;
	}
	list = LoadGameScreen_list(load_screen);
	MenuListScreenClear(list);
	eax = LoadGameScreen_confirm_label(load_screen);
	if (eax != 0u)
	{
		visible = 0u;
		element_handle = eax;
		ScreenElementSetVisible(element_handle, visible, &ignored, &ignored_2);
	}
	eax = LoadGameScreen_load_label(load_screen);
	if (eax != 0u)
	{
		visible = 0u;
		element_handle = eax;
		ScreenElementSetVisible(element_handle, visible, &ignored, &ignored_2);
	}
	if (edi == 2u)
	{
		alignment = 0x10u;
		text_number = 0x4CEu;
		element_handle = LoadGameScreen_name_label(load_screen);
		TextLabelElementSetText(element_handle, text_number, alignment, &ignored, &ignored_3);
		alignment = edi;
		text_number = 0x4CEu;
		element_handle = LoadGameScreen_device_label(load_screen);
		TextLabelElementSetText(element_handle, text_number, alignment, &ignored, &ignored_3);
		clear_length = 0u;
		element_handle = LoadGameScreen_name_label(load_screen);
		ScreenElementRefreshTextLength(element_handle, clear_length);
		clear_length = 0u;
		element_handle = LoadGameScreen_device_label(load_screen);
		ScreenElementRefreshTextLength(element_handle, clear_length);
		g_esp = g_esp + 0x204u;
		return;
	}
	if (edi == 1u)
	{
		alignment = 0x10u;
		text_number = 0x4D3u;
		element_handle = LoadGameScreen_name_label(load_screen);
		TextLabelElementSetText(element_handle, text_number, alignment, &ignored, &ignored_3);
		alignment = 2u;
		text_number = 0x4D3u;
		element_handle = LoadGameScreen_device_label(load_screen);
		TextLabelElementSetText(element_handle, text_number, alignment, &ignored, &ignored_3);
		clear_length = 0u;
		element_handle = LoadGameScreen_name_label(load_screen);
		ScreenElementRefreshTextLength(element_handle, clear_length);
		clear_length = 0u;
		element_handle = LoadGameScreen_device_label(load_screen);
		ScreenElementRefreshTextLength(element_handle, clear_length);
		g_esp = g_esp + 0x204u;
		return;
	}
	if (edi != 3u)
	{
		if (edi != 0u)
		{
			clear_length = 0u;
			element_handle = LoadGameScreen_name_label(load_screen);
			ScreenElementRefreshTextLength(element_handle, clear_length);
			clear_length = 0u;
			element_handle = LoadGameScreen_device_label(load_screen);
			ScreenElementRefreshTextLength(element_handle, clear_length);
			g_esp = g_esp + 0x204u;
			return;
		}
		stack_21C = 0xFFFFFFFFu;
		stack = LoadGameScreen_name_label(load_screen);
		element_handle = stack;
		text_number = stack_21C;
		alignment = 0x10u;
		TextLabelElementSetText(element_handle, text_number, alignment, &ignored, &ignored_3);
		arg1 = 0u;
		screen = load_screen;
		SavedGamesScreenUpdateDeviceLabel(screen, arg1);
		clear_length = 0u;
		element_handle = LoadGameScreen_name_label(load_screen);
		ScreenElementRefreshTextLength(element_handle, clear_length);
		clear_length = 0u;
		element_handle = LoadGameScreen_device_label(load_screen);
		ScreenElementRefreshTextLength(element_handle, clear_length);
		g_esp = g_esp + 0x204u;
		return;
	}
	stack_21C = 0x6D9u;
	stack = LoadGameScreen_name_label(load_screen);
	element_handle = stack;
	text_number = stack_21C;
	alignment = 0x10u;
	TextLabelElementSetText(element_handle, text_number, alignment, &ignored, &ignored_3);
	arg1 = 0u;
	screen = load_screen;
	SavedGamesScreenUpdateDeviceLabel(screen, arg1);
	clear_length = 0u;
	element_handle = LoadGameScreen_name_label(load_screen);
	ScreenElementRefreshTextLength(element_handle, clear_length);
	clear_length = 0u;
	element_handle = LoadGameScreen_device_label(load_screen);
	ScreenElementRefreshTextLength(element_handle, clear_length);
	g_esp = g_esp + 0x204u;
}

/* Asks to delete the selected saved game (text 0x4BD with its name), shows the "deleting" text (0x7E3),
   deletes it with SavedGameDelete, waits for the job, and selects the one before in the refreshed list. */
void SavedGamesScreenDeleteSelected(uint32_t parent, uint32_t screen)
{
	uint32_t negative = 0, overflow = 0;
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, arg2_2 = 0, buffer = 0, count = 0, destination = 0, device_index = 0, eax = 0, edi = 0, edx = 0, esi = 0, format = 0, frame = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, index = 0, list = 0, manager = 0, mode = 0, mode_2 = 0, number = 0, object_handle = 0, out = 0, port = 0, screen_2 = 0, seconds = 0, source = 0, text = 0;
	uint32_t saved_eax = 0, saved_parent = 0;
	uint64_t stack = 0, stack_11C = 0;
	double f0 = 0;

	g_esp = g_esp - 0x108u;
	frame = g_esp;
	saved_parent = parent;
	esi = screen;
	device_index = MEM32(esi + 0x124u);
	SavedGamesGetDeviceGameCount(device_index);
	eax = StringTableGet();
	device_index = MEM32(esi + 0x124u);
	edi = eax;
	SavedGamesGetDeviceStatus(device_index);
	object_handle = MEM32(esi + 0x168u);
	eax = MenuListScreenGetSelected(object_handle);
	index = eax;
	object_handle = MEM32(esi + 0x168u);
	out = frame;
	MenuListScreenGetText(object_handle, index, out, &eax, &esi);
	saved_eax = eax;
	number = 0x4BDu;
	manager = edi;
	vcStringManagerGetText(manager, number, &eax, &ignored_2, &ignored_3);
	format = eax;
	edx = frame + 4u;
	buffer = edx;
	arg2 = saved_eax;
	g_edx = edx;
	x86_call(crt_sprintf, 0x000BBC11u, 3, buffer, format, arg2);
	edi = saved_parent;
	port = MEM32(esi + 0x18u);
	mode = 0u;
	seconds = 0u;
	arg2_2 = 6u;
	text = frame + 4u;
	parent = edi;
	ScreenCreateTextObject(parent, text, arg2_2, seconds, mode, port, &eax, &edx);
	if (eax == 2u)
	{
		g_esp = g_esp + 0x108u;
		return;
	}
	LevelMusicPause(edx);
	eax = StringTableGet();
	number = 0x7E3u;
	manager = eax;
	vcStringManagerGetText(manager, number, &eax, &ignored_2, &ignored_3);
	source = eax;
	destination = frame + 4u;
	count = 0x100u;
	x86_call(crt_strncpy, 0x000BBC61u, 3, destination, source, count);
	ignored_3 = g_edx;
	mode_2 = 0u;
	arg2_2 = 4u;
	text = frame + 4u;
	parent = edi;
	eax = ScreenCreateTextObjectFromEntity(parent, text, arg2_2, mode_2);
	edi = eax;
	PerformanceCounterGetSeconds(&ignored, &ignored_3, &f0);
	stack_11C = double_to_bits(f0);
	screen_2 = edi;
	GameFrameRender(0u, screen_2);
	screen_2 = edi;
	GameFrameRender(ignored_4, screen_2);
	arg1 = MEM32(esi + 0x128u);
	arg0 = MEM32(esi + 0x124u);
	SavedGameDelete(arg0, arg1);
	if (edi != 0u)
	{
		stack_11C = double_to_bits(x87_round(double_from_bits(stack_11C) + 3.0));
		PerformanceCounterGetSeconds(&ignored, &ignored_3, &f0);
		if (f0 < double_from_bits(stack_11C))
		{
			do
			{
				PerformanceCounterGetSeconds(&ignored, &ignored_3, &f0);
				stack = double_to_bits(f0);
				SoundUpdate(&ignored, &ignored_3);
			} while (double_from_bits(stack) < double_from_bits(stack_11C));
		}
	}
	do
	{
		eax = SavedGamesTaskUpdate();
		if (eax == 0xCu)
		{
			handle = edi;
			GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
			break;
		}
	} while (eax != 0u && edi != 0u);
	LevelMusicResume();
	list = MEM32(esi + 0x168u);
	MenuListScreenClearChosen(list);
	overflow = 0u;
	eax = MEM32(esi + 0x128u) - 1u;
	negative = eax >> 31;
	eax &= (negative ^ overflow) - 1u;
	index = eax;
	object_handle = MEM32(esi + 0x168u);
	MEM32(esi + 0x128u) = eax;
	MenuListScreenSetSelectedUnchecked(object_handle, index, &ignored, &ignored_4, &ignored_5);
	SavedGamesListRefresh(&ignored_4, &esi);
	g_esp = g_esp + 0x108u;
}

/* Builds a saved game slot's localized description by copying string 0x4B0 when field 0x124 is zero,
   otherwise formatting string 0x4B6 with TextLabelElementGetText of field 0x170 via
   vcStringManagerGetText and crt_sprintf, then copying with crt_strncpy. */
uint32_t SavedGamesGetSlotDescription(uint32_t screen, uint32_t buffer, uint32_t size)
{
	uint32_t arg2 = 0, buffer_2 = 0, count = 0, destination = 0, eax = 0, edi = 0, edx = 0, element_handle = 0, esi = 0, format = 0, frame = 0, ignored = 0, ignored_2 = 0, manager = 0, number = 0, source = 0;
	uint32_t saved_buffer = 0;

	g_esp = g_esp - 0x100u;
	frame = g_esp;
	saved_buffer = buffer;
	eax = StringTableGet();
	edi = screen;
	esi = eax;
	if ((uint32_t)SaveGameScreen_device(edi) == 0u)
	{
		number = 0x4B0u;
		manager = esi;
		vcStringManagerGetText(manager, number, &eax, &ignored, &ignored_2);
		esi = saved_buffer;
		source = eax;
		destination = esi;
		x86_call(crt_strncpy, 0x000BE1C6u, 3, destination, source, size);
		ignored_2 = g_edx;
		eax = esi;
		g_esp = g_esp + 0x100u;
		return eax;
	}
	number = 0x4B6u;
	manager = esi;
	vcStringManagerGetText(manager, number, &eax, &ignored, &ignored_2);
	source = eax;
	destination = frame;
	count = 0x100u;
	x86_call(crt_strncpy, 0x000BE16Eu, 3, destination, source, count);
	ignored_2 = g_edx;
	element_handle = SaveGameScreen_device_label(edi);
	eax = TextLabelElementGetText(element_handle);
	number = eax;
	manager = esi;
	vcStringManagerGetText(manager, number, &eax, &ignored, &ignored_2);
	esi = saved_buffer;
	arg2 = eax;
	edx = frame;
	format = edx;
	buffer_2 = esi;
	g_edx = edx;
	x86_call(crt_sprintf, 0x000BE194u, 3, buffer_2, format, arg2);
	eax = esi;
	g_esp = g_esp + 0x100u;
	return eax;
}

/* Builds a saved game device's description by calling SavedGamesGetDeviceStatus and
   SavedGamesGetDeviceFreeSpace, selecting string 0x4BE and either formatting string 0x4D1 with the size
   or appending string 0x4CD with arg0 via vcStringManagerGetText and crt_sprintf. */
uint32_t SavedGamesGetDeviceDescription(uint32_t buffer, uint32_t device_number)
{
	uint8_t eax_2 = 0, ecx = 0, edx_2 = 0;
	uint32_t arg2 = 0, device = 0, device_index = 0, eax = 0, ebp = 0, ebx = 0, ecx_2 = 0, edi = 0, edx = 0, esi = 0, format = 0, frame = 0, ignored = 0, ignored_2 = 0, manager = 0, number = 0;
	uint32_t saved_buffer = 0;

	g_esp = g_esp - 0x100u;
	frame = g_esp;
	saved_buffer = buffer;
	eax = StringTableGet();
	esi = device_number;
	device_index = esi;
	ebx = eax;
	eax = SavedGamesGetDeviceStatus(device_index);
	if (eax != 2u)
	{
		device = esi;
		eax = SavedGamesGetDeviceFreeSpace(device);
		ebp = eax >> 14;
	}
	else
		ebp = 0x1F40u;
	number = 0x4BEu;
	manager = ebx;
	vcStringManagerGetText(manager, number, &eax, &ignored, &ignored_2);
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
		number = 0x4D1u;
		manager = ebx;
		vcStringManagerGetText(manager, number, &eax, &ignored, &ignored_2);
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
		esi = saved_buffer;
		format = frame;
		buffer = esi;
		arg2 = ebp;
		g_edx = edx;
		x86_call(crt_sprintf, 0x000BE30Eu, 3, buffer, format, arg2);
		eax = esi;
		g_esp = g_esp + 0x100u;
		return eax;
	}
	number = 0x4CDu;
	manager = ebx;
	vcStringManagerGetText(manager, number, &eax, &ignored, &ignored_2);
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
	eax = saved_buffer;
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
