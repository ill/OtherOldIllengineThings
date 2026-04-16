#!/bin/bash

#finds all .cpp files recursively in a folder and prints them to a file
#arg 1: folder to "cd" into before doing the search so relative paths are correct
#arg 2: folder relative to arg 1 to look in
#arg 3: file name

cd $1

#Output the LOCAL_SRC_FILES makefile variable setter
echo LOCAL_SRC_FILES += \\ > $3

#Find all .cpp files recursively and pipe them through a thing that removes newlines
find $2 -name '*.cpp' | sed ':a;N;$!ba;s/\n/ \\\n/g' >> $3