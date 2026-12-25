Marin Petru Calin - 311CA
Homework 1 PCLP



The code contains 3 files:
1. battleships.c - contains the main function, the dynamic allocations of the used matrices/vectors/structures, reading the key and commands, and freeing the memory
2. functions.c - the implementation of all the functions used to solve the homework
3. functions.h - contains the definition of the used structures and functions
To avoid using a large number of variables, I opted to group the data into 3 structures:
1. struct ship - contains the information of a ship (origin coordinates, length, orientation, and a variable that stores whether the ship has been destroyed or not)
2. struct players - is an array of structures with 2 elements, one for each player, and contains information such as (the total number of ships, the number of floating ships, the matrix of the respective player, and the array of struct "ships").
3. struct stats - contains the statistics of each match (total hits, successful hits, the number of ships in a match, and the accuracies)



	• 1 - The Battleships Game
In main, the number of matches "J" is read and the character matrix that stores the names of the ships is dynamically allocated. In each match, the number of ships of each player is calculated through the "player_ship_counter" function
and the matrices of each player are dynamically allocated.The "ship_input" function registers the ships of the two players alternately, determines the length using "ship_type", checks the validity of the coordinates through "coords_validity" (determines if the coordinates are inside
the matrix and do not overlap with another existing ship), and "ship_place" marks the cells with the length of the respective ship. The data of each ship is also saved in the array of ship structures.The "attack_sequence" function reads the attack coordinates alternately (after displaying the matrices). Cells marked with "0" represent water, those marked with "-1" represent already attacked cells, and incrementing the cells with the value
"i" into "i+1" allows the "calculate_hit" function to identify the hit ship without needing to iterate with a "for" loop through every ship (something that worked for small tests, but failed for larger matrix dimensions).
"calculate_hit" checks if the ship was already destroyed and considers the shot a miss, or if the entered coordinates represent the origin of a ship, resulting in the destruction of that ship. With each attack, the hit counters
from the "stats" structure are incremented and the hit cell becomes "-1". At the end of each match, the accuracy of the match is calculated through the "find_match_acc" function and the memory allocated to the matrices and arrays of structures
dedicated to the ships is freed.



	• 2 - Statistics
After finishing the matches, the key "key" is read. If it is not "Q", we enter a loop in which a series of commands are read until a "Q" command is entered. In the case where the key is "-", the program knows
the fact that there is no need to decrypt the commands and enters the "statistics" functionThe "find_match_acc" and "find_total_acc" functions calculate the accuracy of a player in a specific match, respectively the total accuracy across all matches depending on the number of ships in each match.The "statistics" function identifies the player, the number of matches ("U" for a single match and finds the index of the match using the "find_round" function, "T" for all matches), the accuracy (with a precision of 2 decimals), and
the type (MIN, MAX), and depending on the identified data, it enters one of 4 functions dedicated to the 4 requirements (stats1,stats2,stats3,stats4). "one_round_stats" is called if the number of matches in the command is 1
(the character "U") and calls "stats2" and "stats4", while the "all_rounds_stats" function calls "stats1" and "stats3".The "all_round_stats" function uses an auxiliary copy of the "stats" array so as not to affect the original data. "stats3" - MAX, sorts the matches in ascending order by contribution and cancels their accuracy as long as the average
remains above the target accuracy. "stats1" - MIN, sorts the matches in descending order by contribution and changes their accuracy to 100% until the average reaches the target accuracy.Upon returning to the initial "statistics" function, the program adds an error margin of 1e-9 (0.000000001) to the final accuracy to prevent precision errors.
	
	
	
	• 3 - Hill Cipher
"hill_cipher" calls the "hill" function if decryption is needed (condition established by the boolean variable condition) and uses the same logic as in the previous chapter (if the match does not exist, it displays the unencrypted error
message and returns), formats the result into the final string "result", encrypts it using "hill" (when the variable condition = false") and displays it.The "hill" function determines the size of the key matrix (splits the message into chunks of length "counter"). If the last chunk of the message has fewer characters than "counter", the "size" variable determines the remaining length and uses only the first size * size characters of the key. For each chunk, the key matrix and the inverse matrix are dynamically allocated, either inversion and multiplication are applied in case of decryption, or only multiplication in case of encryption, and then the allocated memory is freed.The "mod", "coeficient", and "invert_matrix" functions calculate the inverse of the matrix MOD 37 using the formula with the determinant and the adjugate matrix (for matrix dimensions 1, 2, 3). The "mod" function finds the modular inverse of the
determinant MOD 37, and "invert_matrix" determines the transpose of the adjugate multiplied by the inverse of the determinant, placing each value in the interval. The "multiply_matrix" function transforms the chunk of characters into a
vector of numbers, multiplies it with the passed matrix MOD 37, and writes the resulting characters back into the string.At the end of the "main" function, all dynamically allocated matrices/vectors are freed.
