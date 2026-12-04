#ifndef GETBTHETA_H
#define GETBTHETA_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "pivot.h"
#include "endpoint.h"
#include "parser.h"
#include "sprsmtrx.h"

typedef struct Run_Data {
  int no_segments;
  int no_splits;
  int no_pivots;
  int h_sum;
} run_data;
  
int_sparse_matrix* initialize_btheta(process_scp* working_scp, partial_alloc* feasible_guide,
					int* favorites, int* allowed_to_eat);

int* initialize_btheta_sums(int_sparse_matrix* btheta, int nst, int nsc);

int i_is_in_J_of_j(int i, int j, partial_alloc* feasible_guide, int_sparse_matrix* btheta,
		       int* favorites, int* allowed_to_eat);

element_list* J_of_j(int j,
		  partial_alloc* feasible_guide,
		  int_sparse_matrix* btheta,
		  int* favorites,
		  int* allowed_to_eat);

element_list* J_of_P(subset* P, partial_alloc* feasible_guide, int_sparse_matrix* btheta,
		  int* favorites, int* allowed_to_eat);

int j_is_in_P_of_i(int i, int j, process_scp* working_scp);

element_list* P_of_i(int i, process_scp* working_scp);

element_list* next_J_increment(subset* J_subset, subset* P_increment,
				   partial_alloc* feasible_guide, int_sparse_matrix* btheta, 
				   int* favorites, int* allowed_to_eat);

int school_could_be_terminal(int* btheta_sums, int* sch_fully_alloc, int j);

int set_of_schools_has_terminal_element(int* btheta_sums, int* sch_fully_alloc,
					element_list* list);

correspondence* set_of_schools_for_each_student(element_list* domain, 
						    process_scp* working_scp);

correspondence* set_of_studants_for_each_school(element_list* domain,
						    partial_alloc* feasible_guide,
						    int_sparse_matrix* btheta,
						    int* favorites,
						    int* allowed_to_eat);

pivot* extract_pivot(correspondence_list* list, int j_h);

int pivot_is_valid(pivot* my_pivot, correspondence_list* list);

int find_a_pivot_or_crit_pair_for_sch(int j,
					     int_sparse_matrix* btheta,  int* btheta_sums,
					     subset* P_subset, subset* J_subset,
					     process_scp* working_scp,
					     partial_alloc* feasible_guide,
					     int* favorites,
					     int* allowed_to_eat,
					     run_data* data);

int find_a_btheta_or_crit_pair(int_sparse_matrix* btheta, int* btheta_sums,
				      subset* P_subset, subset* J_subset,
				      process_scp* working_scp,
				      partial_alloc* feasible_guide,
				      int* favorites,
				      int* allowed_to_eat,
				      int* sch_fully_alloc,
				      run_data* data);

#endif /* GETBTHETA_H */
