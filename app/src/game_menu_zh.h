// lp2-nx t100 (2026-12-30, the user: "faça uma tradução pra quem usa o chines"): the rows this port adds to the game
// menu, in Simplified Chinese. game_menu_text.h has the base rows in twelve languages; these rows were English only.
// Looked up by the row's English label (MakeSettings / MakeProfile, when the menu's language is Chinese). A row that is
// not here stays in English. UTF-8.
#pragma once

struct MenuZhRow {
  const char* label;     // the English label, as game_menu.cpp writes it
  const char* zh_label;
  const char* zh_help;   // nullptr: the English help stays
};

inline const MenuZhRow kMenuZhRows[] = {
    {"Online tip at the main menu", "主菜单联机提示",
     "每次打开游戏后，主菜单出现时显示一次简短提示：如何选择玩家代号和联机服务器。"},
    {"GAMERTAG", "玩家代号",
     "联机时显示的名字：1到15个字符，以字母开头，可用字母、数字和单个空格。点击名字或按A打开键盘。"
     "已经开启的房间保留旧名字。两个同名的玩家无法互相加入。"},
    {"ONLINE ID (XUID)", "联机ID (XUID)",
     "本机的联机ID：首次生成后保存在SD卡上（netplay_xuid.txt）。存档使用各自的ID。"},
    {"INTERNET SYSTEM LINK", "互联网联机 (System Link)",
     "不需要电脑，就能和其他地方的玩家用System Link联机。按A打开服务器列表。所有人选择同一个服务器，"
     "然后在游戏里使用System Link。开启时无法连接Xbox Live和本地网络的玩家。立即生效：请在创建或搜索房间之前更改。"},
    {"SERVER", "房间服务器",
     "房间服务器（xenia-webservices）。默认是Xenia Canary Netplay的公共服务器，Xenia玩家可以看到你的房间。"
     "点击或按A打开键盘。下次启动时生效。"},
    {"UPNP", "UPnP 端口映射",
     "请求路由器打开游戏使用的端口，让其他网络的玩家可以加入你创建的房间。下次启动时生效。"},
    {"MOTION BLUR", "动态模糊", "游戏的动态模糊。OFF=关闭，HALF=减半，GAME=与原版相同。立即生效。"},
    {"FPS counter", "帧数显示", "游戏时在角落显示每秒帧数和GPU每帧耗时。"},
    {"Shader compile notice", "着色器编译提示",
     "游戏编译新着色器（短暂卡顿）时在角落显示提示：按START暂停，等待编译完成。"},
    {"Shader loading pause", "着色器加载暂停",
     "新区域的着色器编译时暂停画面（加载时间更长，游戏中卡顿更少）。"},
    {"OFFICIAL GPU BOOST", "官方GPU加速",
     "仅掌机模式。请求系统官方的460 MHz GPU模式：速度更快，但更耗电、更热。电视模式下无效。不是超频。默认开启。立即生效。"},
    {"BOOST WITH RAM 1600", "加速并使用RAM 1600",
     "官方掌机模式：GPU 460 + RAM 1600（商业游戏使用的模式）。立即生效。"},
    {"CPU BOOST", "CPU加速",
     "只在需要时提高CPU频率（只在需要时增加发热和耗电）。OFF=移植版不改动CPU频率。"
     "如果sys-clk或HorizonOC已经为本游戏设置了频率，请保持OFF。立即生效。"},
    {"GPU BOOST", "GPU加速",
     "GPU负载达到99%并持续1秒时，频率提高到所选的值；每3秒重新检查一次，够用时自动恢复。"
     "掌机模式默认614；768是电视模式的频率。OFF=移植版不改动GPU频率。立即生效。"},
    {"LOAD BOOST", "加载加速",
     "游戏因编译新着色器而停顿时，使用系统的快速加载模式（CPU 1785 MHz），着色器完成后恢复。OFF=频率保持不变。立即生效。"},
    {"CPU PROFILE", "CPU性能记录",
     "诊断用：记录CPU的耗时分布（开启时稍慢）。在卡顿的地方开启，玩3到5分钟，然后关闭。"},
    {"GPU PROFILE", "GPU性能记录",
     "诊断用：记录GPU的耗时分布（开启时稍慢）。在卡顿的地方开启，玩2到3分钟，然后关闭。"},
    {"GPU PROFILE DETAIL", "GPU性能记录（详细）",
     "诊断用，需要同时开启GPU性能记录：按着色器统计GPU耗时（更慢）。玩2到3分钟，然后把两项都关闭。"},
    {"DIAGNOSTIC LOG", "诊断日志",
     "用于报告问题：开启后重现问题，关闭游戏，发送logs文件夹里最新的文件（里面有你的玩家代号和主机ID：请私下发送）。"
     "之后请关闭。立即生效。"},
    {"AUTO UPDATE", "自动更新",
     "联网时，游戏启动会检查移植版的新版本，安装并打开。旧版本保留为lp2-nx.nro.previous。"},
    {"RESTORE DEFAULTS", "恢复默认设置", "把菜单和按键的所有设置恢复为默认值。按两次A。菜单关闭时保存；带*的项目重启后生效。"},
    {"FACTORY SETTINGS", "出厂设置",
     "把菜单和按键的所有设置恢复为移植版的原始值（不是你的默认值）。按两次A。菜单关闭时保存；带*的项目重启后生效。"},
    // t101 (the user's prints of t100: these rows were still English)
    {"ONLINE", "联机",
     "与Xenia和Switch玩家一起玩：游戏菜单中的Xbox Live和System Link会连接到下面的服务器。"
     "OFF：完全不使用网络。下次启动时生效。"},
    {"Handheld output resolution", "掌机输出分辨率",
     "发送到掌机屏幕的画面大小，立即生效。1920x1080需要空闲内存（否则为1280x720）。"
     "较小的尺寸更轻；3D画面保持内部分辨率。"},
    {"Upscaler", "放大滤镜",
     "3D画面放大到输出尺寸的方式。Off：不过滤（像素呈方块状）。Bilinear：最轻的平滑方式。Bicubic：更清晰。"
     "CAS：锐化（见放大锐度）。FSR1：AMD的边缘感知放大，GPU开销最大。"},
    {"Upscaler sharpness", "放大锐度",
     "CAS对画面的锐化强度（仅当放大滤镜为CAS时有效）。越高：边缘越清晰，颗粒感越明显。"},
    // Their label in the table is the bare acronym; nullptr: the table's Chinese help stays.
    {"SMAA", "SMAA 抗锯齿", nullptr},
    {"MSAA", "MSAA 抗锯齿", nullptr},
    {"GYRO AIMING", "体感瞄准",
     "转动手柄（掌机模式下转动主机）来瞄准。WHILE AIMING：仅在瞄准放大时启用。立即生效。"},
    {"GYRO SENSITIVITY", "体感灵敏度",
     "同样的动作下视角转动的快慢。100%=每秒转动120度时相当于摇杆推到底。"},
    {"GYRO INVERT HORIZONTAL", "体感水平反转", "向左转动手柄时视角向右看。立即生效。"},
    {"GYRO INVERT VERTICAL", "体感垂直反转", "手柄向上倾斜时视角向下看。立即生效。"},
};

// lp2-nx t101 (2026-12-30): the menu's texts that are not rows and were English only: the PROFILE tab's name and the
// buttons' line of the achievements, of the achievement card and of the server screen. AddGameMenuFonts bakes them too.
inline constexpr const char* kMenuZhTabProfile = "个人资料";
inline constexpr const char* kMenuZhKeysServers = "A：选择   B：返回   X/Y：重新检查   +：关闭";
inline constexpr const char* kMenuZhKeysCard = "左/右：上一个/下一个   B：返回   L/R：标签   +：关闭";
inline constexpr const char* kMenuZhKeysDetails = "   A：详情";  // after the table's F_KEYS_SCROLL
// The texts drawn by the code itself: the rows' values, the server screen and the achievement card.
inline constexpr const char* kMenuZhConfirm = "再按一次A确认";
inline constexpr const char* kMenuZhDone = "已完成（关闭菜单时保存）";
inline constexpr const char* kMenuZhNotValid = "无效：";  // before the refusal's reason
inline constexpr const char* kMenuZhPaused = "（已暂停：其他工具）";
inline constexpr const char* kMenuZhActive = "（生效中）";
inline constexpr const char* kMenuZhServerChecking = "服务器（检查中…）";
inline constexpr const char* kMenuZhServer = "服务器";
inline constexpr const char* kMenuZhCountry = "地区";
inline constexpr const char* kMenuZhPing = "延迟";
inline constexpr const char* kMenuZhAllGames = "全部游戏";
inline constexpr const char* kMenuZhOffLocal = "关闭（本地网络）";
inline constexpr const char* kMenuZhChosen = "  < 已选择";
inline constexpr const char* kMenuZhConnected = "  < 已连接";
inline constexpr const char* kMenuZhConnecting = "  < 连接中…";
inline constexpr const char* kMenuZhNoAnswer = "无响应";
inline constexpr const char* kMenuZhServersHelp =
    "请和朋友选择同一个服务器；延迟越低越好。全部游戏：服务器上的所有玩家。LP2：目前连接在该服务器、"
    "使用本移植版（此版本或更新版本）的主机数，包括你的主机。立即生效：请在房间外更改。";
inline constexpr const char* kMenuZhAchievementOf = "成就 %d / %d";
inline constexpr const char* kMenuZhLocked = "未解锁";
inline constexpr const char* kMenuZhTexts[] = {
    kMenuZhTabProfile,   kMenuZhKeysServers,     kMenuZhKeysCard, kMenuZhKeysDetails, kMenuZhConfirm,
    kMenuZhDone,         kMenuZhNotValid,        kMenuZhPaused,   kMenuZhActive,      kMenuZhServerChecking,
    kMenuZhServer,       kMenuZhCountry,         kMenuZhPing,     kMenuZhAllGames,    kMenuZhOffLocal,
    kMenuZhChosen,       kMenuZhConnected,       kMenuZhConnecting, kMenuZhNoAnswer,  kMenuZhServersHelp,
    kMenuZhAchievementOf, kMenuZhLocked};
