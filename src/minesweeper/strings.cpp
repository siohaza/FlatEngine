#include <new>
#include "strings.h"

// GLOBAL: MINESWEEPER 0x01006934
extern const wchar_t strBoardmines[] = L"BoardMines";

// GLOBAL: MINESWEEPER 0x0100694c
extern const wchar_t strBoardtiles[] = L"BoardTiles";

// GLOBAL: MINESWEEPER 0x01006964
extern const wchar_t strRandseed[] = L"RandSeed";

// GLOBAL: MINESWEEPER 0x01006978
extern const wchar_t strFirstyclickpos[] = L"FirstYClickPos";

// GLOBAL: MINESWEEPER 0x01006998
extern const wchar_t strFirstxclickpos[] = L"FirstXClickPos";

// GLOBAL: MINESWEEPER 0x010069b8
extern const wchar_t strRevealsattempt[] = L"RevealsAttempted";

// GLOBAL: MINESWEEPER 0x010069dc
extern const wchar_t strRevealedsquare[] = L"RevealedSquares";

// GLOBAL: MINESWEEPER 0x010069fc
extern const wchar_t strFlagsplaced[] = L"FlagsPlaced";

// GLOBAL: MINESWEEPER 0x01006a14
extern const wchar_t strTimeelapsed[] = L"TimeElapsed";

// GLOBAL: MINESWEEPER 0x01006a2c
extern const wchar_t strDifficulty[] = L"Difficulty";

// GLOBAL: MINESWEEPER 0x01006a44
extern const wchar_t strWidth_0[] = L"Width";

// GLOBAL: MINESWEEPER 0x01006a50
extern const wchar_t strHeight_0[] = L"Height";

// GLOBAL: MINESWEEPER 0x01006a60
extern const wchar_t strMines[] = L"Mines";

// GLOBAL: MINESWEEPER 0x01006a6c
extern const wchar_t strSaveversion_0[] = L"SaveVersion";

// GLOBAL: MINESWEEPER 0x01006a84
extern const wchar_t strBoard[] = L"Board";

// GLOBAL: MINESWEEPER 0x01006aa8
extern const wchar_t strTooManyMinesFo[] = L"Too many mines for tile count";

// GLOBAL: MINESWEEPER 0x01006bd8
extern const wchar_t strSourceheight[] = L"/SourceHeight";

// GLOBAL: MINESWEEPER 0x01006bf4
extern const wchar_t strSourcewidth[] = L"/SourceWidth";

// GLOBAL: MINESWEEPER 0x01006c10
extern const wchar_t strSharedTilesize[] = L"/Shared/TileSizePixels";

// GLOBAL: MINESWEEPER 0x01006c40
extern const wchar_t strSharedPanelcus_5[] = L"/Shared/PanelCustomCenterRightXml";

// GLOBAL: MINESWEEPER 0x01006c88
extern const wchar_t strSharedPanelcus_10[] = L"/Shared/PanelCustomCenterLeftXml";

// GLOBAL: MINESWEEPER 0x01006cd0
extern const wchar_t strSharedPanelcus_0[] = L"/Shared/PanelCustomTopCenterXml";

// GLOBAL: MINESWEEPER 0x01006d10
extern const wchar_t strSharedPanelcus[] = L"/Shared/PanelCustomBottomCenterXml";

// GLOBAL: MINESWEEPER 0x01006d58
extern const wchar_t strString[] = L"";

// GLOBAL: MINESWEEPER 0x01006d5c
extern const wchar_t strBase[] = L"Base";

// GLOBAL: MINESWEEPER 0x01006d68
extern const wchar_t strUnknownState[] = L"Unknown state";

// GLOBAL: MINESWEEPER 0x01006d84
extern const wchar_t strBoardstylesBoa[] = L"/BoardStyles/BoardStyle";

// GLOBAL: MINESWEEPER 0x01006db4
extern const wchar_t strThumbnail[] = L"/@Thumbnail";

// GLOBAL: MINESWEEPER 0x01006dcc
extern const wchar_t strName_0[] = L"/@Name";

// GLOBAL: MINESWEEPER 0x01006ddc
extern const wchar_t strGamestylesGame[] = L"/GameStyles/GameStyle";

// GLOBAL: MINESWEEPER 0x01006e08
extern const wchar_t strA54922AccMinesw[] = L"|54922|ACC|Minesweeper//accessibility root node name";

// GLOBAL: MINESWEEPER 0x01006e80
extern const wchar_t strWinlosedialogy[] = L"WinLoseDialogY";

// GLOBAL: MINESWEEPER 0x01006ea0
extern const wchar_t strWinlosedialogx[] = L"WinLoseDialogX";

// GLOBAL: MINESWEEPER 0x01006ec0
extern const wchar_t strAutosavegameon[] = L"AutoSaveGameOnExit";

// GLOBAL: MINESWEEPER 0x01006ee8
extern const wchar_t strGamestyleindex[] = L"GameStyleIndex";

// GLOBAL: MINESWEEPER 0x01006f08
extern const wchar_t strBoardstyleinde[] = L"BoardStyleIndex";

// GLOBAL: MINESWEEPER 0x01006f28
extern const wchar_t strCustommines[] = L"CustomMines";

// GLOBAL: MINESWEEPER 0x01006f40
extern const wchar_t strCustomheight[] = L"CustomHeight";

// GLOBAL: MINESWEEPER 0x01006f5c
extern const wchar_t strCustomwidth[] = L"CustomWidth";

// GLOBAL: MINESWEEPER 0x01006f74
extern const wchar_t strPreferreddiffi[] = L"PreferredDifficulty";

// GLOBAL: MINESWEEPER 0x01006f9c
extern const wchar_t strUserandomart[] = L"UseRandomArt";

// GLOBAL: MINESWEEPER 0x01006fb8
extern const wchar_t strUserpreferskey[] = L"UserPrefersKeyboard";

// GLOBAL: MINESWEEPER 0x01006fe0
extern const wchar_t strTipsenabled[] = L"TipsEnabled";

// GLOBAL: MINESWEEPER 0x01006ff8
extern const wchar_t strQuestionmarkse[] = L"QuestionMarksEnabled";

// GLOBAL: MINESWEEPER 0x01007024
extern const wchar_t strAnimationsenab[] = L"AnimationsEnabled";

// GLOBAL: MINESWEEPER 0x01007048
extern const wchar_t strSoundenabled[] = L"SoundEnabled";

// GLOBAL: MINESWEEPER 0x01007064
extern const wchar_t strAutocontinuesa[] = L"AutoContinueSaveGames";

// GLOBAL: MINESWEEPER 0x01007090
extern const wchar_t strFirstplay[] = L"FirstPlay";

// GLOBAL: MINESWEEPER 0x010070a4
extern const wchar_t strGame[] = L"Game";

// GLOBAL: MINESWEEPER 0x010070b0
extern const wchar_t strGamestats[] = L"GameStats";

// GLOBAL: MINESWEEPER 0x010070c4
extern const wchar_t strCouldnTWriteGa[] = L"Couldn't write game save file";

// GLOBAL: MINESWEEPER 0x01007100
extern const wchar_t strCouldnTWriteSe[] = L"Couldn't write settings file";

// GLOBAL: MINESWEEPER 0x01007140
extern const wchar_t strSettingsSaveDi[] = L"Settings save differs in version from exe (";

// GLOBAL: MINESWEEPER 0x01007198
extern const wchar_t strVs[] = L" vs ";

// GLOBAL: MINESWEEPER 0x010071a4
extern const wchar_t strCreatingNew[] = L") -- creating new";

// GLOBAL: MINESWEEPER 0x010071c8
extern const wchar_t strNoVersionExist[] = L"No version exists in save game -- creating new";

// GLOBAL: MINESWEEPER 0x01007228
extern const wchar_t strNewgame[] = L"-newgame";

// GLOBAL: MINESWEEPER 0x0100723c
extern const wchar_t strXmlSettingsLoa[] = L"Xml settings load failed";

// GLOBAL: MINESWEEPER 0x01007270
extern const wchar_t strSaveversion[] = L"/SaveVersion";

// GLOBAL: MINESWEEPER 0x0100728c
extern const wchar_t strRestart[] = L"Restart";

// GLOBAL: MINESWEEPER 0x010072ac
extern const wchar_t strStart[] = L"Start";

// GLOBAL: MINESWEEPER 0x010072c4
extern const wchar_t strCurrentstreakt[] = L"CurrentStreakTypeIsWin";

// GLOBAL: MINESWEEPER 0x010072f4
extern const wchar_t strCurrentstreak[] = L"CurrentStreak";

// GLOBAL: MINESWEEPER 0x01007310
extern const wchar_t strLongestlosestr[] = L"LongestLoseStreak";

// GLOBAL: MINESWEEPER 0x01007334
extern const wchar_t strLongestwinstre[] = L"LongestWinStreak";

// GLOBAL: MINESWEEPER 0x01007358
extern const wchar_t strHighscores[] = L"HighScores";

// GLOBAL: MINESWEEPER 0x01007370
extern const wchar_t strAveragescore[] = L"AverageScore";

// GLOBAL: MINESWEEPER 0x0100738c
extern const wchar_t strHighestscore[] = L"HighestScore";

// GLOBAL: MINESWEEPER 0x010073a8
extern const wchar_t strLowestscore[] = L"LowestScore";

// GLOBAL: MINESWEEPER 0x010073c0
extern const wchar_t strGamesplayed[] = L"GamesPlayed";

// GLOBAL: MINESWEEPER 0x010073d8
extern const wchar_t strGameswon[] = L"GamesWon";

// GLOBAL: MINESWEEPER 0x010073ec
extern const wchar_t strGamestat[] = L"GameStat";

// GLOBAL: MINESWEEPER 0x0100740c
extern const wchar_t strIndividualstat[] = L"IndividualStats";

// GLOBAL: MINESWEEPER 0x01007438
extern const wchar_t strTime_0[] = L"Time";

// GLOBAL: MINESWEEPER 0x01007444
extern const wchar_t strScore[] = L"Score";

// GLOBAL: MINESWEEPER 0x01007450
extern const wchar_t strHighscore[] = L"HighScore";

// GLOBAL: MINESWEEPER 0x01007464
extern const wchar_t strNull[] = L"(null)";

// GLOBAL: MINESWEEPER 0x01007478
extern const wchar_t strMshelpWindowsI[] = L"mshelp://windows/?id=ea853d89-9242-48a8-a655-20c5bf92a90e";

// GLOBAL: MINESWEEPER 0x01007558
extern const wchar_t strFilesDll[] = L"files.dll";

// GLOBAL: MINESWEEPER 0x0100756c
extern const wchar_t strArial[] = L"Arial";

// GLOBAL: MINESWEEPER 0x010075e0
extern const wchar_t strMinesweeper[] = L"Minesweeper";

// GLOBAL: MINESWEEPER 0x010075f8
extern const wchar_t strMinesweeperDll[] = L"Minesweeper.dll";

// GLOBAL: MINESWEEPER 0x01007618
extern const wchar_t strA41308Splashscr[] = L"|41308|SplashScreen|LOADING// Splash screen text";

// GLOBAL: MINESWEEPER 0x01007680
extern const wchar_t strA63004Splashscr[] = L"|63004|SplashScreen|Segoe UI// Splash screen font";

// GLOBAL: MINESWEEPER 0x010076e8
extern const wchar_t strA63357Splashscr[] = L"|63357|SplashScreen|60// Splash screen font size";

// GLOBAL: MINESWEEPER 0x01007750
extern const wchar_t strHelpEntryIdGam[] = L"HELP_ENTRY_ID_GAMES_MINESWEEPER_HELP";

// GLOBAL: MINESWEEPER 0x010077b0
extern const wchar_t strMicrosoftGames[] = L"\\Microsoft Games\\Minesweeper\\Minesweeper.exe";

// GLOBAL: MINESWEEPER 0x0100780c
extern const wchar_t strA44037UiMineswe[] = L"|44037|UI|Minesweeper//Title";

// GLOBAL: MINESWEEPER 0x01007848
extern const wchar_t strString2[] = L"0";

// GLOBAL: MINESWEEPER 0x01007850
extern const wchar_t strPwszValueName[] = L"Shell-InBoxGames-Minesweeper-EnableGame";

// GLOBAL: MINESWEEPER 0x010078c8
extern const wchar_t strBeginner[] = L"Beginner";

// GLOBAL: MINESWEEPER 0x010078dc
extern const wchar_t strIntermediate[] = L"Intermediate";

// GLOBAL: MINESWEEPER 0x010078f8
extern const wchar_t strAdvanced[] = L"Advanced";

// GLOBAL: MINESWEEPER 0x0100790c
extern const wchar_t strCustom[] = L"Custom";

// GLOBAL: MINESWEEPER 0x01007928
extern const wchar_t strA42480UiDifficu[] = L"|42480|UI_DIFFICULTY|Beginner//beginner difficulty";

// GLOBAL: MINESWEEPER 0x01007990
extern const wchar_t strA56413UiDifficu[] = L"|56413|UI_DIFFICULTY|Intermediate//Intermediate difficulty";

// GLOBAL: MINESWEEPER 0x01007a08
extern const wchar_t strA57645UiDifficu[] = L"|57645|UI_DIFFICULTY|Advanced//Advanced difficulty";

// GLOBAL: MINESWEEPER 0x01007a70
extern const wchar_t strA55644UiDifficu[] = L"|55644|UI_DIFFICULTY|Custom//Custom difficulty";

// GLOBAL: MINESWEEPER 0x01007ad0
extern const wchar_t strBoardlogic[] = L"BoardLogic";

// GLOBAL: MINESWEEPER 0x01007ae8
extern const wchar_t strLoadsave[] = L"LoadSave";

// GLOBAL: MINESWEEPER 0x01007afc
extern const wchar_t strSound[] = L"Sound";

// GLOBAL: MINESWEEPER 0x01007b08
extern const wchar_t strScoring[] = L"Scoring";

// GLOBAL: MINESWEEPER 0x01007b18
extern const wchar_t strGeneral[] = L"General";

// GLOBAL: MINESWEEPER 0x01007b28
extern const wchar_t strErr[] = L"Err";

// GLOBAL: MINESWEEPER 0x01007b30
extern const wchar_t strWarn[] = L"Warn";

// GLOBAL: MINESWEEPER 0x01007b3c
extern const wchar_t strEvents[] = L"Events";

// GLOBAL: MINESWEEPER 0x01007b54
extern const wchar_t strS_0[] = L"<%s>";

// GLOBAL: MINESWEEPER 0x01007b60
extern const wchar_t strS_2[] = L"</%s>\n";

// GLOBAL: MINESWEEPER 0x01007b70
extern const wchar_t strD[] = L"%d";

// GLOBAL: MINESWEEPER 0x01007b80
extern const wchar_t strS_1[] = L"%s";

// GLOBAL: MINESWEEPER 0x01007b88
extern const wchar_t strFalse[] = L"false";

// GLOBAL: MINESWEEPER 0x01007b94
extern const wchar_t strTrue[] = L"true";

// GLOBAL: MINESWEEPER 0x01007ba0
extern const wchar_t strI64u[] = L"%I64u";

// GLOBAL: MINESWEEPER 0x01007bb4
extern const wchar_t strT[] = L"T";

// GLOBAL: MINESWEEPER 0x01007bb8
extern const wchar_t strC[] = L"%c";

// GLOBAL: MINESWEEPER 0x01007bc0
extern const wchar_t strInvalidDigitIn[] = L"Invalid digit in save grid";

// GLOBAL: MINESWEEPER 0x01007bf8
extern const wchar_t strCorruptInvalid[] = L"Corrupt/invalid save file";

// GLOBAL: MINESWEEPER 0x01007c30
extern const wchar_t strInvalidMineVal[] = L"Invalid mine value in save grid";

// GLOBAL: MINESWEEPER 0x01007c90
extern const wchar_t strStashLoadfileU_3[] = L"Stash::LoadFile(): Unable to read buffer count from %s";

// GLOBAL: MINESWEEPER 0x01007d00
extern const wchar_t strStashLoadfileU_0[] = L"Stash::LoadFile(): Unable to read size of buffer[%d] from %s";

// GLOBAL: MINESWEEPER 0x01007d80
extern const wchar_t strStashLoadfileU_1[] = L"Stash::LoadFile(): Unable to read buffer[%d] from %s";

// GLOBAL: MINESWEEPER 0x01007df0
extern const wchar_t strStashLoadfileU_2[] = L"Stash::LoadFile(): Unable to allocate buffer[%d] for %s";

// GLOBAL: MINESWEEPER 0x01007e60
extern const wchar_t strStashLoadfileU_4[] = L"Stash::LoadFile(): Unable to allocate buffer object[%d] for %s";

// GLOBAL: MINESWEEPER 0x01007ee0
extern const wchar_t strStashLoadfileU[] = L"Stash::LoadFile(): Unable to open %s";

// GLOBAL: MINESWEEPER 0x01007f30
extern const wchar_t strStashLoadfileU_5[] = L"Stash::LoadFile(): Unable to read Rich Game Media header from %s";

// GLOBAL: MINESWEEPER 0x01007fb8
extern const wchar_t strStashLoadxmlfi[] = L"Stash::LoadXMLFile(): Unable to open %s";

// GLOBAL: MINESWEEPER 0x01008008
extern const wchar_t strStashSavefileU_2[] = L"Stash::SaveFile(): Unable to write buffer count to %s";

// GLOBAL: MINESWEEPER 0x01008078
extern const wchar_t strStashSavefileU_1[] = L"Stash::SaveFile(): Unable to write size of buffer[%d] to %s";

// GLOBAL: MINESWEEPER 0x010080f0
extern const wchar_t strStashSavefileU[] = L"Stash::SaveFile(): Unable to write buffer[%d] to %s";

// GLOBAL: MINESWEEPER 0x01008158
extern const wchar_t strStashSavefileB[] = L"Stash::SaveFile(): Buffer[%d] doesn't exist in %s";

// GLOBAL: MINESWEEPER 0x010081c0
extern const wchar_t strStashSavefileU_3[] = L"Stash::SaveFile(): Unable to write Rich Game Media header to %s";

// GLOBAL: MINESWEEPER 0x01008240
extern const wchar_t strRgmhThumbnailM[] = L"RGMH_Thumbnail_Minesweeper.png";

// GLOBAL: MINESWEEPER 0x01008280
extern const wchar_t strStashSavefileU_0[] = L"Stash::SaveFile(): Unable to open %s";

// GLOBAL: MINESWEEPER 0x010082d0
extern const wchar_t strStashSavefileM[] = L"Stash::SaveFile(): Missing save filename";

// GLOBAL: MINESWEEPER 0x01008328
extern const wchar_t strStashGetbuffer[] = L"Stash::GetBuffer(): Invalid buffer id(%u)";

// GLOBAL: MINESWEEPER 0x01008380
extern const wchar_t strStashSetbuffer_0[] = L"Stash::SetBuffer(): Unable to allocate buffer object[%u]";

// GLOBAL: MINESWEEPER 0x010083f8
extern const wchar_t strStashSetbuffer[] = L"Stash::SetBuffer(): Unable to allocate buffer[%u]";

// GLOBAL: MINESWEEPER 0x01008474
extern const wchar_t strShowtipmessage[] = L"ShowTipMessage( %s )";

// GLOBAL: MINESWEEPER 0x010084b8
extern const wchar_t strA50781UiSegoeUi[] = L"|50781|UI|Segoe UI// Font for tile numbers";

// GLOBAL: MINESWEEPER 0x0100851c
extern const wchar_t strScanbarAnimati[] = L"Scanbar animation complete";

// GLOBAL: MINESWEEPER 0x01008558
extern const wchar_t strA43410AccTimeEl[] = L"|43410|ACC|Time elapsed: %1//accessibility time elapsed description";

// GLOBAL: MINESWEEPER 0x010085e0
extern const wchar_t strA43727AccMinesR[] =
    L"|43727|ACC|Mines remaining: %1//accessibility mines remaining description";

// GLOBAL: MINESWEEPER 0x01008698
extern const wchar_t strClearAnimation[] = L"Clear Animations";

// GLOBAL: MINESWEEPER 0x010086c0
extern const wchar_t strCouldnTFindUnf[] = L"Couldn't find unflaged mine tile on secondary reveal failure";

// GLOBAL: MINESWEEPER 0x0100873c
extern const wchar_t strRefreshDoneDir[] = L"Refresh done: dirtyCount = %d";

// GLOBAL: MINESWEEPER 0x01008778
extern const wchar_t strRefresh[] = L"Refresh";

// GLOBAL: MINESWEEPER 0x01008788
extern const wchar_t strRefreshForced[] = L"Refresh (forced)";

// GLOBAL: MINESWEEPER 0x010087b0
extern const wchar_t strCouldnTLoadCus[] = L"Couldn't load custom back pieces";

// GLOBAL: MINESWEEPER 0x010087f8
extern const wchar_t strSharedPanelcus_4[] = L"/Shared/PanelCustomTopRightVertXml";

// GLOBAL: MINESWEEPER 0x01008840
extern const wchar_t strSharedPanelcus_8[] = L"/Shared/PanelCustomTopRightHorzXml";

// GLOBAL: MINESWEEPER 0x01008888
extern const wchar_t strSharedPanelcus_1[] = L"/Shared/PanelCustomTopLeftVertXml";

// GLOBAL: MINESWEEPER 0x010088d0
extern const wchar_t strSharedPanelcus_9[] = L"/Shared/PanelCustomTopLeftHorzXml";

// GLOBAL: MINESWEEPER 0x01008918
extern const wchar_t strSharedPanelcus_3[] = L"/Shared/PanelCustomBottomRightVertXml";

// GLOBAL: MINESWEEPER 0x01008968
extern const wchar_t strSharedPanelcus_2[] = L"/Shared/PanelCustomBottomRightHorzXml";

// GLOBAL: MINESWEEPER 0x010089b8
extern const wchar_t strSharedPanelcus_7[] = L"/Shared/PanelCustomBottomLeftVertXml";

// GLOBAL: MINESWEEPER 0x01008a08
extern const wchar_t strSharedPanelcus_6[] = L"/Shared/PanelCustomBottomLeftHorzXml";

// GLOBAL: MINESWEEPER 0x01008a54
extern const wchar_t strAttachCustomBa[] = L"Attach custom back";

// GLOBAL: MINESWEEPER 0x01008a7c
extern const wchar_t strDestroyCanvas[] = L"Destroy Canvas";

// GLOBAL: MINESWEEPER 0x01008ab0
extern const wchar_t strCreateTiles[] = L"Create tiles";

// GLOBAL: MINESWEEPER 0x01008acc
extern const wchar_t strSharedLabelhei[] = L"/Shared/LabelHeight";

// GLOBAL: MINESWEEPER 0x01008af4
extern const wchar_t strSharedLabelwid[] = L"/Shared/LabelWidth";

// GLOBAL: MINESWEEPER 0x01008b1c
extern const wchar_t strSharedLabelyof[] = L"/Shared/LabelYOffset";

// GLOBAL: MINESWEEPER 0x01008b48
extern const wchar_t strSharedLabelxof[] = L"/Shared/LabelXOffset";

// GLOBAL: MINESWEEPER 0x01008b74
extern const wchar_t strMineexplodeyof[] = L"/MineExplodeYOffset";

// GLOBAL: MINESWEEPER 0x01008b9c
extern const wchar_t strMineexplodexof[] = L"/MineExplodeXOffset";

// GLOBAL: MINESWEEPER 0x01008bc4
extern const wchar_t strTileshadowuppe[] = L"/TileShadowUpperXml";

// GLOBAL: MINESWEEPER 0x01008bec
extern const wchar_t strTileshadowleft[] = L"/TileShadowLeftXml";

// GLOBAL: MINESWEEPER 0x01008c14
extern const wchar_t strNumbersxml[] = L"/NumbersXml";

// GLOBAL: MINESWEEPER 0x01008c2c
extern const wchar_t strQuestionmarkxm[] = L"/QuestionMarkXml";

// GLOBAL: MINESWEEPER 0x01008c50
extern const wchar_t strXxml[] = L"/XXml";

// GLOBAL: MINESWEEPER 0x01008c5c
extern const wchar_t strFlagxml[] = L"/FlagXml";

// GLOBAL: MINESWEEPER 0x01008c70
extern const wchar_t strMinexml[] = L"/MineXml";

// GLOBAL: MINESWEEPER 0x01008c84
extern const wchar_t strPressedtilespr[] = L"/PressedTileSpriteXml";

// GLOBAL: MINESWEEPER 0x01008cb0
extern const wchar_t strHilitetilespri[] = L"/HiliteTileSpriteXml";

// GLOBAL: MINESWEEPER 0x01008cdc
extern const wchar_t strNormaltilespri[] = L"/NormalTileSpriteXml";

// GLOBAL: MINESWEEPER 0x01008d08
extern const wchar_t strSharedAlphaqui[] = L"/Shared/AlphaQuickFadeInAnimXml";

// GLOBAL: MINESWEEPER 0x01008d48
extern const wchar_t strSharedAlphaqui_1[] = L"/Shared/AlphaQuickFadeOutAnimXml";

// GLOBAL: MINESWEEPER 0x01008d90
extern const wchar_t strSharedAlphaqui_0[] = L"/Shared/AlphaQuickPulseAnimSpecXml";

// GLOBAL: MINESWEEPER 0x01008dd8
extern const wchar_t strDisarmanimspec[] = L"/DisarmAnimSpecXml";

// GLOBAL: MINESWEEPER 0x01008e00
extern const wchar_t strDisarmanimxml[] = L"/DisarmAnimXml";

// GLOBAL: MINESWEEPER 0x01008e20
extern const wchar_t strBadguessanimsp[] = L"/BadGuessAnimSpecXml";

// GLOBAL: MINESWEEPER 0x01008e4c
extern const wchar_t strBadguessanimxm[] = L"/BadGuessAnimXml";

// GLOBAL: MINESWEEPER 0x01008e70
extern const wchar_t strPlayonlyfirstl[] = L"/PlayOnlyFirstLoseSound";

// GLOBAL: MINESWEEPER 0x01008ea0
extern const wchar_t strTilesetY[] = L"/Tileset/Y";

// GLOBAL: MINESWEEPER 0x01008eb8
extern const wchar_t strTilesetX[] = L"/Tileset/X";

// GLOBAL: MINESWEEPER 0x01008ed0
extern const wchar_t strMineslabelHeig[] = L"/MinesLabel/Height";

// GLOBAL: MINESWEEPER 0x01008ef8
extern const wchar_t strMineslabelWidt[] = L"/MinesLabel/Width";

// GLOBAL: MINESWEEPER 0x01008f1c
extern const wchar_t strMineslabelX[] = L"/MinesLabel/X";

// GLOBAL: MINESWEEPER 0x01008f38
extern const wchar_t strMineslabelY[] = L"/MinesLabel/Y";

// GLOBAL: MINESWEEPER 0x01008f54
extern const wchar_t strPanellabeltext[] = L"/PanelLabelTextColor";

// GLOBAL: MINESWEEPER 0x01008f80
extern const wchar_t strTimelabelHeigh[] = L"/TimeLabel/Height";

// GLOBAL: MINESWEEPER 0x01008fa4
extern const wchar_t strTimelabelWidth[] = L"/TimeLabel/Width";

// GLOBAL: MINESWEEPER 0x01008fc8
extern const wchar_t strTimelabelX[] = L"/TimeLabel/X";

// GLOBAL: MINESWEEPER 0x01008fe4
extern const wchar_t strTimelabelY[] = L"/TimeLabel/Y";

// GLOBAL: MINESWEEPER 0x01009000
extern const wchar_t strMineimageX[] = L"/MineImage/X";

// GLOBAL: MINESWEEPER 0x0100901c
extern const wchar_t strMineimageY[] = L"/MineImage/Y";

// GLOBAL: MINESWEEPER 0x01009038
extern const wchar_t strTimeimageX[] = L"/TimeImage/X";

// GLOBAL: MINESWEEPER 0x01009054
extern const wchar_t strTimeimageY[] = L"/TimeImage/Y";

// GLOBAL: MINESWEEPER 0x01009070
extern const wchar_t strMineslabelback[] = L"/MinesLabelBack/X";

// GLOBAL: MINESWEEPER 0x01009094
extern const wchar_t strMineslabelback_0[] = L"/MinesLabelBack/Y";

// GLOBAL: MINESWEEPER 0x010090b8
extern const wchar_t strTimelabelbackX[] = L"/TimeLabelBack/X";

// GLOBAL: MINESWEEPER 0x010090dc
extern const wchar_t strTimelabelbackY[] = L"/TimeLabelBack/Y";

// GLOBAL: MINESWEEPER 0x01009100
extern const wchar_t strSharedDisarmsc[] = L"/Shared/DisarmScanBarAnimXml";

// GLOBAL: MINESWEEPER 0x0100913c
extern const wchar_t strTips[] = L"/Tips";

// GLOBAL: MINESWEEPER 0x01009148
extern const wchar_t strA46872AccMinesR[] = L"|46872|ACC|Mines Remaining//accessibility mines remaining name";

// GLOBAL: MINESWEEPER 0x010091c8
extern const wchar_t strA54387AccTimeAc[] = L"|54387|ACC|Time//accessibility time elapsed name";

// GLOBAL: MINESWEEPER 0x0100922c
extern const wchar_t strLabel[] = L"Label";

// GLOBAL: MINESWEEPER 0x01009238
extern const wchar_t strA51718AccStatus[] = L"|51718|ACC|Status information//accessibility description";

// GLOBAL: MINESWEEPER 0x010092ac
extern const wchar_t strLosetilecolor[] = L"/LoseTileColor";

// GLOBAL: MINESWEEPER 0x010092cc
extern const wchar_t strSharedPanelclo[] = L"/Shared/PanelClockSpriteXml";

// GLOBAL: MINESWEEPER 0x01009304
extern const wchar_t strPanelminesprit[] = L"/PanelMineSpriteXml";

// GLOBAL: MINESWEEPER 0x0100932c
extern const wchar_t strNumberpanelspr[] = L"/NumberPanelSpriteXml";

// GLOBAL: MINESWEEPER 0x01009358
extern const wchar_t strSharedDisarmsc_0[] = L"/Shared/DisarmScanBarXml";

// GLOBAL: MINESWEEPER 0x0100938c
extern const wchar_t strLayouts[] = L"/Layouts/";

// GLOBAL: MINESWEEPER 0x010093a0
extern const wchar_t strLayout[] = L"Layout";

// GLOBAL: MINESWEEPER 0x010093b0
extern const wchar_t strAudio[] = L"/Audio";

// GLOBAL: MINESWEEPER 0x010093c0
extern const wchar_t strSharedMaxmines_0[] = L"/Shared/MaxMinesPercent";

// GLOBAL: MINESWEEPER 0x010093f0
extern const wchar_t strSharedMaxmines[] = L"/Shared/MaxMines";

// GLOBAL: MINESWEEPER 0x01009414
extern const wchar_t strSharedMinmines[] = L"/Shared/MinMines";

// GLOBAL: MINESWEEPER 0x01009438
extern const wchar_t strSharedMaxboard_0[] = L"/Shared/MaxBoardWidth";

// GLOBAL: MINESWEEPER 0x01009464
extern const wchar_t strSharedMinboard_0[] = L"/Shared/MinBoardWidth";

// GLOBAL: MINESWEEPER 0x01009490
extern const wchar_t strSharedMaxboard[] = L"/Shared/MaxBoardHeight";

// GLOBAL: MINESWEEPER 0x010094c0
extern const wchar_t strSharedMinboard[] = L"/Shared/MinBoardHeight";

// GLOBAL: MINESWEEPER 0x010094f0
extern const wchar_t strLoadArt[] = L"Load art";

// GLOBAL: MINESWEEPER 0x01009504
extern const wchar_t strResetUiBoardCa[] = L"Reset UI Board canvas";

// GLOBAL: MINESWEEPER 0x01009530
extern const wchar_t strInitializingUi[] = L"Initializing UIBoardCanvas";

// GLOBAL: MINESWEEPER 0x010095b8
extern const wchar_t strA58436OptionsTh[] =
    L"|58436|OPTIONS|The number of mines must be between %1!d! and %2!d! based on your current width and height settings.";

// GLOBAL: MINESWEEPER 0x010096a0
extern const wchar_t strNoListItemSele[] = L"No list item selected";

// GLOBAL: MINESWEEPER 0x010096d0
extern const wchar_t strTooManyHighSco[] = L"Too many high scores for dialog";

// GLOBAL: MINESWEEPER 0x01009710
extern const wchar_t strA45651UiStatsdl[] = L"|45651|UI_STATSDLG|Current streak: %1!d! losses//current streak (lose)";

// GLOBAL: MINESWEEPER 0x010097a0
extern const wchar_t strA49052UiStatsdl[] = L"|49052|UI_STATSDLG|Current streak: %1!d! loss// current streak (lose)";

// GLOBAL: MINESWEEPER 0x01009830
extern const wchar_t strA43725UiStatsdl[] = L"|43725|UI_STATSDLG|Current: %1!d! wins// current streak (win)";

// GLOBAL: MINESWEEPER 0x010098b0
extern const wchar_t strA49206UiStatsdl[] = L"|49206|UI_STATSDLG|Current: %1!d! win// current streak (win)";

// GLOBAL: MINESWEEPER 0x01009930
extern const wchar_t strA58458UiStatsdl[] = L"|58458|UI_STATSDLG|Longest winning streak: %1!d!//most wins";

// GLOBAL: MINESWEEPER 0x010099a8
extern const wchar_t strA61345UiStatsdl[] = L"|61345|UI_STATSDLG|Longest losing streak: %1!d!//most losses";

// GLOBAL: MINESWEEPER 0x01009a28
extern const wchar_t strA53163UiStatsdl[] = L"|53163|UI_STATSDLG|Win percentage: %1!d!%%//percent won";

// GLOBAL: MINESWEEPER 0x01009a98
extern const wchar_t strA55748UiStatsdl[] = L"|55748|UI_STATSDLG|Games won: %1!d!//games won";

// GLOBAL: MINESWEEPER 0x01009af8
extern const wchar_t strA44427UiStatsdl[] = L"|44427|UI_STATSDLG|Games played: %1!d!//games played";

// GLOBAL: MINESWEEPER 0x01009b68
extern const wchar_t strA56311UiLosedlg[] = L"|56311|UI_LOSEDLG|Time: %1!d! second//time (sec) single";

// GLOBAL: MINESWEEPER 0x01009bd8
extern const wchar_t strA56310UiLosedlg[] = L"|56310|UI_LOSEDLG|Time: %1!d! seconds//time (sec) plural";

// GLOBAL: MINESWEEPER 0x01009c50
extern const wchar_t strA50159UiLosedlg[] = L"|50159|UI_LOSEDLG|Date: %1//current date";

// GLOBAL: MINESWEEPER 0x01009ca8
extern const wchar_t strA52125UiLosedlg[] = L"|52125|UI_LOSEDLG|Best time: %1!d! second//best time (sec) single";

// GLOBAL: MINESWEEPER 0x01009d30
extern const wchar_t strA52124UiLosedlg[] = L"|52124|UI_LOSEDLG|Best time: %1!d! seconds//best time (sec) plural";

// GLOBAL: MINESWEEPER 0x01009db8
extern const wchar_t strA44696UiLosedlg[] = L"|44696|UI_LOSEDLG|Percentage: %1!d!%%//percent won";

// GLOBAL: MINESWEEPER 0x01009e20
extern const wchar_t strA63054UiLosedlg[] = L"|63054|UI_LOSEDLG|Games won: %1!d!//games won";

// GLOBAL: MINESWEEPER 0x01009e80
extern const wchar_t strA42103UiLosedlg[] = L"|42103|UI_LOSEDLG|Games played: %1!d!//games played";

// GLOBAL: MINESWEEPER 0x01009ee8
extern const wchar_t strA44981ClaUiDial[] = L"|44981|CLA_UI_dialog|Game Lost// dialog for losing";

// GLOBAL: MINESWEEPER 0x01009f50
extern const wchar_t strA63615UiWindlgT[] = L"|63615|UI_WINDLG|Time: %1!d! seconds//time (sec)";

// GLOBAL: MINESWEEPER 0x01009fb8
extern const wchar_t strA49826UiWindlgD[] = L"|49826|UI_WINDLG|Date: %1//current date";

// GLOBAL: MINESWEEPER 0x0100a008
extern const wchar_t strA52894UiWindlgB[] = L"|52894|UI_WINDLG|Best time: %1!d! seconds//best time (sec)";

// GLOBAL: MINESWEEPER 0x0100a080
extern const wchar_t strA55124UiWindlgP[] = L"|55124|UI_WINDLG|Percentage: %1!d!%%//percent won";

// GLOBAL: MINESWEEPER 0x0100a0e8
extern const wchar_t strA59196UiWindlgG[] = L"|59196|UI_WINDLG|Games won: %1!d!//games won";

// GLOBAL: MINESWEEPER 0x0100a148
extern const wchar_t strA59264UiWindlgG[] = L"|59264|UI_WINDLG|Games played: %1!d!//games played";

// GLOBAL: MINESWEEPER 0x0100a1b0
extern const wchar_t strA43236ClaUiDial[] = L"|43236|CLA_UI_dialog|Game Won// dialog for winning";

// GLOBAL: MINESWEEPER 0x0100a218
extern const wchar_t strA42352Changeapp[] =
    L"|42352|ChangeApp|&Randomly choose game style and board// Checkbox for random selection";

// GLOBAL: MINESWEEPER 0x0100a2c8
extern const wchar_t strA42351Changeapp[] = L"|42351|ChangeApp|Select Board// Label above second listview";

// GLOBAL: MINESWEEPER 0x0100a340
extern const wchar_t strA42350Changeapp[] = L"|42350|ChangeApp|Select Game Style// Label above top listview";

// GLOBAL: MINESWEEPER 0x0100a3c0
extern const wchar_t strA57833UiStatsMi[] =
    L"|57833|UI_STATS|Minesweeper Statistics//statistics dialog title (no username)";

// GLOBAL: MINESWEEPER 0x0100a460
extern const wchar_t strA47675UiStatsMi[] =
    L"|47675|UI_STATS|Minesweeper Statistics - %1//statistics dialog title (with username)";

// GLOBAL: MINESWEEPER 0x0100a528
extern const wchar_t strTripanimationc[] = L"TripAnimationComplete";

// GLOBAL: MINESWEEPER 0x0100a554
extern const wchar_t strQuickalphafade[] = L"QuickAlphaFadeInComplete";

// GLOBAL: MINESWEEPER 0x0100a588
extern const wchar_t strDisarmanimatio[] = L"DisarmAnimationComplete";

// GLOBAL: MINESWEEPER 0x0100a5b8
extern const wchar_t strA46936AccReveal[] = L"|46936|ACC|Reveal tile//accessibility default action";

// GLOBAL: MINESWEEPER 0x0100a628
extern const wchar_t strUnknownTileSta[] = L"Unknown tile stat in tile refresh";

// GLOBAL: MINESWEEPER 0x0100a670
extern const wchar_t strA51167AccRow1DC[] =
    L"|51167|ACC|Row %1!d!, Column %2!d! Tile (Cleared). No Mines Surrounding.//accessibility description";

// GLOBAL: MINESWEEPER 0x0100a738
extern const wchar_t strA43121AccRow1DC[] =
    L"|43121|ACC|Row %1!d!, Column %2!d! Tile (Concealed with Question Mark).//accessibility description";

// GLOBAL: MINESWEEPER 0x0100a800
extern const wchar_t strA57058AccRow1DC[] =
    L"|57058|ACC|Row %1!d!, Column %2!d! Tile (Concealed and Flagged).//accessibility description";

// GLOBAL: MINESWEEPER 0x0100a8b8
extern const wchar_t strA55018AccRow1DC[] =
    L"|55018|ACC|Row %1!d!, Column %2!d! Tile (Concealed).//accessibility description";

// GLOBAL: MINESWEEPER 0x0100a958
extern const wchar_t strA55891AccRow1DC[] =
    L"|55891|ACC|Row %1!d!, Column %2!d! Tile (Cleared). %3!d! Mine(s) Surrounding.//accessibility description";

// GLOBAL: MINESWEEPER 0x0100aa30
extern const wchar_t strA52002AccRow1DC[] = L"|52002|ACC|Row %1!d!, Column %2!d! Tile//accessibility tile name";

// GLOBAL: MINESWEEPER 0x0100aab8
extern const wchar_t strA42417AccRow1DA[] = L"|42417|ACC|Row %1!d!//accessibility row (container) id";

// GLOBAL: MINESWEEPER 0x0100ab34
extern const wchar_t strAttributeNotDe[] = L" attribute not defined in ";

// GLOBAL: MINESWEEPER 0x01006a90
extern const wchar_t strSlash[] = L"/";

// GLOBAL: MINESWEEPER 0x0100791c
extern const wchar_t strUnknown[] = L"???";

// GLOBAL: MINESWEEPER 0x01007b4c
extern const wchar_t strTab[] = L"\t";

// GLOBAL: MINESWEEPER 0x01007b50
extern const wchar_t strNewline[] = L"\n";

// GLOBAL: MINESWEEPER 0x01007b78
extern const wchar_t strFloatF[] = L"%f";

// GLOBAL: MINESWEEPER 0x01007bac
extern const wchar_t strComma[] = L",";

// GLOBAL: MINESWEEPER 0x01007bb0
extern const wchar_t strF[] = L"F";
