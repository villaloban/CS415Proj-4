# CS415Proj-4


## Team Members:
Anthony Villalobos, Joseph Rowland

## Instructions to Run Code:
#### Compile the code using: g++ -std=c++17 -Wall -Iheaders -o p3 main.cpp src/*.cpp
#### Run using: ./p3 _ depending on which files you want to run

#### Compile the Report: g++ -std=c++17 -O2 -Wall -Iheaders -o report report.cpp src/*.cpp
After generating the csv's grab a K value from the hash_k column and add replace your previous k with that one. This will be the number of buckets for task 1c's hash table. After updating make sure re compile afterward. 

#### Run the report using: ./report 8 8 100000 
The first argument is the last case in the comparison run.
The second is the case for the hash table.
The third is the starting bucket. 


