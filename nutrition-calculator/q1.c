/******************************************************************************

Welcome to GDB Online.
GDB online is an online compiler and debugger tool for C, C++, Python, Java, PHP, Ruby, Perl,
C#, OCaml, VB, Swift, Pascal, Fortran, Haskell, Objective-C, Assembly, HTML, CSS, JS, SQLite, Prolog.
Code, Compile, Run and Debug online from anywhere in world.

*******************************************************************************/
#include <stdio.h>
#include <math.h>
#define VAL 10
void convert(int line,double arr[VAL]);
void C_DV(int line,double *x,double *y);
void P_DV(int line,double *x,double *y);
void f_DV(int line,double *x,double *y);
void cat(int line , double *x,char cat[][20]);
double ave_DV(int line, double *x);
void category(int line,double *y,char cereal[10][15]);
int main()
{
    char cereal[10][15];
    double carb[VAL];
    double pro[VAL];
    double fat[VAL];
    double carbDV[VAL];
    double probDV[VAL];
    double fatDV[VAL];
    char cat1[12][20] = {};
    char cat3[12][20] = {};
    char cat2[12][20] = {};
    

    int line = 0;
    FILE *afile;
    FILE *bfile;
    afile = fopen("input.dat","r");
    while (!feof(afile))
    {
        fscanf(afile,"%s%lf%lf%lf",cereal[line],&carb[line],&pro[line],&fat[line]);
        line++;
    }
    convert(line,carb);
    convert(line,pro);
    convert(line,fat);
    char sentinel = 'Y';
    int choice;
    while(sentinel == 'Y')
    {
        C_DV(line,carb,carbDV);
        P_DV(line,pro,probDV);
        f_DV(line,fat,fatDV);
        printf("   1. Carbohydrate\n");
        printf("   2. Protein\n");
        printf("   3. Fat\n\n\n");
        printf("Please enter your choice>> ");
        scanf("%d",&choice);
        switch(choice){
          case 1:category(line,carbDV,cereal);
               break;
          case 2:category(line,probDV,cereal);
              break;
          case 3:category(line,fatDV,cereal);
               break;
           default:printf("Wrong input\n");
               break;
        }
            printf("Choose again? Y/N>> ");
            scanf("%s",&sentinel);

    }
    cat(line,carbDV ,cat1);
    cat(line, probDV,cat2);
    cat(line,fatDV ,cat3);
    bfile = fopen("output.txt","w");//opening a file to store in it.
    fprintf(bfile,"Type\t        Carbohydrates\t          Protein\t     Fat\n");
    fprintf(bfile,"=====\t        =============\t         =========\t    =====\n");\
  for(int i =0;i < line;i++)
  {

     fprintf(bfile,"%s",cereal[i]);
     fprintf(bfile,"\t      %.2lf%%(%-3s)  ",carbDV[i],cat1[i]);
     fprintf(bfile,"\t      %.2lf%%(%-3s)  ",probDV[i],cat2[i]);
     fprintf(bfile,"\t      %.2lf%%(%-3s) \n",fatDV[i],cat3[i]);
  }
  fprintf(bfile,"The four cereal type produce an average %%DV of: \n");
  fprintf(bfile,"carbohydrate :%.2lf%%\nProtein      :%.2lf%%\nFat          :%.2lf%%",ave_DV(line,carbDV),ave_DV(line,probDV),ave_DV(line,fatDV));

    fclose(bfile);
    return 0 ;
}

void category(int line,double *y,char cereal[10][15]){
          int choice=0;
          printf("   1. Low\n");
          printf("   2. Moderate\n");
          printf("   3. High\n\n\n");
          printf("Please enter your choice>> ");
          scanf("%d",&choice);
          
          switch(choice){
            case 1:     {
            for(int i=0; i < line;i++){
              if(y[i] <= 5)
             {
              printf("%s \n", cereal[i]);
             }
            }
              break;
            }
            case 2:
            {
              for(int i=0; i < line;i++ ){
                if(y[i] > 5 && y[i] < 20)
                {
                  printf("%s \n", cereal[i]);
                }
              }
              break;
            }
            case 3:
            {
              for(int i=0; i < line;i++){
                if(y[i] > 20)
                {
                  printf("%s \n", cereal[i]);
                 }
              }
                 break;
            }
            default : printf("Wrong input\n");
        }
}
void convert(int line,double *arr)
{
    for(int i=0;i<line;i++)
    {
     arr[i]*=28.35;
    }
    return ;
}
void C_DV(int line,double *x,double *y)
{
  for(int i =0;i<line;i++)
  {
    y[i] = (x[i]/300)*100;
  }
  return ;
}

void P_DV(int line,double *x,double *y)
{
  for(int i =0;i<line;i++)
  {
    y[i] = (x[i]/50)*100;
  }
  return ;
}
void f_DV(int line,double *x,double *y)
{
  for(int i =0;i<line;i++)
  {
    y[i] = (x[i]/50)*100;
  }
  return ;
}

double ave_DV(int line, double *x)
{
  double y=0;
  for(int i =0;i<line;i++)
{
    y+= x[i];
}
return (y/10);
}

void cat(int line , double *x,char cat[][20])
{

  for(int i=0;i<line;i++){

    if(x[i] < 5)
    {
     cat[i][0]='L';
     cat[i][1]='o';
     cat[i][2]='w';
     
    }
    else if(x[i] > 5 && x[i] < 20)
    {
      cat[i][0]='M';
      cat[i][1]='o';
      cat[i][2]='d';
      cat[i][3]='e';
      cat[i][4]='r';
      cat[i][5]='a';
      cat[i][6]='t';
      cat[i][7]='e';
    }
    else
    {
      cat[i][0]='H';
      cat[i][1]='i';
      cat[i][2]='g';
      cat[i][3]='h';
    }
  }
  return ;
  
}