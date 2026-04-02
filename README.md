# PROJECT REQUIREMENTS:

You will be given a series of data. Each line of data is composed of an ID and food level. You
will compute how much food could have been taken from that data point.

At the end of your program you will print a list of all the IDs and the sum of food that could have
been taken for each one.

Each line of input will contain placement data described using three tokens:
- A string, N, representing the name of the location 19 characters (none of which will be
whitespace)
- An integer, D (-1,000,000,000 ≤ D ≤ 1,000,000,000), representing an Identifier for the
bait placement within the location.
- A non-negative integer, F (F ≤ 1,000,000,000), representing the food level at the time of
the reading.

**Output**</br>
For each data point with exception of the “END -1 -1”:
- If the ID within the location is new, print a line with the phrase “New placement.”
- If the ID within the given location has been seen before, output the least amount of food
that could have been taken by a raccoon since the last report from the placement.
- The data points need to be reported in the order passed in.

At the end of the program print out the least amount of food that could have been taken from
each location. The location can be printed in ANY order.
