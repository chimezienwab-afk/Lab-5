#include<stdio.h>
#include<unistd.h>
#include<stdlib.h>
#include<errno.h>

#include "process.h"
#include "util.h"

#define DEBUG 0     //change this to 1 to enable verbose output

/**
 * Signature for an function pointer that can compare
 * You need to cast the input into its actual 
 * type and then compare them according to your
 * custom logic
 */
typedef int (*Comparer) (const void *a, const void *b);

/**
 * compares 2 processes
 * You can assume: 
 * - Process ids will be unique
 * - No 2 processes will have same arrival time
 */
int my_comparer(const void *this, const void *that)
{
    // 1. Cast the generic void pointers to Process pointers
    const Process *p1 = (const Process *)this;
    const Process *p2 = (const Process *)that;

    // 2. 1st Priority: Sort by 'priority' in descending order
    // We return p2->priority - p1->priority so larger priorities bubble to the top
    if (p1->priority != p2->priority) {
        return p2->priority - p1->priority;
    }

    // 3. 2nd Priority: If priorities are tied, sort by 'arrival_time' in ascending order
    // We return p1->arrival_time - p2->arrival_time so smaller times bubble to the top
    return p1->arrival_time - p2->arrival_time;
}

int main(int argc, char *argv[])
{

  if (argc < 2) {
       fprintf(stderr, "Usage: ./func-ptr <input-file-path>\n");
       fflush(stdout);
       return 1;
  }

  /*******************/
  /* Parse the input */
  /*******************/
  FILE *input_file = fopen(argv[1], "r");
  if (!input_file) {
       fprintf(stderr, "Error: Invalid filepath\n");
       fflush(stdout);
       return 1;
  }

  Process *processes = parse_file(input_file);

  /*******************/
  /* sort the input  */
  /*******************/
  Comparer process_comparer = &my_comparer;

#if DEBUG
  for (int i = 0; i < P_SIZE; i++) {
        printf("%d (%d, %d) ",
        processes[i].pid,
        processes[i].priority, processes[i].arrival_time);
  }
  printf("\n");
#endif

  // Execute qsort
  qsort(processes, P_SIZE, sizeof(Process), process_comparer);

  /**************************/
  /* print the sorted data  */
  /**************************/

  for (int i = 0; i < P_SIZE; i++) {
        printf("%d (%d, %d)\n",
        processes[i].pid,
        processes[i].priority, processes[i].arrival_time);
  }
  fflush(stdout);
  fflush(stderr);

  /************/
  /* clean up */
  /************/
  free(processes);
  fclose(input_file);
  return 0;
}