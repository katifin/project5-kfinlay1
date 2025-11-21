# Project 5 Report

Answer the following prompts directly in this file:
* Information about your dataset. You will be assigned a different grader for this project.
  * number represents the Pokemon's Pokedex number
  * name represents the name of the Pokemon
  * type1 represents the Pokemon's primary type
  * type2 represents the Pokemon's secondary type, if it has one
  * total represents the sum of all of the Pokemon's base stats
  * hp, attack, defense, sp_attack, sp_defense, and speed represent the respective base stats of the Pokemon
  * generation represents which set of games/which region the Pokemon first appeared in
  * legendary represents whether or not the Pokemon is a legendary Pokemon
  * Dataset collected by Nilesh Gupta (nileshely) on GitHub
    * https://github.com/nileshely/Pokemon/blob/main/Decoding%20Pokemon%20Analyzing%20the%20Dataset.ipynb
    * There were a couple of errors in the dataset, which I have corrected.
* Which Open Addressing hash tables change size during the program? Why?
  * The only Open Addressing hash tables that change size are the ones less than twice the size of the initial vector. This is because these tables are small enough for the dataset to hit their half-full threshold for a rehash.
* Create graphs for the number of collisions for inserting your dataset into all 20 hash tables.
  * Clearly label the graph titles and axes.
  * Set up the graph in a way that makes the most sense to you. Here are some options I have seen before:
    * Using a line graph to track the *individual* collision counts as each insertion is made. High-valued blips happen in open addressing when rehashes occur.
    * Using a line graph to track the *cumulative* collision count as each insertion is made. Vertical jumps happen in open addressing when rehashes occur.
    * Using a line graph to track the *average* number of collisions per insertion, where each hash table has one value and you can see the trends as the initial table size grows.
![all_graphs.png](graphs/all_graphs.png)
* Using the graphs, analyze why the collision counts are different for the different size hash tables. Use what you know about your keys and the hash tables to justify why the collision counts make sense.
  * The hash values are calculated exponentially based on the number of characters in the key. As such, the minor difference of 1-4 characters added by the Pokemon's number causes a drastic difference in the resulting hash indices, thereby altering the number of collisions considerably.
* Determine which global function works best as the key for your dataset objects based on the collision counts.
  * It is difficult to tell which function works better as the key, as the distribution of the total collision counts based on the initial table size seems approximately the same for both. The Name and Number keys resulted in a marginally more even spread for Separate Chaining, as well as causing a noticeable decrease in the final count for the initial table size of 1928 for Quadratic Probing, so I would conclude that the Name and Numbers key function is slightly better.
* Draw conclusions about which hash collision detection method works best on your dataset (separate chaining or open addressing).
  * It seems that Separate Chaining is the better method for this dataset, as it results in considerably lower collision counts overall than Open Addressing, regardless of the initial table size.

**Note: Any code that was not authored by yourself or the instructor must be cited in your report. This includes the use of concepts not taught in lecture.**