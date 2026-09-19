#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <mpfr.h>



#define n 3

//////////////////////////////////////////////////////////////////////////////////Produit scalaire///////////////////////////////////////:
void dotProduct(mpfr_t sum,mpfr_t* a, mpfr_t* b, int size) {//////////////////:il faut changerexp: void
	 mpfr_t c[size];
     mpfr_set_d(sum,0.0,MPFR_RNDN);
     int i;
     for(int i=0;i<size;i++){
        mpfr_init(c[i]);

     }
    // mpfr_t c;
    //  mpfr_set_d(c,0.0,MPFR_RNDN);
	for ( i = 0; i < size; i++) {
        mpfr_mul(c[i],a[i] ,b[i], MPFR_RNDU);
	
        mpfr_add(sum,sum,c[i],MPFR_RNDN);
		
	}

}
/////////////////////////////////////////////////////////////////////////////////////////Fin produit scalaire/////////////////////////////////////:
/******************************************************************************************************************************************************************/
/////////////////////////////////////////////////////////////////////////////////////////Produit scalaire vecteur//////////////////////////////////////////////////////

void scalarVector(mpfr_t* dest, mpfr_t* v, mpfr_t s, int size) {
	// printf("== Begin: scalar vector product ==");
	int i;
	for (i = 0; i < size; i++) {
		
        mpfr_mul(dest[i],s ,v[i], MPFR_RNDU);

	}

}
///////////////////////////////////////////////////////////////////////////////////////////Somme de deux vecter/////////////////////////////////////::

void vectorAdd(mpfr_t* dest, mpfr_t* a, mpfr_t* b, int size) {
	// printf("== Begin: vector adding vector ==");
	int i;
	for (i = 0; i < size; i++) {
		// dest[i] = a[i] + b[i];
        mpfr_add(dest[i],a[i],b[i],MPFR_RNDN);
		// printf("Vector add vector check, round: %d, sum = %lf\n", i, dest[i]);
	}
	//return dest;

}
////////////////////////////////////////////////////////////////////////////://soustraction de deux vecteur;/////////////////////////////////////////////////
  void vectorSubtract(mpfr_t* dest, mpfr_t* a, mpfr_t* b, int size) {   
	// printf("== Begin: vector subtracting vector ==");
	int i;
	for (i = 0; i < size; i++) {

        mpfr_sub (dest[i], a[i],b[i], MPFR_RNDD);
		// printf("Vector subtract vector check, round: %d, sum = %lf\n", i, dest[i]);
	}
	//return dest;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


//////////////////////////////////////////////////////////////////////Multiplication matrice vecteur///////////////////////////////////////////////////////



void matrixVector(mpfr_t* dest, mpfr_t* matrix, mpfr_t* v, int size) {
	/* The Cross Product */
	// printf("== Begin: matrix vector product ==");
	int i, j;
    mpfr_t aux[n];
    for(i=0;i<n;i++){
        mpfr_init(aux[i]);
    }
	for (i = 0; i < size; i++) {
		//dest[i] = 0.0;
        mpfr_set_d(dest[i],0.0,MPFR_RNDN);

		for (j = 0; j < size; j++) {
            mpfr_mul (aux[i],matrix[i*size+j] ,v[j], MPFR_RNDU);
            mpfr_add(dest[i],dest[i],aux[i],MPFR_RNDN);
			//dest[i] =dest[i]+matrix[i*size+j] * v[j];
			// printf("Matrix vector check, round: %d, sum = %lf\n", i, dest[i]);
		}
	}
	//return dest;
}
////////////////////////////////////////////////////////////////////////////////////////////////////Fin Multiplication matrix vecteur///////////////////////////////////////////////////////////



/////////////////////////////////////////////////////////////////////////////////////assignVector///////////////////////////////////////////////////////////////////////////////////////////


void assignVector(mpfr_t* a, mpfr_t* b, int size) {
	/* Essentially does the same job as memcpy. */
	int i;
     mpfr_t c;
     mpfr_init(c);

    

	for (i = 0; i < size; i++) {
		//a[i] = b[i];
          mpfr_set(c,b[i],MPFR_RNDN);
      
    

         mpfr_set(a[i],c,MPFR_RNDN);

	}
}


//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////



///////////////////////////////////////////////////////////////////::::::::main::::::////////////////////////////////////////////////////////////////////////////////////

int main(){
  int  i,k=0,max_iterations=25;
 int suppress_output=0;

mpfr_set_default_prec(53);/*Fixerlaprecisionpardefaut*/ 
mpfr_set_emin(-1073);/*Fixerl’exposantemin(enrealite,emin-precision+2)*/ 
mpfr_set_emax(1024);/*Fixerl’exposantemax(enrealite,emax+1)*/


  mpfr_t start;
  mpfr_t elapsed;
  mpfr_t finish;
  mpfr_t tolerance;
  mpfr_t beta;
  mpfr_t alpha;
  mpfr_t dot;
  mpfr_t dot1;
  mpfr_t dot2;
  mpfr_t d1;
  mpfr_t d2;
  mpfr_t matrix[n*n];

  mpfr_t x[n];  
  mpfr_t rhs[n];
  mpfr_t s[n];
  mpfr_t x_prev[n];
  mpfr_t p[n];
  mpfr_t p_prev[n];
  mpfr_t r[n];
  mpfr_t r_prev[n];
  mpfr_t r_prev_prev[n];
  mpfr_t holderVector[n];

/**********Initialisation des variables par mpfr_init*********/

for(i=0;i<n;i++){
    mpfr_init(x[i]);
    mpfr_init(s[i]);
    mpfr_init(r[i]);
     mpfr_init(rhs[i]);
    mpfr_init(x_prev[i]);
    mpfr_init(p[i]);
    mpfr_init(p_prev[i]);
     mpfr_init(r_prev[i]);
    mpfr_init(r_prev_prev[i]);
    mpfr_init(holderVector[i]);

}
for(i=0;i<n*n;i++){
   
    mpfr_init(matrix[i]);
}


mpfr_init(start);
mpfr_init(finish);
mpfr_init(elapsed);
mpfr_init(tolerance);
mpfr_init(beta);
mpfr_init(alpha);
mpfr_init(dot);
mpfr_init(dot1);
mpfr_init(dot2);
mpfr_init(d1);
mpfr_init(d2);
/**********Initialisation des varible par mpfr_set_d *********/
 mpfr_set_d(rhs[0],1,MPFR_RNDN);
 mpfr_set_d(rhs[1],0,MPFR_RNDN);
 mpfr_set_d(rhs[2],1,MPFR_RNDN);

 for (i = 0; i < n; i++) {
		
         mpfr_set_d(x[i],0.0,MPFR_RNDN);
         // mpfr_set_d(rhs[i],1.0,MPFR_RNDN);
          
          mpfr_set(r[i],rhs[i],MPFR_RNDN);
          mpfr_set( r_prev[i],rhs[i],MPFR_RNDN);
		  mpfr_set( r_prev_prev[i],rhs[i],MPFR_RNDN);
	
	  }



 mpfr_set_d(matrix[0],4,MPFR_RNDN);
mpfr_set_d(matrix[1],1,MPFR_RNDN);
mpfr_set_d(matrix[2],0,MPFR_RNDN);


mpfr_set_d(matrix[1*n],1,MPFR_RNDN);
mpfr_set_d(matrix[1*n+1],4,MPFR_RNDN);
mpfr_set_d(matrix[1*n+2],1,MPFR_RNDN);




mpfr_set_d(matrix[2*n],0,MPFR_RNDN);
mpfr_set_d(matrix[2*n+1],1,MPFR_RNDN);
mpfr_set_d(matrix[2*n+2],4,MPFR_RNDN);

   
mpfr_set_d(dot1,0.0,MPFR_RNDN);
mpfr_set_d(dot2,0.0,MPFR_RNDN);
mpfr_set_d(dot,0.0,MPFR_RNDN);
mpfr_set_d(d1,0.0,MPFR_RNDN);
mpfr_set_d(d2,0.0,MPFR_RNDN);
//mpfr_set_d(matrix[i*n+j],1,MPFR_RNDN);
   
      


mpfr_set_d(tolerance,0.1,MPFR_RNDN);

 

//   mpfr_set_d(rhs[3],1,MPFR_RNDN);
//  mpfr_set_d(rhs[4],1,MPFR_RNDN);
//  mpfr_set_d(rhs[5],1,MPFR_RNDN);
//   mpfr_set_d(rhs[6],1,MPFR_RNDN);
//  mpfr_set_d(rhs[7],1,MPFR_RNDN);
//   mpfr_set_d(rhs[8],0,MPFR_RNDN);
//  mpfr_set_d(rhs[9],1,MPFR_RNDN);

 //&& ( dot > tolerance)








  while ((k<max_iterations)&&(dot>tolerance)) {
         
       
	  	  // memcpy(r_prev_prev, r_prev, (order * sizeof(double)));
	  	  for(i=0;i<n;i++){
		  assignVector(r_prev_prev, r_prev, n);
		  assignVector(r_prev, r, n);
		  assignVector(p_prev, p, n);
	 	  assignVector(x_prev, x, n);
          }
          k=k+1;
         
           if (k == 1) {
			  
			  /* P_1 = R_0 */
			   memcpy(p, r_prev, (n * sizeof(mpfr_t)));
			   memcpy(p_prev, p, (n * sizeof(mpfr_t)));
			//   assignVector(p, r_prev, n);
			//   assignVector(p_prev, p, n);
              
		  } else {
            dotProduct(dot1,r_prev, r_prev, n);
            dotProduct(dot2,r_prev_prev,r_prev_prev, n);
            mpfr_div(beta,dot1,dot2,MPFR_RNDN);
            
            scalarVector(holderVector, p_prev, beta, n); 
            vectorAdd(p, r, holderVector, n);
          }
            matrixVector(s, matrix, p, n);

            dotProduct(d1,r_prev, r_prev, n);
            dotProduct(d2,p, s, n);    // dotProduct(d2,r_prev, r_prev, n);   ------------>le dernier terme

            mpfr_div(alpha,d1,d2,MPFR_RNDN);   //////////////////////:
            scalarVector(holderVector, p, alpha, n);
            vectorAdd(x, x_prev, holderVector, n);
            scalarVector(holderVector, s, alpha, n);
            vectorSubtract(r, r_prev, holderVector, n);
            dotProduct(dot,r, r, n);
            mpfr_set(dot,dot,MPFR_RNDN);
        
            //mpfr_printf("dot============== = %.10Rg\n",r_prev);




  }

  



 if (suppress_output == 0) {
		  printf("Solution to the matrix: \n");

            		  for (i=0;i<n;i++) {
		  	  
                 	
	   mpfr_printf("produit scalaire vecteur  =%.10Rg\n",x[i]);

		  }	
 }
 mpfr_printf("produit scalaire vecteur  = %.10Rg\n",dot);


//mpfr_printf("produit scalaire vecteur  =%RDe\n",x[i]);

 printf("========= Solver Completed ========= \n");
	  //printf("The code to be timed took %lf seconds\n", elapsed);
	  printf("Number of iterations: %d \n", k);


//   if (suppress_output == 0) {
// 		  printf("Solution to the matrix: \n");
	// 	  for (i=0;i<n;i++) {
		  	  
                 	
	//    mpfr_printf("produit scalaire vecteur  = %.10Rg\n",x[i]);

	// 	  }	

// mpfr_printf("produit scalaire vecteur  = %.10Rg\n",rhs[0]);
// mpfr_printf("produit scalaire vecteur  = %.10Rg\n",rhs[1]);
// mpfr_printf("produit scalaire vecteur  = %.10Rg\n",rhs[2]);

//    for(i=0;i<n*n;i++){

//      mpfr_printf("produit scalaire vecteur  = %.10Rg\n",matrix[i]);
//    }
// //}

    return 0;
}
