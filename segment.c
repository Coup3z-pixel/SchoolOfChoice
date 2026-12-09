#include "segment.h"

int* get_active_students(process_scp* working_scp, partial_alloc* final_alloc) {
  int i, nst;
  int* active_students;
  
  nst = working_scp->no_students;
  active_students = malloc(nst * sizeof(int));
  for (i = 1; i <= nst; i++) {
    if (get_total_demand_for_student(working_scp, final_alloc, i) < 0.999999) {
      active_students[i-1] = 1;
    }
    else  {
      active_students[i-1] = 0;
    }
  }

  return active_students;
}

int* schools_are_active(process_scp* working_scp, partial_alloc* final_alloc) {
  int j, nsc;
  int* active_schools;

  nsc = working_scp->no_schools;
  
  active_schools = malloc(nsc * sizeof(int));
  for (j = 1; j <= nsc; j++) {
    if (get_total_demand_for_school(final_alloc, j) < working_scp->quotas[j-1] - 0.000001) {
      active_schools[j-1] = 1;
    }
    else  {
      active_schools[j-1] = 0;
    }
  }

  return active_schools;
}

int* get_top_active_priorities_of_schools(process_scp* working_scp, int* active_students,
				     int* active_schools) {
  int i, j, k, nst, nsc;

  int* top_active_priorities_of_schools;

  nst = working_scp->no_students;
  nsc = working_scp->no_schools;
  
  top_active_priorities_of_schools = malloc(nsc * sizeof(int));
  for (j = 1; j <= nsc; j++) {
    top_active_priorities_of_schools[j-1] = -1;
  }
  for (i = 1; i <= nst; i++) {
    if (active_students[i-1] == 1) {
      for (k = 1; k <= working_scp->no_eligible_schools[i-1]; k++) {
	j = working_scp->preferences[i-1][k-1];
	if (active_schools[j-1] == 1) {
	  top_active_priorities_of_schools[j-1] = max(top_active_priorities_of_schools[j-1],
						      int_entry(&(working_scp->priorities), i, j));
	}
      }
    }
  }

  return top_active_priorities_of_schools;
}

void always_allowed(process_scp* working_scp, int* allowed_to_eat) {
  int i, nst; 

  nst = working_scp->no_students;
  
    for (i = 1; i <= nst; i++) {
      allowed_to_eat[i-1] = 1;
    }
}

void top_priority_applicants(process_scp* working_scp, int* allowed_to_eat)  {
  int i, j, k, nst, nsc, deficit, hit;

  int* favorites;
  int* priority_tops;

  nst = working_scp->no_students;
  nsc = working_scp->no_schools;

  favorites = get_favorites(working_scp);

  priority_tops = malloc(nsc * sizeof(int));
  for (j = 1; j <= nsc; j++) {
    priority_tops[j-1] = 0;
  }
  for (i = 1; i <= nst; i++) {
    for (k = 1; k <= working_scp->no_eligible_schools[i-1]; k++) {
      j = working_scp->preferences[i-1][k-1];
      priority_tops[j-1] = max(priority_tops[j-1], int_entry(&(working_scp->priorities), i, j));
    }
  }

  deficit = 0;
  hit = 0;
  while (!hit) {
    for (i = 1; i <= nst; i++) {
      allowed_to_eat[i-1] = 0;
      j = favorites[i-1];
      if (working_scp->requirements[i-1] > 0.000001 &&
	  int_entry(&(working_scp->priorities), i, j) >= priority_tops[j-1] - deficit) {
	hit = 1;
	allowed_to_eat[i-1] = 1;
      }
    }
    deficit++;
  }

  free(favorites);
  free(priority_tops);
}

int btheta_is_OK(int_sparse_matrix* btheta, int* favorites, int* allowed_to_eat,
		 process_scp* working_scp, partial_alloc* feasible_guide) {
  int i, j, k, nst, eat_slope, feas_slope;

  nst = feasible_guide->no_students;

  for (i = 1; i <= nst; i++) {
    if (working_scp->requirements[i-1] > 0.000001) {
      for (k = 1; k <= working_scp->no_eligible_schools[i-1]; k++) {
	j = working_scp->preferences[i-1][k-1];
	if (dbl_entry(&(feasible_guide->sparse), i, j) < 0.000001) {
	  if (favorites[i-1] == j && allowed_to_eat[i-1] == 1) {
	    eat_slope = 1;
	  }
	  else {
	    eat_slope = 0;
	  }
	  feas_slope = int_entry(btheta, i, j);
	  if (eat_slope > feas_slope) {
	    return 0;
	  }
	}
      }
    }
  }

  return 1;
}

/* The next function begins at a partial allocation and feasible
   guide.  It attempts to compute a btheta, which is a direction for
   moving the feasible guide.  This attempt either succeeds, in which
   case we move everything to the new endpoint for the partial
   allocation and feasible guide, or it finds a critical pair. */


int compute_next_path_segment_or_find_critical_pair(process_scp* working_scp,
						    partial_alloc* feasible_guide,
						    partial_alloc* final_alloc, 
						    subset* P_subset, subset* J_subset,
						    int allow_type,
						    run_data* data) {
  int nst, nsc, critical_pair_found;

  int* sch_fully_alloc;
  int* favorites;
  int* allowed_to_eat;
  int_sparse_matrix* btheta;
  int* btheta_sums;

  nst = working_scp->no_students;
  nsc = working_scp->no_schools;

  if (total_requirement(working_scp) < 0.000001) {
    fprintf(stderr, "compute_next_path called on a dead working_scp.\n");
    exit(0);
  } 

  allowed_to_eat = malloc(nst * sizeof(int));

  if (allow_type == 0) {  
    always_allowed(working_scp, allowed_to_eat);
  }

  if (allow_type == 1) {
    top_priority_applicants(working_scp, allowed_to_eat);
  }
  
  sch_fully_alloc = compute_fully_allocated_schools(working_scp, feasible_guide);
  
  favorites = get_favorites(working_scp);
  
  btheta = initialize_btheta(working_scp, feasible_guide, favorites, allowed_to_eat);
  
  btheta_sums = initialize_btheta_sums(btheta, nst, nsc);

  
  critical_pair_found = find_a_btheta_or_crit_pair(btheta, btheta_sums,
						   P_subset, J_subset,
						   working_scp,
						   feasible_guide, 
						   favorites,
						   allowed_to_eat,
						   sch_fully_alloc,
						   data);
  
  if (!critical_pair_found) {
    
    data->no_segments++;

    move_to_endpoint_of_segment(btheta, favorites, allowed_to_eat,
				    working_scp, feasible_guide, final_alloc);

    if (!is_a_feasible_allocation(feasible_guide, working_scp)) {
      fprintf(stderr, "We wrecked feasiblity.\n");
      exit(0);
    }
  }
  
  free(sch_fully_alloc);
  destroy_int_sp_mat(btheta);
  free(btheta);
  free(btheta_sums);
  free(favorites);
  free(allowed_to_eat);

  return critical_pair_found;
}


double compute_until_next_critical_pair(process_scp* working_scp,
					partial_alloc* feasible_guide,
					partial_alloc* final_alloc, 
					subset* P_subset, subset* J_subset,
					int allow_type,
					run_data* data) {
  
  int critical_pair_found;

  if (total_requirement(working_scp) < 0.000001) {
    fprintf(stderr, "compute_until_next called on a dead working_scp.\n");
    exit(0);
  }

  critical_pair_found = 0;

  while (!critical_pair_found && total_requirement(working_scp) > 0.000001) {

    critical_pair_found = compute_next_path_segment_or_find_critical_pair(working_scp,
									  feasible_guide,
									  final_alloc, 
									  P_subset, J_subset,
									  allow_type,
									  data);
  }
  
  return maximum_requirement(working_scp);
}


void print_btheta(int** btheta, int nst, int nsc) {
  int i, j;

  for (i = 1; i <= nst; i++) {
    for (j = 1; j <= nsc; j++) {
      printf("%i    ", btheta[i-1][j-1]);
    }
    printf("\n");
  }
}

void destroy_btheta(int** btheta, int nst) {
  for (int i = 1; i <= nst; i++) {
    free(btheta[i-1]);
  }
  free(btheta);
}
