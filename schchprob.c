#include "schchprob.h"

int get_input_priority(input_sch_ch_prob* myiscp, int i, int j){
      return myiscp->priorities[i-1][j-1];
}

int get_priority(process_scp* myscp, int i, int j) {
  return int_entry(&(myscp->priorities), i, j);
}

void set_input_priority(input_sch_ch_prob* myiscp, int i, int j, int priority) {
  myiscp->priorities[i-1][j-1] = priority;
}

int maximum_priority(process_scp* myscp) {
  int i, j, nst, nsc;

  nst = myscp->no_students;
  nsc = myscp->no_schools;
  
  int answer;

  answer = 0;
  for (i = 1; i <= nst; i++) {
    for (j = 1; j <= nsc; j++) {
      answer = int_max(answer, get_priority(myscp, i, j));
    }
  }

  return answer;
}

int maximum_input_priority(input_sch_ch_prob* myiscp) {
  int i, j, nst, nsc;

  nst = myiscp->no_students;
  nsc = myiscp->no_schools;
  
  int answer;

  answer = 0;
  for (i = 1; i <= nst; i++) {
    for (j = 1; j <= nsc; j++) {
      answer = int_max(answer, get_input_priority(myiscp, i, j));
    }
  }

  return answer;
}

void compress_priorities(input_sch_ch_prob* myiscp) {
  int i, j, k, nst, nsc;

  int* max_priorities;
  int** scorecard;

  nst = myiscp->no_students;
  nsc = myiscp->no_schools;

  max_priorities = malloc(nsc * sizeof(int));
  for (j = 1; j <= nsc; j++) {
    max_priorities[j-1] = 0;
  }

  for (i = 1; i <= nst; i++) {
    for (k = 1; k <= myiscp->no_eligible_schools[i-1]; k++) {
      j = myiscp->preferences[i-1][k-1];
      max_priorities[j-1] = max(max_priorities[j-1], myiscp->priorities[i-1][j-1]);
    }
  }

  scorecard = malloc(nsc * sizeof(int*));
  for (j = 1; j <= nsc; j++) {
    scorecard[j-1] = malloc((max_priorities[j-1] + 1) * sizeof(int));
    for (k = 0; k <= max_priorities[j-1]; k++) {
      scorecard[j-1][k] = 0;
    }
  }

  for (i = 1; i <= nst; i++) {
    for (k = 1; k <= myiscp->no_eligible_schools[i-1]; k++) {
      j = myiscp->preferences[i-1][k-1];
      scorecard[j-1][myiscp->priorities[i-1][j-1]]++;
    }
  }
  
  for (j = 1; j <= nsc; j++) {
    int deficit = 0;
    for (k = 0; k <= max_priorities[j-1]; k++) {
      int temp = k - deficit;
      if (scorecard[j-1][k] == 0) {
	deficit++;
      }
      scorecard[j-1][k] = temp;
    }
  }
  
  for (i = 1; i <= nst; i++) {
    for (j = 1; j <= nsc; j++) {
      myiscp->priorities[i-1][j-1] = scorecard[j-1][myiscp->priorities[i-1][j-1]];
    }
  }

  free(max_priorities);
  for (j = 1; j <= nsc; j++) {
    free(scorecard[j-1]);
  }
  free(scorecard);
}

double maximum_requirement(process_scp* myscp) {
  int i, nst;
  
  double answer;

  nst = myscp->no_students;

  answer = 0.0;
  for (i = 1; i <= nst; i++) {
    answer = max(answer, myscp->requirements[i-1]);
  }

  return answer;
}

double total_requirement(process_scp* myscp) {
  int i, nst;
  
  double answer;

  nst = myscp->no_students;

  answer = 0.0;
  for (i = 1; i <= nst; i++) {
    answer += myscp->requirements[i-1];
  }

  return answer;
}

int* get_favorites(process_scp* working_scp) {
  int i, j, k, done;
  int* favorites;

  favorites = malloc(working_scp->no_students * sizeof(int));

  for (i = 1; i <= working_scp->no_students; i++) {
    done = 0;
    for (k = 1; k <= working_scp->no_eligible_schools[i-1] && !done; k++) {
      j = working_scp->preferences[i-1][k-1];
      if (working_scp->quotas[j-1] > 0.000001) {
	done = 1;
	favorites[i-1] = j;
      }
    }
    if (!done) {
      j = working_scp->preferences[i-1][0];
      favorites[i-1] = j;
    }
  }
  
  return favorites;
}

int* get_favorite_active_schools(process_scp* working_scp, int* active_schools) {
  int i, k, nst;
  int* favorites;

  nst = working_scp->no_students;

  favorites = malloc(working_scp->no_students * sizeof(int));

  for (i = 1; i <= nst; i++) {
    if (working_scp->requirements[i-1] > 0.000001) {
      k = 0;

      /* fprintf(stderr, "No eligible schools = %i.\n", working_scp->no_eligible_schools[i-1]); */
      
      while (active_schools[working_scp->preferences[i-1][k]-1] == 0) {
	  k++;

	  fprintf(stderr, "Now k = %i.\n", k);
	  
	}
      favorites[i-1] = working_scp->preferences[i-1][k];
    }
    else {
      favorites[i-1] = 0;
    }
  }
  
  return favorites;
}

int is_eligible(process_scp* myscp, int i, int j) {
  int k;

  for (k = 1; k <= myscp->no_eligible_schools[i-1]; k++) {
    if (myscp->preferences[i-1][k-1] == j) {
      return 1;
    }
  }

  return 0;
}

int is_eligible_input(input_sch_ch_prob* myiscp, int i, int j) {
  int k;

  for (k = 1; k <= myiscp->no_eligible_schools[i-1]; k++) {
    if (myiscp->preferences[i-1][k-1] == j) {
      return 1;
    }
  }

  return 0;
}

int inp_safe_school(input_sch_ch_prob* myiscp, int i) {
  return myiscp->preferences[i-1][myiscp->no_eligible_schools[i-1]-1];
}

int safe_school(process_scp* myscp, int i) {
  return myscp->preferences[i-1][myscp->no_eligible_schools[i-1]-1];
}

int j_is_only_school_for_i(process_scp* myscp, int i, int j) {
  if (myscp->no_eligible_schools[i-1] == 1 && myscp->preferences[i-1][0] == j) {
    return 1;
  }
  else {
    return 0;
  }
}

int two_iscp_are_same(input_sch_ch_prob* myiscp1, input_sch_ch_prob* myiscp2) {
  int i, j, k, nst, nsc;

  nst = myiscp1->no_students;
  nsc = myiscp1->no_schools;
  if (nst != myiscp2->no_students || nsc != myiscp2->no_schools) {
    return 0;
  }

  for (j = 1; j <= nsc; j++) {
    if (myiscp1->quotas[j-1] != myiscp2->quotas[j-1]) {
      return 0;
    }
  }

  for (i = 1; i <= nst; i++) {
    if (myiscp1->no_eligible_schools[i-1] != myiscp2->no_eligible_schools[i-1]) {
      return 0;
    }

    for (k = 1; k <= myiscp1->no_eligible_schools[i-1]; k++) {
      if (myiscp1->preferences[i-1][k-1] != myiscp2->preferences[i-1][k-1]) {
	return 0;
      }
    }

    for (j = 1; j <= nsc; j++) {
      if (myiscp1->priorities[i-1][j-1] != myiscp2->priorities[i-1][j-1]) {
	return 0;
      }
    }
  }

  return 1;
}

int a_school_has_too_many_only_students(process_scp* myscp) {
  int i, j, nst, nsc, no_only;

  nst = myscp->no_students;
  nsc = myscp->no_schools;

  for (j = 1; j <= nsc; j++) {
    no_only = 0;
    for (i = 1; i <= nst; i++) {
      if (j_is_only_school_for_i(myscp, i, j)) {
	no_only++;
      }
      if ((double)no_only > myscp->quotas[j-1]) {
	return j;
      }
    }
  }

  return 0;
}

int student_ranking_of_school(process_scp* myscp, int i, int j) {
  int k;

  for (k = 1; k <= myscp->no_eligible_schools[i-1]; k++) {
    if (myscp->preferences[i-1][k-1] == j) {
      return k;
    }
  }

  return 0;
}

int safe_schools_are_safe(input_sch_ch_prob* myiscp) {
  int i, k, nst, safe_school, safe_priority, no_at_or_above;

  nst = myiscp->no_students;

  for (i = 1; i <= nst; i++) {
    safe_school = myiscp->preferences[i-1][myiscp->no_eligible_schools[i-1]-1];
    safe_priority = get_input_priority(myiscp, i, safe_school);
    no_at_or_above = 0;
    for (k = 1; k <= nst; k++) {
      if (is_eligible_input(myiscp, k, safe_school)) {
	if (get_input_priority(myiscp, k, safe_school) >= safe_priority) {
	  no_at_or_above++;
	}
      }
    }
    if (no_at_or_above > myiscp->quotas[safe_school-1]) {
      fprintf(stderr, "Student %i is not safe at school %i.\n", i, safe_school);
      return 0;
    }
  }

  return 1;
}

int_sparse_matrix zero_int_sp_mat_for_process(process_scp* myscp) {
  int i, k, nst, nsc;

  nst = myscp->no_students;
  nsc = myscp->no_schools;

  int_sparse_matrix answer;

  answer.no_rows = nst;
  answer.no_cols = nsc;
  
  answer.nos_active_cols = malloc(nst * sizeof(int));
  for (i = 1; i <= nst; i++) {
    answer.nos_active_cols[i-1] = myscp->no_eligible_schools[i-1];
  }
  
  answer.index_of_active_cols = malloc(nst * sizeof(int*));
  for (i = 1; i <= nst; i++) {
    answer.index_of_active_cols[i-1] = malloc(myscp->no_eligible_schools[i-1] * sizeof(int*));
    for (k = 1; k <= myscp->no_eligible_schools[i-1]; k++) {
      answer.index_of_active_cols[i-1][k-1] = myscp->preferences[i-1][k-1];
    }
  }
  
  answer.entries = malloc(nst * sizeof(int*));
  for (i = 1; i <= nst; i++) {
    answer.entries[i-1] = malloc(myscp->no_eligible_schools[i-1] * sizeof(int));
    for (k = 1; k <= myscp->no_eligible_schools[i-1]; k++) {
      answer.entries[i-1][k-1] = 0;
    }
  }

  return answer;
} 

dbl_sparse_matrix zero_dbl_sp_mat_for_process(process_scp* myscp) {
  int i, k, swap, nst, nsc;

  nst = myscp->no_students;
  nsc = myscp->no_schools;

  dbl_sparse_matrix answer;

  answer.no_rows = nst;
  answer.no_cols = nsc;
  
  answer.nos_active_cols = malloc(nst * sizeof(int));
  for (i = 1; i <= nst; i++) {
    answer.nos_active_cols[i-1] = myscp->no_eligible_schools[i-1];
  }
  
  answer.index_of_active_cols = malloc(nst * sizeof(int*));
  for (i = 1; i <= nst; i++) {
    answer.index_of_active_cols[i-1] = malloc(myscp->no_eligible_schools[i-1] * sizeof(int));
    for (k = 1; k <= myscp->no_eligible_schools[i-1]; k++) {
      answer.index_of_active_cols[i-1][k-1] = myscp->preferences[i-1][k-1];
    }
    k = 1;
    while (k < answer.nos_active_cols[i-1]) {
      if (answer.index_of_active_cols[i-1][k-1] > answer.index_of_active_cols[i-1][k]) {
	swap = answer.index_of_active_cols[i-1][k-1];
	answer.index_of_active_cols[i-1][k-1] = answer.index_of_active_cols[i-1][k];
	answer.index_of_active_cols[i-1][k] = swap;
	if (k == 1) {
	  k++;
	}
	else {
	  k--;
	}
      }
      else {
	k++;
      }
    }
  }
  
  answer.entries = malloc(nst * sizeof(double*));
  for (i = 1; i <= nst; i++) {
    answer.entries[i-1] = malloc(myscp->no_eligible_schools[i-1] * sizeof(double));
    for (k = 1; k <= myscp->no_eligible_schools[i-1]; k++) {
      answer.entries[i-1][k-1] = 0.0;
    }
  }

  return answer;
}

dbl_sparse_matrix zero_dbl_sp_mat_for_input(input_sch_ch_prob* myiscp) {
  int i, k, swap, nst, nsc;

  nst = myiscp->no_students;
  nsc = myiscp->no_schools;

  dbl_sparse_matrix answer;

  answer.no_rows = nst;
  answer.no_cols = nsc;
  
  answer.nos_active_cols = malloc(nst * sizeof(int));
  for (i = 1; i <= nst; i++) {
    answer.nos_active_cols[i-1] = myiscp->no_eligible_schools[i-1];
  }
  
  answer.index_of_active_cols = malloc(nst * sizeof(int*));
  for (i = 1; i <= nst; i++) {
    answer.index_of_active_cols[i-1] = malloc(myiscp->no_eligible_schools[i-1] * sizeof(int));
    for (k = 1; k <= myiscp->no_eligible_schools[i-1]; k++) {
      answer.index_of_active_cols[i-1][k-1] = myiscp->preferences[i-1][k-1];
    }
    k = 1;
    while (k < answer.nos_active_cols[i-1]) {
      if (answer.index_of_active_cols[i-1][k-1] > answer.index_of_active_cols[i-1][k]) {
	swap = answer.index_of_active_cols[i-1][k-1];
	answer.index_of_active_cols[i-1][k-1] = answer.index_of_active_cols[i-1][k];
	answer.index_of_active_cols[i-1][k] = swap;
	if (k == 1) {
	  k++;
	}
	else {
	  k--;
	}
      }
      else {
	k++;
      }
    }
  }
  
  answer.entries = malloc(nst * sizeof(double*));
  for (i = 1; i <= nst; i++) {
    answer.entries[i-1] = malloc(myiscp->no_eligible_schools[i-1] * sizeof(double));
    for (k = 1; k <= myiscp->no_eligible_schools[i-1]; k++) {
      answer.entries[i-1][k-1] = 0.0;
    }
  }

  return answer;
}

int_sparse_matrix zero_int_sp_mat_for_input(input_sch_ch_prob* myiscp) {
  int i, k, swap, nst, nsc;

  nst = myiscp->no_students;
  nsc = myiscp->no_schools;

  int_sparse_matrix answer;

  answer.no_rows = nst;
  answer.no_cols = nsc;
  
  answer.nos_active_cols = malloc(nst * sizeof(int));
  for (i = 1; i <= nst; i++) {
    answer.nos_active_cols[i-1] = myiscp->no_eligible_schools[i-1];
  }
  
  answer.index_of_active_cols = malloc(nst * sizeof(int*));
  for (i = 1; i <= nst; i++) {
    answer.index_of_active_cols[i-1] = malloc(myiscp->no_eligible_schools[i-1] * sizeof(int));
    for (k = 1; k <= myiscp->no_eligible_schools[i-1]; k++) {
      answer.index_of_active_cols[i-1][k-1] = myiscp->preferences[i-1][k-1];
    }
    k = 1;
    while (k < answer.nos_active_cols[i-1]) {
      if (answer.index_of_active_cols[i-1][k-1] > answer.index_of_active_cols[i-1][k]) {
	swap = answer.index_of_active_cols[i-1][k-1];
	answer.index_of_active_cols[i-1][k-1] = answer.index_of_active_cols[i-1][k];
	answer.index_of_active_cols[i-1][k] = swap;
	if (k == 1) {
	  k++;
	}
	else {
	  k--;
	}
      }
      else {
	k++;
      }
    }
  }
  
  answer.entries = malloc(nst * sizeof(int*));
  for (i = 1; i <= nst; i++) {
    answer.entries[i-1] = malloc(myiscp->no_eligible_schools[i-1] * sizeof(int));
    for (k = 1; k <= myiscp->no_eligible_schools[i-1]; k++) {
      answer.entries[i-1][k-1] = 0;
    }
  }

  return answer;
}

process_scp process_scp_from_input(input_sch_ch_prob* myiscp) {
  
  process_scp new_scp;

  int i, j, k;

  int nst = myiscp->no_students;
  int nsc = myiscp->no_schools;

  new_scp.no_students = nst;
  new_scp.no_schools = nsc;

  new_scp.requirements = malloc(nst * sizeof(double));
  for (i = 1; i <= nst; i++) {
    new_scp.requirements[i-1] = 1.0;
  }

  new_scp.quotas = malloc(nsc * sizeof(double));
  for (j = 1; j <= nsc; j++) {
    new_scp.quotas[j-1] = (double)myiscp->quotas[j-1];
  }

  new_scp.no_eligible_schools = malloc(nst * sizeof(int));
  for (i = 1; i <= nst; i++) {
    new_scp.no_eligible_schools[i-1] = myiscp->no_eligible_schools[i-1];
  }
  
  new_scp.preferences = malloc(nst * sizeof(int*));
  for (i = 1; i <= nst; i++) {
    new_scp.preferences[i-1] = malloc(new_scp.no_eligible_schools[i-1] * sizeof(int));
    for (k = 1; k <= myiscp->no_eligible_schools[i-1]; k++) {
      new_scp.preferences[i-1][k-1] = myiscp->preferences[i-1][k-1];
    }
  }

  new_scp.priorities = sparse_priorities(myiscp);

  return new_scp;
} 


int_sparse_matrix sparse_priorities(input_sch_ch_prob* myscp) {
  int i, k, l, nst, nsc;

  int_sparse_matrix answer;

  nst = myscp->no_students;
  nsc = myscp->no_schools;

  answer.no_rows = nst;
  answer.no_cols = nsc;

  answer.nos_active_cols = malloc(nst * sizeof(int));
  for (i = 1; i <= nst; i++) {
    answer.nos_active_cols[i-1] = myscp->no_eligible_schools[i-1];
  }

  answer.index_of_active_cols = malloc(nst * sizeof(int*));
  answer.entries = malloc(nst * sizeof(int*));
  for (i = 1; i <= nst; i++) {
    answer.index_of_active_cols[i-1] = malloc(answer.nos_active_cols[i-1] * sizeof(int));
    answer.entries[i-1] = malloc(answer.nos_active_cols[i-1] * sizeof(int));
    for (k = 1; k <= answer.nos_active_cols[i-1]; k++) {
      l = myscp->preferences[i-1][k-1];
      answer.index_of_active_cols[i-1][k-1] = l;
      answer.entries[i-1][k-1] = myscp->priorities[i-1][l-1];
    }
  }

  return answer;
}

process_scp left_sub_process_scp(process_scp* myscp, subset* J_subset, subset* P_subset) {
  process_scp new_scp;
  
  int i, j, k, l, p, count;

  element_list J_index, P_index;
	  
  J_index = element_list_of_subset(J_subset);
  P_index = element_list_of_subset(P_subset);

  int* reverse_P_index = malloc(myscp->no_schools * sizeof(int));
  count = 0;

  for (j = 1; j <= myscp->no_schools; j++) {
    if (P_subset->indicator[j-1] == 1) {
      count++;
      reverse_P_index[j-1] = count;
    }
    else {
      reverse_P_index[j-1] = 0;
    }
  }
  
  int nst = J_subset->subset_size;
  int nsc = P_subset->subset_size;

  new_scp.no_students = nst;
  new_scp.no_schools = nsc;

  new_scp.requirements = malloc(nst * sizeof(double));
  for (i = 1; i <= nst; i++) {
    new_scp.requirements[i-1] = myscp->requirements[J_index.indices[i-1]-1];
  }

  new_scp.quotas = malloc(nsc * sizeof(double));
  for (j = 1; j <= nsc; j++) {
    new_scp.quotas[j-1] = myscp->quotas[P_index.indices[j-1]-1];
  }

  new_scp.no_eligible_schools = malloc(nst * sizeof(int));
  new_scp.preferences = malloc(nst * sizeof(int*));
  for (i = 1; i <= nst; i++) {
    new_scp.no_eligible_schools[i-1] = 0;
    for (l = 1; l <= myscp->no_eligible_schools[J_index.indices[i-1]-1]; l++) {
      if (P_subset->indicator[myscp->preferences[J_index.indices[i-1]-1][l-1]-1] == 1) {
	new_scp.no_eligible_schools[i-1]++;
      }
    }
    new_scp.preferences[i-1] = malloc(new_scp.no_eligible_schools[i-1] * sizeof(int));
    count = 0;
    for (l = 1; l <= myscp->no_eligible_schools[J_index.indices[i-1]-1]; l++) {
      if (P_subset->indicator[myscp->preferences[J_index.indices[i-1]-1][l-1]-1] == 1) {
	new_scp.preferences[i-1][count] =
	  reverse_P_index[myscp->preferences[J_index.indices[i-1]-1][l-1]-1];
	count++;
      }
    }
  }

  new_scp.priorities = zero_int_sp_mat_for_process(&new_scp);
  for (i = 1; i <= nst; i++ ) {
    for (k = 1; k <= new_scp.no_eligible_schools[i-1]; k++) {
      l = new_scp.preferences[i-1][k-1];
      p = get_priority(myscp, J_index.indices[i-1], P_index.indices[l-1]);
      new_scp.priorities.entries[i-1][k-1] = p;
    }
  }

  destroy_element_list(J_index);
  destroy_element_list(P_index);
  free(reverse_P_index); 

  return new_scp;    
}

process_scp right_sub_process_scp(process_scp* myscp, subset* J_subset,
					      subset* P_subset) {
  process_scp new_scp;
  
  int i, j, k, l, p, count;

  subset J_compl, P_compl;
  J_compl = complement_of_subset(J_subset);
  P_compl = complement_of_subset(P_subset);
  element_list J_index, P_index;
  J_index = element_list_of_subset(&J_compl);
  P_index = element_list_of_subset(&P_compl);

  int* reverse_P_index = malloc(myscp->no_schools * sizeof(int));
  count = 0;
  for (j = 1; j <= myscp->no_schools; j++) {
    if (P_compl.indicator[j-1] == 1) {
      count++;
      reverse_P_index[j-1] = count;
    }
    else {
      reverse_P_index[j-1] = 0;
    }
  }
  
  int nst = J_compl.subset_size;
  int nsc = P_compl.subset_size;

  new_scp.no_students = nst;
  new_scp.no_schools = nsc;

  new_scp.requirements = malloc(nst * sizeof(double));
  for (i = 1; i <= nst; i++) {
    new_scp.requirements[i-1] = myscp->requirements[J_index.indices[i-1]-1];
  }

  new_scp.quotas = malloc(nsc * sizeof(double));
  for (j = 1; j <= nsc; j++) {
    new_scp.quotas[j-1] = myscp->quotas[P_index.indices[j-1]-1];
  }

  new_scp.no_eligible_schools = malloc(nst * sizeof(int));
  new_scp.preferences = malloc(nst * sizeof(int*));
  for (i = 1; i <= nst; i++) {
    new_scp.no_eligible_schools[i-1] = 0;
    for (l = 1; l <= myscp->no_eligible_schools[J_index.indices[i-1]-1]; l++) {
      if (P_compl.indicator[myscp->preferences[J_index.indices[i-1]-1][l-1]-1] == 1) {
	new_scp.no_eligible_schools[i-1]++;
      }
    }
    
    if (new_scp.no_eligible_schools[i-1] == 0) {
      fprintf(stderr, "We have no schools for %i.\n", i);
      exit(0);
    }
    
    new_scp.preferences[i-1] = malloc(new_scp.no_eligible_schools[i-1] * sizeof(int));
    count = 0;
    for (l = 1; l <= myscp->no_eligible_schools[J_index.indices[i-1]-1]; l++) {
      if (P_compl.indicator[myscp->preferences[J_index.indices[i-1]-1][l-1]-1] == 1) {
	new_scp.preferences[i-1][count] =
	  reverse_P_index[myscp->preferences[J_index.indices[i-1]-1][l-1]-1];
	count++;
      }
    }
  }

  new_scp.priorities = zero_int_sp_mat_for_process(&new_scp);
  for (i = 1; i <= nst; i++ ) {
    for (k = 1; k <= new_scp.no_eligible_schools[i-1]; k++) {
      l = new_scp.preferences[i-1][k-1];
      p = get_priority(myscp, J_index.indices[i-1], P_index.indices[l-1]);
      new_scp.priorities.entries[i-1][k-1] = p;
    }
  }

  destroy_subset(J_compl);
  destroy_subset(P_compl);
  destroy_element_list(J_index);
  destroy_element_list(P_index);
  free(reverse_P_index); 

  return new_scp;    
}

process_scp reduced_scp(process_scp* myscp, int* coarse_cutoffs) {
  int i, j, k, l, p, safe_school_index, hit, cursor, nst, nsc;
  process_scp answer;

  nst = myscp->no_students;
  nsc = myscp->no_schools;

  answer.no_students = nst;
  answer.no_schools = nsc;

  for (i = 1; i <= nst; i++) {
    answer.requirements[i-1] = myscp->requirements[i-1];
  }

  answer.quotas = malloc(nsc * sizeof(double));
  for (j = 1; j <= nsc; j++) {
    answer.quotas[j-1] = myscp->quotas[j-1];
  }

  answer.no_eligible_schools = malloc(nst * sizeof(int));
  answer.preferences = malloc(nst * sizeof(int*));
  
  for (i = 1; i <= nst; i++) {
    safe_school_index = myscp->no_eligible_schools[i-1];
    hit = 0;
    for (k = 1; k < myscp->no_eligible_schools[i-1] && !hit; k++) {
      l = myscp->preferences[i-1][k-1];
      if (get_priority(myscp, i, l) > coarse_cutoffs[l-1]) {
	safe_school_index = k;
	hit = 1;
      }
    }
    
    answer.no_eligible_schools[i-1] = 0;
    for (k = 1; k <= safe_school_index; k++) {
      l = myscp->preferences[i-1][k-1];
      if (get_priority(myscp, i, l) >= coarse_cutoffs[l-1]) {
	answer.no_eligible_schools[i-1]++;
      }
    }
    answer.preferences[i-1] = malloc(answer.no_eligible_schools[i-1] * sizeof(int));
    cursor = 0;
    for (k = 1; k <= safe_school_index; k++) {
      l = myscp->preferences[i-1][k-1];
      if (get_priority(myscp, i, l) >= coarse_cutoffs[l-1]) {
	cursor++;
	answer.preferences[i-1][cursor-1] = l;
      }
    }
  }

  answer.priorities = zero_int_sp_mat_for_process(&answer);
  for (i = 1; i <= nst; i++ ) {
    for (k = 1; k <= answer.no_eligible_schools[i-1]; k++) {
      l = answer.preferences[i-1][k-1];
      p = get_priority(myscp, i, l);
      answer.priorities.entries[i-1][k-1] = p;
    }
  }

  return answer;
}

input_sch_ch_prob reduced_input_scp(input_sch_ch_prob* myiscp, int* coarse_cutoffs) {
  int i, j, k, l, p, safe_school_index, hit, cursor, nst, nsc;
  input_sch_ch_prob answer;

  nst = myiscp->no_students;
  nsc = myiscp->no_schools;

  answer.no_students = nst;
  answer.no_schools = nsc;

  answer.quotas = malloc(nsc * sizeof(double));
  for (j = 1; j <= nsc; j++) {
    answer.quotas[j-1] = myiscp->quotas[j-1];
  }

  answer.no_eligible_schools = malloc(nst * sizeof(int));
  answer.preferences = malloc(nst * sizeof(int*));
  for (i = 1; i <= nst; i++) {
    safe_school_index = myiscp->no_eligible_schools[i-1];
    hit = 0;
    for (k = 1; k < myiscp->no_eligible_schools[i-1] && !hit; k++) {
      l = myiscp->preferences[i-1][k-1];
      if (get_input_priority(myiscp, i, l) > coarse_cutoffs[l-1]) {
	safe_school_index = k;
	hit = 1;
      }
    }
    
    answer.no_eligible_schools[i-1] = 0;
    for (k = 1; k <= safe_school_index; k++) {
      l = myiscp->preferences[i-1][k-1];
      if (get_input_priority(myiscp, i, l) >= coarse_cutoffs[l-1]) {
	answer.no_eligible_schools[i-1]++;
      }
    }
    answer.preferences[i-1] = malloc(answer.no_eligible_schools[i-1] * sizeof(int));
    cursor = 0;
    for (k = 1; k <= safe_school_index; k++) {
      l = myiscp->preferences[i-1][k-1];
      if (get_input_priority(myiscp, i, l) >= coarse_cutoffs[l-1]) {
	cursor++;
	answer.preferences[i-1][cursor-1] = l;
      }
    }
  }

  answer.priorities = malloc(nst * sizeof(int*));
  for (i = 1; i <= nst; i++ ) {
    answer.priorities[i-1] = malloc(nsc * sizeof(int));
    for (j = 1; j <= nsc; j++) {
      answer.priorities[i-1][j-1] = 0;
    }
    for (k = 1; k <= answer.no_eligible_schools[i-1]; k++) {
      j = answer.preferences[i-1][k-1];
      p = get_input_priority(myiscp, i, j);
      answer.priorities[i-1][j-1] = p;
    }
  }

  return answer;
}

input_sch_ch_prob copy_of_input_scp(input_sch_ch_prob* myiscp) {
  int i, j, k, nst, nsc;

  input_sch_ch_prob answer;

  nst = myiscp->no_students;
  nsc = myiscp->no_schools;

  answer.no_students = nst;
  answer.no_schools = nsc;

  answer.quotas = malloc(nsc * sizeof(double));
  for (j = 1; j <= nsc; j++) {
    answer.quotas[j-1] = myiscp->quotas[j-1];
  }
  
  answer.no_eligible_schools = malloc(nst * sizeof(int));
  for (i = 1; i <= nst; i++) {
    (answer.no_eligible_schools)[i-1] = myiscp->no_eligible_schools[i-1];
  }

  answer.preferences = malloc(nst * sizeof(int*));
  for (i = 1; i <= nst; i++) {
    (answer.preferences)[i-1] = malloc((answer.no_eligible_schools)[i-1] * sizeof(int));
    for (k = 1; k <= (myiscp->no_eligible_schools)[i-1]; k++) {
      (answer.preferences)[i-1][k-1] = myiscp->preferences[i-1][k-1];
    }
  }

  answer.priorities = malloc(nst * sizeof(int*));
  for (i = 1; i <= nst; i++ ) {
    answer.priorities[i-1] = malloc(nsc * sizeof(int));
    for (j = 1; j <= nsc; j++) {
      answer.priorities[i-1][j-1] = myiscp->priorities[i-1][j-1];
    }
  }

  return answer;
}

input_sch_ch_prob make_toy_sch_ch_prob() {
  int i,j;
  input_sch_ch_prob myscp;
  
  
  myscp.no_students = 4;
  myscp.no_schools = 3;
  
  myscp.quotas = malloc(3 * sizeof(int));
  myscp.quotas[0] = 1;
  myscp.quotas[1] = 2;
  myscp.quotas[2] = 1;
   
  int nst = myscp.no_students;
  int nsc = myscp.no_schools;

  myscp.no_eligible_schools = malloc(nst * sizeof(int));
  for (i = 1; i <= nst; i++) {
    myscp.no_eligible_schools[i-1] = nsc;
  }

  myscp.preferences = malloc(nst * sizeof(int*));
  for (i = 1; i <= nst; i++) {
    myscp.preferences[i-1] = malloc(nsc * sizeof(int));
    for (j = 1; j <= nsc; j++) {
      myscp.preferences[i-1][j-1] = j;
    }
  }

  myscp.priorities = malloc(nst * sizeof(int*));
  for (i = 1; i <= nst; i++) {
    myscp.priorities[i-1] = malloc(nsc * sizeof(int));
    for (j = 1; j <= nsc; j++) {
      myscp.priorities[i-1][j-1] = 0;
    }
  }

  return myscp;
}

int J_P_split_OK(process_scp* myscp, subset* J_subset, subset* P_subset) {
  int i, k, nst, is_ok, answer;

  nst = myscp->no_students;

  answer = 1;

  for (i = 1; i <= nst; i++) {
    is_ok = 0;
    if (is_element(J_subset, i)) {
      for (k = 1; k <= myscp->no_eligible_schools[i-1]; k++) {
	if (is_element(P_subset, myscp->preferences[i-1][k-1])) {
	  is_ok = 1;
	}
      }
    }
    else {
      for (k = 1; k <= myscp->no_eligible_schools[i-1]; k++) {
	if (!is_element(P_subset, myscp->preferences[i-1][k-1])) {
	  is_ok = 1;
	}
      }
    }
    if (!is_ok) {

      fprintf(stderr, "Student %i doesn't have any schools.\n", i);
      fprintf(stderr, "Student %i's preferences are ", i);
      for (int k = 1; k <= myscp->no_eligible_schools[i-1]; k++) {
	fprintf(stderr, " %i", myscp->preferences[i-1][k-1]);
      }
      fprintf(stderr, ".\n");
      
      
      answer = 0;
    }
  }

  return answer;
}

void print_generic_header() {
  printf("/* This is a sample introductory comment. */\n");
}

void print_input_scp_body(input_sch_ch_prob* myscp) {
  int i, j, nst, nsc;

  nst = myscp->no_students;
  nsc = myscp->no_schools;
  
  printf("There are %d students and %d schools\n", myscp->no_students, myscp->no_schools);
    
  printf("The vector of quotas is (");
  for (i = 1; i < myscp->no_schools; i++) {
    printf("%d,",myscp->quotas[i-1]);
  }
  printf("%d)\n",myscp->quotas[myscp->no_schools-1]);
  
  /*  printf("\n"); */
  
  printf("The priority matrix is\n");
  for (i = 1; i <= nst; i++) {
    printf("    ");
    for (j = 1; j <= nsc; j++) {
      printf("%i    ",  get_input_priority(myscp, i, j));
    }
    printf("\n");
  }

  printf("The students numbers of ranked schools are\n");
  printf("(");
  for (i = 1; i <= nst - 1; i++) {
    printf("%i,", myscp->no_eligible_schools[i-1]);
  }
    printf("%i)\n", myscp->no_eligible_schools[nst-1]);
  
  printf("The preferences of the students are\n");
  for (i = 1; i <= nst; i++) {
    printf("%i:  ", i);
    for (j = 1; j <= myscp->no_eligible_schools[i-1]; j++) {
      printf("%i  ",  myscp->preferences[i-1][j-1]);
    }
    printf("\n");
  }
}

void fprint_input_scp_body(input_sch_ch_prob* myscp) {
  int i, j, nst, nsc;

  nst = myscp->no_students;
  nsc = myscp->no_schools;
  
  fprintf(stderr, "There are %d students and %d schools\n", myscp->no_students, myscp->no_schools);
    
  fprintf(stderr, "The vector of quotas is (");
  for (i = 1; i < myscp->no_schools; i++) {
    fprintf(stderr, "%d,",myscp->quotas[i-1]);
  }
  fprintf(stderr, "%d)\n",myscp->quotas[myscp->no_schools-1]);
  
  /*  fprintf(stderr, "\n"); */
  
  fprintf(stderr, "The priority matrix is\n");
  for (i = 1; i <= nst; i++) {
    fprintf(stderr, "    ");
    for (j = 1; j <= nsc; j++) {
      fprintf(stderr, "%i    ",  get_input_priority(myscp, i, j));
    }
    fprintf(stderr, "\n");
  }

  fprintf(stderr, "The students numbers of ranked schools are\n");
  fprintf(stderr, "(");
  for (i = 1; i <= nst - 1; i++) {
    fprintf(stderr, "%i,", myscp->no_eligible_schools[i-1]);
  }
    fprintf(stderr, "%i)\n", myscp->no_eligible_schools[nst-1]);
  
  fprintf(stderr, "The preferences of the students are\n");
  for (i = 1; i <= nst; i++) {
    fprintf(stderr, "%i:  ", i);
    for (j = 1; j <= myscp->no_eligible_schools[i-1]; j++) {
      fprintf(stderr, "%i  ",  myscp->preferences[i-1][j-1]);
    }
    fprintf(stderr, "\n");
  }
}

void print_input_sch_ch_prob(input_sch_ch_prob* myscp) {
  print_generic_header();
  print_input_scp_body(myscp);
}

void print_process_scp(process_scp* myscp) {
  int i, j, nst, nsc;

  nst = myscp->no_students;
  nsc = myscp->no_schools;

  printf("/* This is a sample introductory comment. */\n");
  
  printf("There are %d students and %d schools\n", nst, nsc);
    
  printf("The vector of quotas is (");
  for (i = 1; i < nsc; i++) {
    printf("%1.3f,",myscp->quotas[i-1]);
  }
  printf("%1.3f)\n",myscp->quotas[nsc-1]);

  printf("The students numbers of ranked schools are ");
  printf("(");
  for (i = 1; i <= nst - 1; i++) {
    printf("%i,", myscp->no_eligible_schools[i-1]);
  }
    printf("%i)\n", myscp->no_eligible_schools[nst-1]);
  
  printf("The preferences of the students are\n");
  for (i = 1; i <= nst; i++) {
    printf("%i:  ", i);
    if (i < 10) {
      printf(" ");
    }
    for (j = 1; j <= myscp->no_eligible_schools[i-1]; j++) {
      printf("%i  ",  myscp->preferences[i-1][j-1]);
    }
    printf("\n");
  }
  
  printf("The priorities of the schools are\n");
  for (i = 1; i <= nst; i++) {
    printf("%i:  ", i);
    if (i < 10) {
      printf(" ");
    }
    for (j = 1; j <= nsc; j++) {
      printf("%i  ",  get_priority(myscp, i, j));
    }
    printf("\n");
  }
}

void fprint_process_scp(process_scp* myscp) {
  int i, j, nst, nsc;

  nst = myscp->no_students;
  nsc = myscp->no_schools;

  fprintf(stderr, "/* This is a sample introductory comment. */\n");
  
  fprintf(stderr, "There are %d students and %d schools\n", nst, nsc);
    
  fprintf(stderr, "The vector of quotas is (");
  for (i = 1; i < nsc; i++) {
    fprintf(stderr, "%1.3f,",myscp->quotas[i-1]);
  }
  fprintf(stderr, "%1.3f)\n",myscp->quotas[nsc-1]);

  fprintf(stderr, "The students numbers of ranked schools are ");
  fprintf(stderr, "(");
  for (i = 1; i <= nst - 1; i++) {
    fprintf(stderr, "%i,", myscp->no_eligible_schools[i-1]);
  }
    fprintf(stderr, "%i)\n", myscp->no_eligible_schools[nst-1]);
  
  fprintf(stderr, "The preferences of the students are\n");
  for (i = 1; i <= nst; i++) {
    fprintf(stderr, "%i:  ", i);
    if (i < 10) {
      fprintf(stderr, " ");
    }
    for (j = 1; j <= myscp->no_eligible_schools[i-1]; j++) {
      fprintf(stderr, "%i  ",  myscp->preferences[i-1][j-1]);
    }
    fprintf(stderr, "\n");
  }
  
  fprintf(stderr, "The priorities of the schools are\n");
  for (i = 1; i <= nst; i++) {
    fprintf(stderr, "%i:  ", i);
    if (i < 10) {
      fprintf(stderr, " ");
    }
    for (j = 1; j <= nsc; j++) {
      fprintf(stderr, "%i  ",  get_priority(myscp, i, j));
    }
    fprintf(stderr, "\n");
  }
}


void destroy_input_sch_ch_prob(input_sch_ch_prob myscp) {
  free(myscp.quotas);
  for (int i = 1; i <= myscp.no_students; i++) {
    free(myscp.priorities[i-1]);
  }
  free(myscp.priorities);
  for (int i = 1; i <= myscp.no_students; i++) {
    free(myscp.preferences[i-1]);
  }
  free(myscp.preferences);
  free(myscp.no_eligible_schools);
}

void destroy_process_scp(process_scp myscp) {
  int i;
  
  int nst = myscp.no_students;

  free(myscp.requirements);

  free(myscp.quotas);
  
  free(myscp.no_eligible_schools);
  
  for (i = 1; i <= nst; i++) {
    free(myscp.preferences[i-1]);
  }
  free(myscp.preferences);

  destroy_int_sp_mat(&myscp.priorities);
}
