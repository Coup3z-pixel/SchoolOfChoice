#include "gcpscode.h"
#include "purifycode.h"
#include "parser.h"

int main(int argc, char const *argv[])
{  
  input_sch_ch_prob input_scp;
  partial_alloc first_alloc;
  input_sch_ch_prob reduced_input_scp;
  partial_alloc second_alloc;

  if (argc == 1) {
    const char input_file[20] = "schools.scp";
    input_scp = sch_ch_prob_from_file(input_file);
  }
  if (argc == 2) {
    input_scp = sch_ch_prob_from_file(argv[1]);
  }
  if (argc > 2)  {
    fprintf(stderr, "gcps invoked with too many (> 2) command line arguments.\n");
    exit(0);
  }
  compress_priorities(&input_scp);

  first_alloc = simple_GCPS_alloc(&input_scp, 1);

  reduced_input_scp = unconsumed_becomes_impossible_scp(&input_scp, &first_alloc);

  second_alloc = simple_GCPS_alloc(&reduced_input_scp, 1);
  
  print_partial_alloc(&second_alloc); 
  
  destroy_input_sch_ch_prob(input_scp);
  destroy_input_sch_ch_prob(reduced_input_scp); 
  destroy_partial_alloc(first_alloc);
  destroy_partial_alloc(second_alloc);

  return 0;
}
