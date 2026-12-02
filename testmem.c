#include <stdlib.h>
#include <stdio.h>

void main(void)
{
  int i, meg, gig;

  size_t size, tol, lo, hi, mid, max;

  char *ptr;

  meg = 1024*1024;
  gig = 1024*meg;

  size = 256*meg;

  tol = meg;
  max = 0;

  for (i=0; i < 20; i++)
    {
      printf("trying to calloc %ld bytes (%ld Mbytes, %2.1f Gbytes) ...\n",
	     size, size/meg, ((float) size)/((float) gig));

      ptr = calloc(size, sizeof(char));

      if (NULL != ptr)
	{
	  printf("... succeeded!\n");
	  free(ptr);
          max = size;
	}
      else
	{
	  printf("... failed!\n");
	  break;
	}

      size *= 2;
    }

  hi = size;
  lo = size/2;

  for (hi=size, lo=size/2; hi-lo > tol; )
    {
      size = (hi+lo)/2;
      ptr  = calloc(size, sizeof(char));

      if (NULL != ptr)
	{
      	  printf("Successfully calloc'd %ld bytes (%ld Mbytes, %2.1f Gbytes)\n", size, size/meg, ((float) size)/((float) gig));

	  lo = size;
          max = size;
	  free(ptr);
	}
      else
	{
 	  printf("Failed to do a calloc %ld bytes (%ld Mbytes, %2.1f Gbytes)\n", size, size/meg, ((float) size)/((float) gig));
	  hi = size;
	}
    }

  printf("\nMaximum calloc'd memory was %ld bytes (%ld Mbytes, %2.1f Gbytes)\n", max, max/meg, ((float) max)/((float) gig));
}

