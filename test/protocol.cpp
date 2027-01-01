 /* BoCA - BonkEnc Component Architecture
  * Copyright (C) 2026 Robert Kausch
  *
  * This program is free software; you can redistribute it and/or
  * modify it under the terms of the GNU General Public License as
  * published by the Free Software Foundation, either version 2 of
  * the License, or (at your option) any later version.
  *
  * THIS PACKAGE IS PROVIDED "AS IS" AND WITHOUT ANY EXPRESS OR
  * IMPLIED WARRANTIES, INCLUDING, WITHOUT LIMITATION, THE IMPLIED
  * WARRANTIES OF MERCHANTIBILITY AND FITNESS FOR A PARTICULAR PURPOSE. */

#include <smooth.h>
#include <smooth/main.h>

#include <boca.h>

#include "testcheck.h"

using namespace smooth;

/* This tests writing to protocols from several threads.
 */
static const Int	 NumThreads   = 8;
static const Int	 NumProtocols = 4;
static const Int	 NumMessages  = 1000;
static const Int	 NumRounds    = 200;

static const char	*outer	      = "outer";
static const char	*inner	      = "inner";

static String GetName(const String &prefix, Int n)
{
	return String(prefix).Append(" ").Append(String::FromInt(n));
}

/* Writes another message to the protocol that is just being updated.
 */
static Void OnUpdateProtocol(const String &name)
{
	BoCA::Protocol	*protocol = BoCA::Protocol::Get(name);

	if (protocol->GetMessages().GetLast().EndsWith(outer)) protocol->Write(inner);
}

class Writer
{
	private:
		Int			 number;
	public:
		BoCA::Protocol		*found[NumRounds];

		Void SetNumber(Int n)	{ number = n; }

		Int Run()
		{
			/* All threads look for the same new protocols.
			 */
			for (Int i = 0; i < NumRounds; i++) found[i] = BoCA::Protocol::Get(GetName("New", i));

			for (Int i = 0; i < NumMessages; i++) BoCA::Protocol::Get(GetName("Test", number % NumProtocols))->Write(outer);

			return Success();
		}
};

static Void CheckThreads()
{
	BoCA::Protocol::onUpdateProtocol.Connect(&OnUpdateProtocol);

	Writer			 writers[NumThreads];
	Threads::Thread		*threads[NumThreads];

	for (Int i = 0; i < NumThreads; i++)
	{
		writers[i].SetNumber(i);

		threads[i] = NonBlocking0<Int>(&Writer::Run, &writers[i]).Call();
	}

	for (Int i = 0; i < NumThreads; i++) threads[i]->Wait();

	BoCA::Protocol::onUpdateProtocol.Disconnect(&OnUpdateProtocol);

	/* Every protocol must exist only once.
	 */
	Bool	 same = True;

	for (Int i = 0; i < NumThreads; i++)
	{
		for (Int j = 0; j < NumRounds; j++) if (writers[i].found[j] != writers[0].found[j]) same = False;
	}

	Check(same, "threads get the same protocols");
	Check(BoCA::Protocol::Get().Length() == NumRounds + NumProtocols, "number of protocols");

	/* The message from the callback must follow the one that caused it.
	 */
	for (Int i = 0; i < NumProtocols; i++)
	{
		const Array<String>	&messages = BoCA::Protocol::Get(GetName("Test", i))->GetMessages();
		Bool			 ordered  = True;

		for (Int j = 0; j < messages.Length(); j++) if (!messages.GetNth(j).EndsWith(j % 2 == 0 ? outer : inner)) ordered = False;

		Check(messages.Length() == 2 * NumMessages * NumThreads / NumProtocols, GetName("number of messages in protocol", i));
		Check(ordered, GetName("order of messages in protocol", i));
	}

	Check(BoCA::Protocol::Free(GetName("New", 0)) && !BoCA::Protocol::Free(GetName("New", 0)), "free a protocol");

	BoCA::Protocol::Free();

	Check(BoCA::Protocol::Get().Length() == 0, "free all protocols");
}

Int smooth::Main()
{
	CheckThreads();

	return CheckSummary();
}
