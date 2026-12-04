#include "endpoint.h"

double time_until_some_requirement_filled(int* allowed_to_eat, process_scp* working_scp) {
  int i, nst, begun;

  if (total_requirement(working_scp) < 0.000001) {
    fprintf(stderr, "time_until_some called on a dead working_scp.\n");
    exit(0);
  }

  double min_time, temp_min;
   
  nst = working_scp->no_students;

  begun = 0;
  
  for (i = 1; i <= nst; i++) {
    if (working_scp->requirements[i-1] > 0.00001 && allowed_to_eat[i-1] > 0) {
      if (!begun) {
	begun = 1;
	min_time = working_scp->requirements[i-1]/allowed_to_eat[i-1];
      }
      else {
	temp_min = working_scp->requirements[i-1]/allowed_to_eat[i-1];
	min_time = min(min_time, temp_min);
      }
    }
  }

  if (!begun) {
    fprintf(stderr, "time_until_some called with no eating required or none allowed.\n");
    exit(0);
  }

  return min_time;
}

double time_until_some_school_exhausted(int* favorites, 
					int* allowed_to_eat,
					process_scp* working_scp) {
  int i, j, begun;

  double minimum;
  
  int nst = working_scp->no_students;
  int nsc = working_scp->no_schools;

  double* student_flow = malloc(nsc * sizeof(double));
  for (j = 1; j <= nsc; j++) {
    student_flow[j-1] = 0.0;
  }

  for (i = 1; i <= nst; i++) {
    student_flow[favorites[i-1]-1] += (double)allowed_to_eat[i-1];
  }
  
  begun = 0;
  for (j = 1; j <= nsc; j++) {
    if (working_scp->quotas[j-1] > 0.00001 && student_flow[j-1] > 0.00001) {
      if (!begun) {
	begun = 1;
	minimum = working_scp->quotas[j-1]/student_flow[j-1];
      }
      else {
	minimum = min(minimum, working_scp->quotas[j-1]/student_flow[j-1]);
      }
    }
  }

  if (!begun) {
    fprintf(stderr, "time_until_some_school called with no school progressing.\n");
    exit(0);
  }

  free(student_flow);
  
  return minimum;
}

double time_until_feasible_guide_not_above_alloc(int_sparse_matrix* theta,
						 int* favorites, 
						 int* allowed_to_eat,
						 process_scp* working_scp,
						 partial_alloc* feasible_guide) {
  int i, j, k, nst, begun;

  double min_time, favorites_slope, theta_slope, slope;

  nst = working_scp->no_students;

  begun = 0;  
  for (i = 1; i <= nst; i++) {
    for (k = 1; k <= working_scp->no_eligible_schools[i-1]; k++) {
      j = working_scp->preferences[i-1][k-1];
      
      if (favorites[i-1] == j && allowed_to_eat[i-1] > 0) {
	favorites_slope = (double)allowed_to_eat[i-1];
      }
      else {
	favorites_slope = 0.0;
      }
      theta_slope = (double)int_entry(theta, i, j);
      slope = favorites_slope - theta_slope;
      
      if (slope > 0.00001) {
	if (!begun) {
	  begun = 1;
	  min_time = get_entry(feasible_guide, i, j)/slope;
	}
	else {
	  min_time = min(min_time,get_entry(feasible_guide, i, j)/slope);
	}
      }
    }
  }

  if (!begun) {
    fprintf(stderr, "tfginaa called when undefined.\n");
    exit(0);
  }

  return min_time;
}

double time_until_feasible_guide_not_feasible(int_sparse_matrix* theta,
					      process_scp* working_scp,
					      partial_alloc* feasible_guide) {
  int i, j, k, slope;
  
  int nst = working_scp->no_students;
  int nsc = working_scp->no_schools;

  double individual_min, school_quota_min, temp_min, final_min;

  individual_min = total_requirement(working_scp);

  for (i = 1; i <= nst; i++) {
    for (k = 1; k <= working_scp->no_eligible_schools[i-1]; k++) {
      j = working_scp->preferences[i-1][k-1];
      slope = int_entry(theta, i, j);
      if (slope != 0) {
	if (slope < 0) {	
	  temp_min = - get_entry(feasible_guide, i, j)/slope;
	}
	if (slope > 0) {
	  temp_min = (working_scp->requirements[i-1] - get_entry(feasible_guide, i, j))/slope;
	}
	individual_min = min(individual_min, temp_min);	
      }
    }
  }

  double* unalloc_quota = malloc(nsc * sizeof(double));
  int* slopes = malloc(nsc * sizeof(int));
  for (j = 1; j <= nsc; j++) {
    unalloc_quota[j-1] = working_scp->quotas[j-1];
    slopes[j-1] = 0;
  }

  for (i = 1; i <= nst; i++) {
    for (k = 1; k <= working_scp->no_eligible_schools[i-1]; k++) {
      j = working_scp->preferences[i-1][k-1];
      unalloc_quota[j-1] -= get_entry(feasible_guide, i, j);
      slopes[j-1] += int_entry(theta, i, j);
    }
  }
  
  school_quota_min = total_requirement(working_scp);
  for (j = 1; j <= nsc; j++) {
    if (slopes[j-1] > 0) {
      school_quota_min = min(school_quota_min, unalloc_quota[j-1]/slopes[j-1]);
    }
  }

  free(unalloc_quota);
  free(slopes);
  final_min = min(individual_min, school_quota_min);
  
  return final_min;
}

double time_until_trajectory_change(int_sparse_matrix* theta,
				    int* favorites, 
				    int* allowed_to_eat,
				    process_scp* working_scp,
				    partial_alloc* feasible_guide) {
  double tusrf, tusse, tufgnaa, tufgnf;

  if (total_requirement(working_scp) < 0.000001) {
    fprintf(stderr, "time_until_traj called on a dead working_scp.\n");
    exit(0);
  }

  tusrf = time_until_some_requirement_filled(allowed_to_eat, working_scp);

  tusse = time_until_some_school_exhausted(favorites, allowed_to_eat, working_scp);

  tufgnaa = time_until_feasible_guide_not_above_alloc(theta, favorites,
						      allowed_to_eat,
							  working_scp, feasible_guide);

  tufgnf = time_until_feasible_guide_not_feasible(theta, working_scp, feasible_guide);
  
  return min(min(min(tusrf, tusse), tufgnaa), tufgnf);
}

void augment_partial_alloc(partial_alloc* my_alloc, int* favorites,
			   int* allowed_to_eat,
			       double delta) {
  int i;

  int nst = my_alloc->no_students;

  for (i = 1; i <= nst; i++) {
    increment_entry(my_alloc, i, favorites[i-1], (double)allowed_to_eat[i-1] * delta);
  }
}

void adjust_feasible_guide(partial_alloc* feasible_guide, process_scp* myscp,
			   int_sparse_matrix* theta,
			   int* favorites, 
			   int* allowed_to_eat,
			   double delta) {
  int i, j, nst, nsc;

  nst = feasible_guide->no_students;
  nsc = feasible_guide->no_schools;

  for (i = 1; i <= nst; i++) {
    for (j = 1; j <= nsc; j++) {
      if (is_eligible(myscp, i, j)) {
	increment_entry(feasible_guide, i, j, int_entry(theta, i, j) *
			(double)allowed_to_eat[i-1] * delta);
      }
    }
  }
  
  for (i = 1; i <= nst; i++) { 
    increment_entry(feasible_guide, i, favorites[i-1],
		    -delta * (double)allowed_to_eat[i-1]);
  }
}

void decrement_working_scp(process_scp* working_scp, int* favorites,
			   int* allowed_to_eat,
			   double delta) {
  int i, j, k, nst, nsc, no_elig, cursor;

  nst = working_scp->no_students;
  nsc = working_scp->no_schools;

  for (i = 1; i <= nst; i++ ) {
    if (working_scp->requirements[i-1] > 0.000001) {
      working_scp->requirements[i-1] -= delta * (double)allowed_to_eat[i-1];
      working_scp->quotas[favorites[i-1]-1] -= delta * (double)allowed_to_eat[i-1];
    }
  }

  int* full_schools = malloc(nsc * sizeof(int));
  for (j = 1; j <= nsc; j++) {
    if (working_scp->quotas[j-1] < 0.000001) {
      full_schools[j-1] = 1;
    }
    else {
      full_schools[j-1] = 0;
    }
  }

  for (i = 1; i <= nst; i++) {
    if (working_scp->requirements[i-1] > 0.000001) {
      no_elig = working_scp->no_eligible_schools[i-1];
      for (k = 1; k <= no_elig; k++) {
	if (full_schools[working_scp->preferences[i-1][k-1]-1] == 1) {
	  working_scp->no_eligible_schools[i-1]--;	
	  working_scp->preferences[i-1][k-1] = 0;
	}
      }
      if (working_scp->no_eligible_schools[i-1] < no_elig) {
	int* temp = malloc(no_elig * sizeof(int));
	for (k = 1; k <= no_elig; k++) {
	  temp[k-1] = working_scp->preferences[i-1][k-1];
	}
	free(working_scp->preferences[i-1]);
	working_scp->preferences[i-1] = malloc(working_scp->no_eligible_schools[i-1] *
					       sizeof(int));
	cursor = 0;
	for (k = 1; k <= no_elig; k++) {
	  if (temp[k-1] != 0) {
	    cursor++;
	    working_scp->preferences[i-1][cursor-1] = temp[k-1];
	  }
	}
	free(temp);
      }
    }
  }

  free(full_schools);
}

void move_to_endpoint_of_segment(int_sparse_matrix* theta, 
				 int* favorites, 
				 int* allowed_to_eat,
				 process_scp* working_scp,
				 partial_alloc* feasible_guide,
				 partial_alloc* final_alloc) {
  double delta;

  if (total_requirement(working_scp) < 0.000001) {
    fprintf(stderr, "move_to_endpoint called on a dead working_scp.\n");
    exit(0);
  }
  
  delta = time_until_trajectory_change(theta,
				       favorites, 
				       allowed_to_eat,
				       working_scp,
				       feasible_guide);
  
  augment_partial_alloc(final_alloc, favorites, allowed_to_eat, delta);
    
  adjust_feasible_guide(feasible_guide, working_scp, theta, favorites,
			allowed_to_eat, delta);

  decrement_working_scp(working_scp, favorites, allowed_to_eat, delta);
}

