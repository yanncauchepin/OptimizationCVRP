# Capacitated Vehicle Routing Problem (CVRP) 

This code involve the cost problem in carrier deliveries : especially here, we only consider the costs associated with the distance covered.
We assume here that vehicles have identical storage capacity, and that they all start from the same depot to make their deliveries, and then return at this same depot at the end of their rounds.
Similarly, we assume that carriers cannot pass a customer without delivering, and that a customer
cannot be partially delivered by a truck.
Our program should therefore return the minimum cost of a delivery, as well as the order of customers for each delivery round. The resulting solution is not necessarily optimal because the proposed method is based here on heuristic methods.

## Prerequisites

Before running this code, ensure you have the following :

- ***gcc*** compiler installed on your system.

## Input dataset

The input files have specific arguments which can be formatted into simple
***txt*** files, where :
- The first line corresponds to the number of customers to be delivered.
- The second line gives the maximum vehicle capacity as a positive, finite number
such as `10` or `10.5`. Use a decimal point for fractional capacities.
- The third line gives each customer's demand in nonnegative whole units. Each
demand must fit in one vehicle. A load equal to the capacity is allowed.
- The last lines correspond to the symmetrical matrix of the various distances
between the depot and the different customer ; the first index corresponding to
the depot.

## Usage


1. Navigate to the **code** directory containing the source code and the ***Makefile*** file.
```bash
cd code
```
2. Compile the cvrp program by running ***make all***.
```bash
make all
```
3. The compiled program ***cvrp*** is now located in the parent repository.
```bash
cd ..
```
4. Execute the compiled program by running ***./cvrp dataset/example.txt***, where ***dataset/example.txt*** is the path to the ***txt*** file containing the input data.
```bash
./cvrp dataset/example.txt
```
*(Optional)* 5. Clean the repository by running ***make clean*** in the **code** directory.

```bash
cd code
make clean
```

### Example 

```bash
cd code
make all
cd ..
./cvrp dataset/small_example_int.txt
```

Run `make -C code test` from the repository root to check integer and fractional
capacities in a temporary directory. For two customers requesting two units
each, a capacity of `3.5` requires two rounds, while `4` or `4.5` allows one.

## Monitor

When prompted, enter the **first customer** using the customer IDs in the distance matrix, from 1 to the number of customers. Row 0 is the depot. Invalid input defaults to customer 1.

## Results 

The program writes the first customer, total distance and ordered rounds to `output/output.txt`.
