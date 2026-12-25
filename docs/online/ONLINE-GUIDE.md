# Playing Lost Planet 2 online on the Switch (experimental)

The game itself is stable. **Online play is still being tested:** finding rooms over the internet works, but a full match between two Switches is not confirmed yet.

You and your friend each need:
- a Switch with LP2-nx **v1.1.0 or newer**
- a Windows PC on the same home network as the Switch, turned on while you play

You do **not** need ldn_mitm, and you do not need an account.

## Part 1: the PC (only once)

**Step 1.** Install Npcap from https://npcap.com/#download. In the installer, leave **"WinPcap API-compatible Mode"** checked.

![Npcap download](guia-pc-2-npcap.png)

**Step 2.** Download `lan-play-win64.exe` from https://github.com/spacemeowx2/switch-lan-play/releases

![switch-lan-play download](guia-pc-1-download.png)

## Part 2: choose a server

**Step 3.** Open http://lan-play.com and pick a server close to both of you. Use the icon beside it to copy the address.
**Both players must use exactly the same address.** The number of people on it does not matter.

The server marked in the pictures is only an example: I chose it because it has the lowest ping **from my country (Brazil)**. Choose the one with the best ping for you and your friend.

![Server list](guia-pc-3-servers.png)

**Step 4.** Open `lan-play-win64.exe`. The first two lines are normal. Paste the address, press Enter, and leave the window open while you play.

![switch-lan-play window](guia-pc-4-lanplay.png)

## Part 3: the Switch

**Step 5.** Open System Settings > Internet > Internet Settings, choose your network and then **Change Settings**.

![Internet settings](guia-switch-ip1.png)

![Change settings](guia-switch-ip2.jpg)

**Step 6.** Write down what is there now. Then set **IP Address Settings** and **DNS Settings** to **Manual**:

| Field | Player 1 | Player 2 |
|---|---|---|
| IP Address | 10.13.50.1 | 10.13.50.2 |
| Subnet Mask | 255.255.0.0 | 255.255.0.0 |
| Gateway | 10.13.37.1 | 10.13.37.1 |
| Primary DNS | 163.172.141.219 | 163.172.141.219 |
| Secondary DNS | 207.246.121.77 | 207.246.121.77 |

If someone else on the server already uses your IP address, change the last two numbers (1 to 254).
The Switch's connection test may fail. That is normal.

![Manual IP and DNS](guia-switch-ip3.png)

## Part 4: the game

**Step 7.** Press **+** and **-** together to open the port's menu. Press **R** until the **Profile** tab, then set a GAMERTAG **different from your friend's**. Close the game and open it again. Leave **SERVER** as it is: it is not the switch-lan-play server, and there is nothing to type there.

![GAMERTAG in the Profile tab](guia-switch-3-gamertag.png)

**Step 8.** In the Campaign menu, set **CONNECTION TYPE** to **System Link** (not Xbox Live).

![Connection type](guia-switch-4-systemlink.png)

**Step 9.** Player 1 chooses **CREATE GAME**, at **Episode 1** and the **lowest Chapter** the first time. The game only lists rooms up to the point your save has reached.

![Create a room](guia-switch-5-create.png)

Wait here until your friend joins, then press A to start.

![Lobby](guia-switch-6-lobby.png)

**Step 10.** Player 2 chooses **CUSTOM MATCH** to see the list of rooms, selects the room and presses A. **QUICK MATCH** works too: it looks for a room by itself, and creates one if it finds none.

![Room list](guia-switch-7-list.png)

## When you finish
Go back to the Switch's internet settings and set IP and DNS to **Automatic** again. Otherwise the Switch has no normal internet.

## If it does not work
| Problem | Try this |
|---|---|
| No room in the list | Same server on both PCs? lan-play window open on both? Room at Episode 1 and the lowest Chapter? |
| "Could not connect" | The two gamertags are the same. Change one and restart the game |
| lan-play closes, or finds no network card | Install Npcap again with WinPcap mode checked, then restart the PC |

A public server is run by a volunteer, who can see your internet address and the game's traffic.

The Change Settings picture is from [lan-play-status](https://github.com/GreatWizard/lan-play-status) (AGPL-3.0).
