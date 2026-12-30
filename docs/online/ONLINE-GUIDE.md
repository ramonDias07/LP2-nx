# Playing Lost Planet 2 online on the Switch (experimental)

The game itself is stable. **Online play is still being tested:** with v1.2.2, memeni and a friend played the campaign and a 1v1 match between two Switches. Thanks to them for testing until it worked!

You and your friend each need:
- a Switch with LP2-nx **v1.2.2 or newer**
- a normal internet connection

**That is all.** From v1.2.0 on you do not need a PC, ldn_mitm, an account or any change in the Switch's internet settings.

> Did you follow the old guide with the PC? Set IP and DNS back to **Automatic** in the Switch's internet settings. The PC program is not needed anymore.

## Part 1: name and server

**Step 1.** Press **+** and **-** together to open the port's menu, and press **R** until the **Profile** tab.
- **GAMERTAG:** choose a name **different from your friend's**. Two players with the same name cannot join each other.
- **SERVER:** leave it as it is. It is not used for this, and there is nothing to type there.

![Profile tab](online-1-profile.png)

**Step 2.** Go to **INTERNET SYSTEM LINK** and press **A**. The list of servers opens and measures each one. It takes about 30 seconds.

![Server list](online-2-servers.png)

| Column | Meaning |
|---|---|
| PING | How long the server takes to answer you. Lower is better |
| ALL GAMES | Everyone on the server, in any game |
| LP2 | Consoles with this port connected there now, yours too |

**Step 3.** Choose a server and press **A**. Wait for **CONNECTED** beside it. **You and your friend must choose the same server**, so pick one with a good ping for both.

The server in the picture is only an example: it has the lowest ping **from my country (Brazil)**. Servers marked NO ANSWER are offline or cannot be reached from your connection.

Your name and server are used right away, without restarting the game. Change them before you create or search for a room.

## Part 2: the room

**Step 4.** In the Campaign menu, set **CONNECTION TYPE** to **System Link** (not Xbox Live).

![Connection type](online-3-systemlink.png)

**Step 5.** Player 1 chooses **CREATE GAME**, at **Episode 1** and the **lowest Chapter** the first time. The game only lists rooms up to the point your save has reached.

![Create a room](online-4-create.png)

Wait here until your friend joins, then press A to start.

![Lobby](online-5-lobby.png)

**Step 6.** Player 2 chooses **CUSTOM MATCH** to see the list of rooms, selects the room and presses A. **QUICK MATCH** works too: it looks for a room by itself, and creates one if it finds none.

![Room list](online-6-rooms.png)

## Playing with someone in the same house
Set **INTERNET SYSTEM LINK** to **OFF (LOCAL NETWORK)** on both consoles.

## If it does not work
| Problem | Try this |
|---|---|
| No room in the list | Same server on both consoles, both CONNECTED? Room at Episode 1 and the lowest Chapter? |
| "Could not connect" | The two gamertags are the same. Change one |
| Every server says NO ANSWER | Check the Switch's internet. IP and DNS should be on Automatic |
| "Connection lost" when you join | Update **both** consoles to v1.2.2 or newer: older versions refused the second Switch. If it still fails: turn on **DIAGNOSTIC LOG** (Settings) on both consoles, try once and send me the newest file of `switch/lp2-nx/logs/` from each, in private |
| The match is slow or drops | Try another server with a lower ping for both |

The servers are public and run by volunteers of the [switch-lan-play](https://github.com/spacemeowx2/switch-lan-play) community, who can see your internet address and the game's traffic.
