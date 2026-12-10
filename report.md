# Task 3: Comparison


## Task 1a vs Task 1b: 
In the graph we see that the traditional Dynamic Programming had a significant amount of more basic operations compared to the Memory-function dynamic programming approach. This is because the traditional route takes up every cell where as the memory function only takes up what it needs, even though it takes up memory for the table. 



## Task 1c:
Both Vanilla and bit hash were pretty similar in number of basic operations, but it does look like the vanilla hash had a slight edge on the bit hash when our k value was 10^7. This makes vanilla the better choice.


## Task 1b vs Task 1c:
We chose the k = 10,000,000 because as we worked our way up from 10,000 - 10,000,000 we found that the vanilla hash operation count was being reduced the more we increased our k size. We tried working our way up even more but the space time tradeoff was not worth it as 50,000,000 used more buckets and only cut off a little more from the hashes. 
Task 1b takes up more space by storing directly on the table and searching for each answer on the table but its faster compared to 1c that only stores the answers it computes but on lookups it has to traverse a linked list giving it extra lookup time and making it slower than 1b.



## Task 2:
There are advantages to both the sort or the heap. In our graph we see that they tied twice, sort has less operations 3 times and heap had less operations 4 times. This is because how the data structure works as in the heap it takes an item out one by one as in a sort it sorts all the items up front. So in the heap it has less operations if greedy stops early otherwise it loses it's advantage and sort is the winner. 


## Task 1 vs Task 2:
While comparing task 1b and 2b we see that 2b obviously has less basic operations then 1b but the tradeoff is that it maybe could have found a better combination. While 1b may take more basic operations it will make sure it has the best % value. We can see that difference when we compare file p3 and p8.
For our grocery optimizer I would pick 1b as 2b can leave a lot of the budget unused when it could have came up with a more optimal combination. 



## Design Decisions:
For the design I thought of separating the files by task1, and task2 but when I asked claude how the structure could be optimized it gave me a new structure by separating the files by algorithms. This structure ultimately worked better as sorting and max_heap were there own files and ended up getting used in the greedy file. So ultimately it was more efficient as the code was cleaner to read. I also found out that int's can cause buffer overflow especially when we compute higher numbers so we use the variable long long to work with larger data. Also having the knapsack type as a struct was really easy to use in all the other files that it was needed in. For the graphs we had claude generate them as it was more efficient since none of us are familiar with however we did have to manually add the bit hash to the csv.  

## Outcome of Signature Project
While working on the signature part of the project I feel as we got a better sense of how our algorithms work in real applications and functionality. I think that initially while doing the regular graphing I thought that greedy 2b would always be better then the traditional approach however that wasn't alway right. For example in our grocery optimizer we found that the greedy algorithm left a lot of the budget and didn't optimize correctly since it stops early were as 1b got better results because it checked all possible combinations and used all the budget. In all I feel as if this signature part of the project was a great addition to help internalize what we built and how it could be put to use with real world problems instead of just looking for output. 



