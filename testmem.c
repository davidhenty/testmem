#include <stdlib.h>
#include <stdio.h>
#include <mpi.h>

int main(void)
{
  int rank, size;

  int i, meg, gig;
  size_t memsize, tol, lo, hi, mid, max;
  char *ptr;

  MPI_Init(NULL, NULL);

  MPI_Comm_size(MPI_COMM_WORLD, &size);
  MPI_Comm_rank(MPI_COMM_WORLD, &rank);

  if (rank == 0)
    {
      printf("running on %d process(es)\n", size);
      printf("ALL processes doing allocation\n");
    }

  meg = 1024*1024;
  gig = 1024*meg;

  memsize = 256*meg;

  tol = meg;
  max = 0;

  for (i=0; i < 20; i++)
    {
      MPI_Barrier(MPI_COMM_WORLD);
      
      if (rank == 0)
        {
          printf("Trying to calloc %ld bytes (%ld Mbytes, %2.1f Gbytes) ...\n",
             memsize, memsize/meg, ((float) memsize)/((float) gig));
        }

      ptr = calloc(memsize, sizeof(char));

      if (NULL != ptr)
        {
          if (rank == 0) printf("... succeeded!\n");
          free(ptr);
          max = memsize;
        }
      else
        {
          if (rank == 0) printf("... failed!\n");
          break;
        }
        memsize *= 2;
        MPI_Barrier(MPI_COMM_WORLD);
    }

  hi = memsize;
  lo = memsize/2;

  for (hi=memsize, lo=memsize/2; hi-lo > tol; )
    {
      MPI_Barrier(MPI_COMM_WORLD);

      memsize = (hi+lo)/2;
      ptr  = calloc(memsize, sizeof(char));

      if (NULL != ptr)
        {
          if (rank == 0)
            {
              printf("Successfully calloc'd %ld bytes (%ld Mbytes, %2.1f Gbytes)\n", memsize, memsize/meg, ((float) memsize)/((float) gig));
            }

          lo = memsize;
          max = memsize;
          free(ptr);
        }
      else
        {
          if (rank == 0)
            {
              printf("Failed to do a calloc %ld bytes (%ld Mbytes, %2.1f Gbytes)\n", memsize, memsize/meg, ((float) memsize)/((float) gig));
            }
          hi = memsize;
        }
      MPI_Barrier(MPI_COMM_WORLD);
    }

  if (rank == 0)
    {
      printf("\nMaximum calloc'd memory was %ld bytes (%ld Mbytes, %2.1f Gbytes)\n", max, max/meg, ((float) max)/((float) gig));
    }

  MPI_Finalize();
  return 0;
}
  
