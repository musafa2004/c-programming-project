#include <stdio.h>
#include<string.h>
#include <ctype.h>
   
/********** functions declaration*********/
int readFile(char studentId[10]);
int CompareAswer(int stdIndex,char *correctanswers, char answers[60][60]);
void printMissQuestion(int missedCount, int stdIndex, char *correctanswers,char answers[60][60]);
void printReport(int missedCount,char NAME[20][60],char ID[50][60],char answers[60][60],char *correctanswers);
int main()//start main function
{
    char NAME[20][60]; 
    char ID[50][60];
    char answers[60][60];
    char correctanswers[60];
    FILE *sfile;
    FILE *cfile;
    sfile = fopen("StudentsAnswers.dat","r");
    int  line = 0;
    while (!feof(sfile))
    {
        if (fscanf(sfile,"%s%s%s",NAME[line],ID[line], answers[line]));//saving file data into arrays.
        line++;
    }
    cfile = fopen("CorrectAnswers.txt","r");
    fscanf(cfile,"%s",correctanswers);//save correctanswers from the file into an array. 
    /********asking user to enter student Id********/
    char  studentId[15]={"  "};//variable to store entered student Id
    sfile = fopen("StudentsAnswers.dat", "r");//read from the file
    readFile(studentId);//calling the function
    // setting the ID to upper case
    int i = 0;
    char ch;
    while (studentId[i]) {
        ch = studentId[i];
        studentId[i] = toupper(ch);
        i++;
    }
    /******************* statements to save studnet index****************************/
    int stdIndex =-1;
    for(int i=0;i<15;i++)
    {
       if(strcmp(ID[i],studentId) == 0)
        {  
            printf("\nEXAM RESULT");
            printf("\nNAME: %s",NAME[i]);
            printf("\nSTUDENT ID : %s\n",ID[i]);
            stdIndex = i;
        }
    }
    if(stdIndex<0)
    {
        printf("No Student Found.\n");
        return 1;
    }
    /***************end saving Student index*************************/
     int missedCount = CompareAswer(stdIndex,correctanswers,answers);
    printMissQuestion(missedCount,stdIndex,correctanswers,answers);//calling function to print missed Questions by Student
    
    //************purpose of these statements is to calculate the percentage of the holder of enterd ID and showing the percentage and the Grade   
    double percentage = ((20-missedCount)/20.0) * 100;
    char grade;
    if (percentage >= 80 && percentage <= 100)
    {
        grade = 'A';
    }
    else if(percentage >= 70 &&  percentage < 80)
    {
        grade = 'B';
    }
    else if(percentage >= 60 &&  percentage < 70)
    {
        grade = 'C';
    }
    else 
    {
        grade= 'F';
    }
    printf("Percentage: %g%% , Grade : %c", percentage, grade);
/****************************** end of statements ********************/    
    fclose(sfile);//closing the-
    fclose(cfile);//-files
    printReport(missedCount,NAME,ID,answers,correctanswers);//calling the function to execute 
    return 0;//returning 0 to main function indicates that the function implemented successfully 
}
/******************creating a function to get the student Id from the user*******************/
int readFile(char studentId[15]){
   printf("Enter the student ID:");
   scanf("%s",studentId);
   return 0;
}
/************************creating a function to calculate the number of missed Questions****************************************/
int CompareAswer(int stdIndex , char *correctanswers, char answers[60][60]){
     int missedCount = 0; 
        
    for(int j=0;j<20;j++)
    {
        if (answers[stdIndex][j] != correctanswers[j])
        {
            missedCount++; // number of missed Questions
        }
    }
    return missedCount; //returning missedCount value to the function
}
/***************** this is a function to display the missed Questions by Student and the corresponding correct answer ************************************************/
void printMissQuestion(int missedCount, int stdIndex, char *correctanswers,char answers[60][60]){
      if(missedCount > 0)
     {
        printf("Number of Questions missed: %d\n", missedCount);
        printf("List of the questions Missed: \n");
        
        printf("Question     Correct Answer         Student Answer\n");
        
        for(int j=0;j<20;j++)
        {
            if (answers[stdIndex][j] != correctanswers[j])
            {
            printf("%-9d           %c          %12c\n", j+1, correctanswers[j], answers[stdIndex][j]);
            }
        }
    }
    else
    {
        printf("No Question Missed.\n");
    }
    
}
/*******************function to store the exam information into a file*********************************/
void printReport(int missedCount,char NAME[20][60],char ID[50][60],char answers[60][60],char *correctanswers)
{
   FILE*in;
   FILE*output;
   in=fopen("StudentsAnswers.dat","r");
   output=fopen("output.txt","w");
   fprintf(output,"LIST OF STUDENTS AND GRADES\n");
   fprintf(output,"NAME\t        ID\t          PRECENTAGE\t     GRADE");
    
   for(int j=0;j<15;j++)
   {      missedCount=0;
     for(int y=0;y<20;y++)
     {
        if (answers[j][y] != correctanswers[y])
        {
            missedCount++; // number of missed Questions
        }
     }
     double PRE = ((20-missedCount)/20.0) * 100;
     char gred;
      if (PRE >= 80 && PRE <= 100)
      {
        gred = 'A';
      }
      else if(PRE >= 70 &&  PRE < 80)
      {
        gred = 'B';
      }
      else if(PRE >= 60 &&  PRE < 70)
      {
        gred = 'C';
      }
      else 
       {
        gred = 'F';
       }
        fprintf(output,"\n%-10s\t ",NAME[j]);
        fprintf(output,"%s\t ",ID[j]);
        fprintf(output,"      %4.f%%\t ",PRE);  
        fprintf(output,"  %8c\t",gred);
    }
   fclose(in);
   fclose(output);
}