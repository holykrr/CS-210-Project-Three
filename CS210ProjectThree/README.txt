Corner Grocer - CS 210 Project Three (Item Tracking)

Kevin Rankin
Date: February 22, 2026

WHAT THIS PROGRAM DOES
- Reads CS210_Project_Three_Input_File.txt at startup (file input).
- Counts how many times each item appears using a map (key=item, value=count).
- Automatically writes frequency.dat at startup as a backup (file output).
- Provides a menu:
  1) Look up a single item frequency
  2) Print all item frequencies
  3) Print histogram
  4) Exit

FILES INCLUDED
- main.cpp
- ItemTracker.h
- ItemTracker.cpp
- CS210_Project_Three_Input_File.txt (test input provided by SNHU prompt)
- (Created when you run) frequency.dat

EXPECTED OUTPUT CHECK (using the included input file)
Option 2 should print:
apples 4
beets 3
broccoli 7
cantaloupe 2
cauliflower 6
celery 6
cranberries 10
cucumbers 9
garlic 8
limes 1
onions 4
peaches 5
pears 1
peas 8
potatoes 5
pumpkins 2
radishes 3
spinach 5
yams 5
zucchini 10

Option 3 should print:
apples ****
beets ***
broccoli *******
cantaloupe **
cauliflower ******
celery ******
cranberries **********
cucumbers *********
garlic ********
limes *
onions ****
peaches *****
pears *
peas ********
potatoes *****
pumpkins **
radishes ***
spinach *****
yams *****
zucchini **********

RUNNING IN VISUAL STUDIO (quick to-do list)
1) Create a new C++ Console App project.
2) Add main.cpp, ItemTracker.h, ItemTracker.cpp to the project.
3) Ensure CS210_Project_Three_Input_File.txt is in your Working Directory.
   (Project Properties > Debugging > Working Directory = $(ProjectDir))
4) Build + Run.
