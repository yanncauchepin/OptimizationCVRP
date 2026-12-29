#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "bellman.h"
#include "split.h"
#include "giant_tour.h"

int main (int argc, char *argv[]) {

    if (argc != 2) {
       // Not enough arguments provided, display a message and exit
       printf("Usage : %s <input_file>\n", argv[0]);
       return 1;
    }

    FILE *file = fopen(argv[1], "r") ;

    if (file == NULL) {
        printf("Unable to open the file.\n");
        return 1 ;
    }

    // IMPORTING DATA FORM THE SOURCE FILE

    // Get the number of customer to deliver
    int nb_customer;
    if (fscanf(file, "%d", &nb_customer) != 1 || nb_customer < 1) {
        fprintf(stderr, "Expected a positive number of customers.\n");
        fclose(file);
        return 1;
    }

    // Get the maximum vehicle capacity
    double capacity_vehicle;
    char separator;
    if (fscanf(file, "%lf%c", &capacity_vehicle, &separator) != 2 ||
        !isspace((unsigned char)separator) || !isfinite(capacity_vehicle) || capacity_vehicle <= 0) {
        fprintf(stderr, "Expected a positive, finite vehicle capacity.\n");
        fclose(file);
        return 1;
    }

    // Get the delivery demands
    int *delivery_demands;
    delivery_demands = (int *)malloc((nb_customer+1)*sizeof(int));
    for (int i=0 ; i<nb_customer ; i++) {
        // Each customer needs a feasible single-customer route in the split graph.
        if (fscanf(file, "%d%c", &delivery_demands[i], &separator) != 2 ||
            !isspace((unsigned char)separator) || delivery_demands[i] < 0 ||
            delivery_demands[i] > capacity_vehicle) {
            fprintf(stderr, "Invalid or infeasible demand for customer %d.\n", i+1);
            free(delivery_demands);
            fclose(file);
            return 1;
        }
    }

    // Get the distance matrix
    double **distance_matrix;
    distance_matrix = (double**)malloc((nb_customer+1)*sizeof(double*));
    for (int i=0 ; i<(nb_customer+1) ; i++) {
        distance_matrix[i] = (double*)malloc((nb_customer+1)*sizeof(double));
        for (int j=0 ; j<(nb_customer+1) ; j++) {
            fscanf(file, "%lf", &distance_matrix[i][j]);
        }
    }

    // Closing the source file
    fclose(file);

    // ASKING THE FIRST CUSTOMER TO APPLY HEURISTIC

    int first_customer;
    printf("Enter the first customer to deliver (1 to %d) : ", nb_customer);
    if (scanf("%d", &first_customer) != 1 || first_customer < 1 || first_customer > nb_customer) {
        printf("Using the first customer (1).\n");
        first_customer = 1;
    }

    // COMPUTING ALGORITHMS

    // Creating a Giant Tour
    int* T = (int*)malloc(nb_customer*sizeof(int));
    giant_tour(first_customer, nb_customer, distance_matrix, T);

    // Building an auxiliary graph using the Split procedure
    struct graph graph;
    init_graph(&graph, nb_customer+1);

    split_graph(nb_customer+1, T, capacity_vehicle, distance_matrix, delivery_demands, &graph);

    // Application of the Bellman algotihm
    double* potentials = (double*)malloc((nb_customer+1)*sizeof(double));
    int* parents = (int*)malloc((nb_customer+1)*sizeof(int));
    bellman(&graph, potentials, parents);

    // Destruction of the auxiliary graph
    clear_graph(&graph);

    // DISPLAYING THE FINAL RESULT

    int result = 0;
    char output_file_path[] = "output/output.txt";
    FILE* output_file = fopen(output_file_path, "w");
    if (output_file == NULL) {
      fprintf(stderr, "Unable to open the file %s for writing.\n", output_file_path);
      result = 1;
    } else {
      fprintf(output_file, "First customer to deliver : %d.\n", first_customer);
      fprintf(output_file, "Total distance cost : %lf.\n", potentials[nb_customer]);
      int nb_round = 0 ;
      int i = nb_customer ;
      while (i != 0) {
        fprintf(output_file, "Ordered Round %d : ", nb_round);
        for (int j=parents[i] ; j<i ; j++) {
          fprintf(output_file, "%d ", T[j]);
        }
        fprintf(output_file, "\n");
        i = parents[i] ;
        nb_round++ ;
      }
      if (fclose(output_file) != 0) {
        fprintf(stderr, "Unable to write the file %s.\n", output_file_path);
        result = 1;
      } else {
        printf("Ordered rounds successfully written to '%s'.\n", output_file_path);
      }
    }

    // FREE DYNAMICALLY ALLOCATED VARIABLES

    for (int i=0 ; i<(nb_customer+1) ; i++) {
        free(distance_matrix[i]);
    }
    free(delivery_demands);
    free(distance_matrix);
    free(T);
    free(potentials);
    free(parents);

    return result;
}
