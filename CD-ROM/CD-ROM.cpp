#include <iostream>
#include <conio.h>
#include <Windows.h>
#pragma comment(lib, "winmm.lib")

using namespace std;

enum class MCIStatus
{
	Open,
	Close
};

int MCIOpenCDRom(MCIStatus status, char deviceName)
{
	DWORD command = (status == MCIStatus::Open) ? MCI_SET_DOOR_OPEN : MCI_SET_DOOR_CLOSED;
	DWORD flag = MCI_OPEN_TYPE | MCI_OPEN_TYPE_ID;
	MCI_OPEN_PARMSA openParams{0, 0, (LPCSTR)MCI_DEVTYPE_CD_AUDIO, NULL, NULL};

	if (deviceName != '\0')
	{
		char path[] = {deviceName, ':', '\\', '\0'};
		openParams.lpstrElementName = path;
		flag |= MCI_OPEN_ELEMENT;
	}

	if (mciSendCommandA(NULL, MCI_OPEN, flag, (DWORD)&openParams) != 0 ||
		mciSendCommandA(openParams.wDeviceID, MCI_SET, command, NULL) != 0 ||
		mciSendCommandA(openParams.wDeviceID, MCI_CLOSE, NULL, NULL) != 0) return -1;

	return 0;
}

int MCIOpenCDRom(MCIStatus status)
{
	return MCIOpenCDRom(status, '\0');
}

int main()
{
	MCIStatus status{};

	cout << "Press 'O' to open the CD-ROM..." << endl;
	cout << "Press 'C' to close the CD-ROM..." << endl;
	cout << "Press 'Esc' to Exit..." << endl;
	cout << endl;

	while (true)
	{
		int inputChar = _getch();

		switch (inputChar)
		{
		case 233:
		case 153:
		case 111:
		case 79:
		{
			cout << "CD-ROM is opening..." << endl;
			MCIOpenCDRom(MCIStatus::Open);
			break;
		}
		case 225:
		case 145:
		case 99:
		case 67:
		{
			cout << "CD-ROM is closing..." << endl;
			MCIOpenCDRom(MCIStatus::Close);
			break;
		}
		case 32:
		{
			cout << (status == MCIStatus::Open ? "CD-ROM is opening..." : "CD-ROM is closing...") << endl;
			MCIOpenCDRom(status);
			status = status == MCIStatus::Open ? MCIStatus::Close : MCIStatus::Open;
			break;
		}
		case 27:
		{
			return 0;
		}
		default:
			break;
		}
	}

	(void)_getch();
	return 0;
}