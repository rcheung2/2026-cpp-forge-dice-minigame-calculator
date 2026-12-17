# 2026-cpp-forge-dice-minigame-calculator
This was an archived personal project from April 2026, and images of the Properties windows for the project files from OneDrive were added under archive-time-notes.

It is a small C++ program that happens to be somewhat applicable to a Forge of Empires dice minigame. I created this while attending a C++ class, MTH 4300 during the Spring 2026 semester, but as a personal side project that was not related to the class itself. Details of the class can be found at https://imomath.com/bmath/index.cgi?page=m4300M.

Disclaimer: I do not play Forge of Empires, but my brother does, and he showed me a dice minigame that I found interesting, which is why I created the program.

# Other Notes

There is also an image of some sketch work I did when planning out part of the project. It may be interesting and show the thought process behind some of the code, but it is not necessary for the project to run properly.

# General Description

The program will display the expected values of keeping various groups of dice in a Forge of Empires dice minigame. It will calculate the optimal dice to keep for each count and display them in a row.

Here is an example output:

```
Enter your five dice. (separated by spaces)
1 2 3 4 5
Current score: 9

Expected: 9 points if keeping everything.
Expected: 3.62731 points if keeping 4.
Expected: 3.75926 points if keeping 34.
Expected: 4.08333 points if keeping 345.
Expected: 5.66667 points if keeping 2345.
Expected: 3.47608 points if keeping nothing.

Recommended: keeping everything.
Expected score: 9

Press Ctrl+C to close the program.
```

# Step-by-Step Usage Instructions

1. Compile the binary file from the .cpp file (you can also use the provided .exe in this repository if you are on Windows)
2. Run the binary file, which will show up in a terminal.
3. Input your five dice into the program.
4. Use the expected values of the outputs as you wish.
5. If your game goes beyond one round, go back to Step 2.
