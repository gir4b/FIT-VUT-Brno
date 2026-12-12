/*
 *  Předmět: Algoritmy (IAL) - FIT VUT v Brně
 *  Rozšíření pro příklad c206.c (Dvousměrně vázaný lineární seznam)
 *  Vytvořil: Daniel Dolejška, září 2024
 */

#include "c206-ext.h"

bool error_flag;
bool solved;

/**
 * Tato metoda simuluje příjem síťových paketů s určenou úrovní priority.
 * Přijaté pakety jsou zařazeny do odpovídajících front dle jejich priorit.
 * "Fronty" jsou v tomto cvičení reprezentovány dvousměrně vázanými seznamy
 * - ty totiž umožňují snazší úpravy pro již zařazené položky.
 *
 * Parametr `packetLists` obsahuje jednotlivé seznamy paketů (`QosPacketListPtr`).
 * Pokud fronta s odpovídající prioritou neexistuje, tato metoda ji alokuje
 * a inicializuje. Za jejich korektní uvolnení odpovídá volající.
 *
 * V případě, že by po zařazení paketu do seznamu počet prvků v cílovém seznamu
 * překročil stanovený MAX_PACKET_COUNT, dojde nejdříve k promazání položek seznamu.
 * V takovémto případě bude každá druhá položka ze seznamu zahozena nehledě
 * na její vlastní prioritu ovšem v pořadí přijetí.
 *
 * @param packetLists Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param packet Ukazatel na strukturu přijatého paketu+
 */
void receive_packet(DLList *packetLists, PacketPtr packet)
{
	DLL_First(packetLists);
	long value;
	for (int i = 0; i < packetLists->currentLength; i++)
	{
		DLL_GetValue(packetLists, &value);
		QosPacketListPtr dll_value = (QosPacketListPtr)value;
		if (dll_value->priority == packet->priority)
		{
			if (dll_value->list->currentLength >= MAX_PACKET_COUNT)
			{
				DLL_First(dll_value->list);
				int size = dll_value->list->currentLength;
				for (int j = 0; j < size / 2; j++)
				{
					DLL_DeleteAfter(dll_value->list);
					DLL_Next(dll_value->list);
				}
			}
			long packet_ptr = (long)packet;
			DLL_InsertLast(dll_value->list, packet_ptr);
			return;
		}
		DLL_Next(packetLists);
	}
	QosPacketListPtr nlist = malloc(sizeof(QosPacketList));
	if (nlist == NULL)
	{
		return;
	}
	nlist->priority = packet->priority;
	nlist->list = malloc(sizeof(DLList));
	if (nlist->list == NULL)
	{
		free(nlist);
		return;
	}
	DLL_Init(nlist->list);
	DLL_InsertLast(nlist->list, (long)packet);
	if (packetLists->currentLength == 0)
	{
		DLL_InsertFirst(packetLists, (long)nlist);
	}
	else
	{
		DLL_First(packetLists);
		while (DLL_IsActive(packetLists) && packet->priority > ((QosPacketListPtr)packetLists->activeElement->data)->priority)
		{
			DLL_Next(packetLists);
		}
		if (DLL_IsActive(packetLists))
		{
			DLL_InsertBefore(packetLists, (long)nlist);
		}
		else
		{
			DLL_InsertLast(packetLists, (long)nlist);
		}
	}
	return;
}

/**
 * Tato metoda simuluje výběr síťových paketů k odeslání. Výběr respektuje
 * relativní priority paketů mezi sebou, kde pakety s nejvyšší prioritou
 * jsou vždy odeslány nejdříve. Odesílání dále respektuje pořadí, ve kterém
 * byly pakety přijaty metodou `receive_packet`.
 *
 * Odeslané pakety jsou ze zdrojového seznamu při odeslání odstraněny.
 *
 * Parametr `packetLists` obsahuje ukazatele na jednotlivé seznamy paketů (`QosPacketListPtr`).
 * Parametr `outputPacketList` obsahuje ukazatele na odeslané pakety (`PacketPtr`).
 *
 * @param packetLists Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param outputPacketList Ukazatel na seznam paketů k odeslání
 * @param maxPacketCount Maximální počet paketů k odeslání
 */
void send_packets(DLList *packetLists, DLList *outputPacketList, int maxPacketCount)
{
	DLL_Last(packetLists);
	int count = 0;
	while (DLL_IsActive(packetLists) && count < maxPacketCount)
	{
		long value;
		DLL_GetValue(packetLists, &value);
		QosPacketListPtr neco = (QosPacketListPtr)value;
		while (neco->list->currentLength > 0 && count < maxPacketCount)
		{
			long h;
			DLL_GetFirst(neco->list, &h);
			DLL_DeleteFirst(neco->list);
			DLL_InsertLast(outputPacketList, h);
			count++;
		}
		DLL_Previous(packetLists);
	}
}
