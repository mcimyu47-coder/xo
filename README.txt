KRESTIK-NOLIK (Tic-Tac-Toe) - SIMPLIFIED VERSION
================================================

HOW TO BUILD (Windows)
  MinGW (g++):      double-click build.bat
  Visual Studio:    open "Developer Command Prompt", run build_msvc.bat
  Result: krestik.exe  (a ready-made krestik.exe is also included)

CONTROLS
  Mouse click : choose a menu button / place a mark
  R : restart the round     M : switch mode     ESC : back to menu / exit

FILES - read them in this order
  1. theme.h    colors, sizes, texts (like a CSS file)
  2. logic.h/.cpp   rules + computer players (Easy = random, Hard = Minimax)
  3. game.h/.cpp    game state + game flow (turns, scores, rounds)
  4. render.h/.cpp  drawing the screen (like canvas)
  5. main.cpp       window + events (click, key, timer)

HOW THE FILES TALK TO EACH OTHER
  main.cpp  --(click/key)-->  game.cpp  --(uses)-->  logic.cpp
  main.cpp  --(please draw)-->  render.cpp  (reads the Game, never changes it)

WHAT WAS SIMPLIFIED (compared to the first version)
  - No exceptions (try/catch/throw): invalid moves just return false
  - Minimax works on a COPY of the board, so no "undo the move" step
  - Plain Windows GDI instead of GDI+ (no startup/shutdown code, no wide strings)
  - No hover effects, no DPI scaling code
  - Plain enums instead of "enum class"; English names for variables/functions
  - One getWinner() function replaces golib() + golibChizigi()

NAME TRANSLATION (old Uzbek name -> new name)
  Board / yangiTaxta      -> Board / newBoard
  taxta                   -> board          katak       -> cell
  yurish                  -> (inside playMove)
  golib / golibChizigi    -> getWinner
  toldimi                 -> isFull         keyingiOyinchi -> otherPlayer
  aiOson / aiQiyin        -> easyMove / hardMove
  Oyin                    -> Game           Rejim -> Mode     Ekran -> Screen
  oyinniBoshlash          -> startGame      taxtaniTozalash -> resetRound
  rejimniAlmashtirish     -> switchMode     katakBosildi -> humanClick
  kompyuterNavbatidami    -> isComputerTurn kompyuterYuradi -> computerMove
  chizish                 -> drawEverything nimaUstida -> whatIsAt
  OynaFunksiyasi          -> WindowProc     navbat -> turn   tugadi -> roundOver
