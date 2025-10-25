STDISCM PS1: Threaded Prime Number Search
Student: Lance Wilem Tiu
Section: S18

PS1 contains 4 files, 1 for each variant. Use the following commands to run said files.


------------------------------------------------------------
# Variant 1 (A1B1)

g++ -std=c++17 -pthread Variant1/var1.cpp -o Variant1/var1
./Variant1/var1
------------------------------------------------------------
# Variant 2 (A1B2)

g++ -std=c++17 -pthread Variant2/var2.cpp -o Variant2/var2
./Variant2/var2
------------------------------------------------------------
# Variant 3 (A2B1)

g++ -std=c++17 -pthread Variant3/var3.cpp -o Variant3/var3
./Variant3/var3
------------------------------------------------------------
# Variant 4 (A2B2)

g++ -std=c++17 -pthread Variant4/var4.cpp -o Variant4/var4
./Variant4/var4
------------------------------------------------------------

MODIFY config.txt to change the configurations of the program.
* thread = no. of threads
* max = max range for prime no. searching
