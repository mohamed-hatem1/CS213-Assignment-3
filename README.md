How to run the GUI (Board Games)

CLion:
1. Put gui_main.cpp and CMakeLists.txt in the project folder with the game files and dic.txt.
2. Tools > CMake > Reload CMake Project.
3. Choose the target A3_GUI (next to the Run button) and press Run.

Visual Studio:
1. File > Open > Folder, choose the project folder.
2. Wait for CMake to finish, choose A3_GUI.exe as the startup item, then Run.

Notes:
- A3_Console is the console menu (main.cpp). A3_GUI is the window version.
- dic.txt is copied next to the exe automatically (needed for Word Tic-Tac-Toe).
- Needs C++17 or newer.
