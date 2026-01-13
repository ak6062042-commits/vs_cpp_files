#include<iostream>
#include<string>
using namespace std;
void result(string subjectnames[6], int obtainedmarks[6],double percent[6], char obtainedgrade[6], double obtainedcgpa[6], int size){
	for(int i=0;i<size;i++){
		cout<<endl<<subjectnames[i]<<":"<<endl<<"                   "<<"25.0"<<"                "<<obtainedmarks[i]<<"              "<<percent[i]<<"%"<<"               "<<obtainedgrade[i]<<"              "<<obtainedcgpa[i]<<endl;
	}
}
void detail(string student, int id){
	cout<<"student name:"<<student<<endl<<endl<<"student id:"<<id<<endl;
}
int main(){
	string name;
	int id;
	string subject[6]={"ict","programming","english","islamic studies","physics","maths"};
	char grade[6];
	int subjectsize=6,marks[6],marksize=0,cgpasize=0,gradesize=0,percentagesize=0;
	double cgpa[6],percentage[6];
	cout<<"enter student name:";
	getline(cin,name);
	cout<<endl<<"enter student id:";
	cin>>id;
	cout<<endl<<"enter subject grades"<<endl;
	for(int i=0;i<subjectsize;i++){
		cout<<subject[i]<<":";
		cin>>marks[marksize];
		
		if(marks[marksize]<0 || marks[marksize]>25){
			i=i-1;
			marksize=marksize-1;
			cout<<endl<<"marks can not be less then 0 or greater then 25"<<endl;
		}
		
		else{
		percentage[percentagesize]=	marks[marksize]/25.0;
		percentage[percentagesize]=percentage[percentagesize]*100.0;
		
			if(percentage[percentagesize]>=88.0 && percentage[percentagesize]<=100.0){
				cgpa[cgpasize]=4.0;
				++cgpasize;
				grade[gradesize]='A';
				++gradesize;
				
				++percentagesize;
			}
			
		else if(percentage[percentagesize]>=75.0 && percentage[percentagesize]<=87.9){
				cgpa[cgpasize]=3;
				++cgpasize;
				grade[gradesize]='C';
				++gradesize;
				
				++percentagesize;
			}
			
		else if(percentage[percentagesize]>=60.0 && percentage[percentagesize]<=74.9){
				cgpa[cgpasize]=2;
				++cgpasize;
				grade[gradesize]='D';
				++gradesize;
				
				++percentagesize;
			}
			
		else if(percentage[percentagesize]<60){
				cgpa[cgpasize]=1.0;
				++cgpasize;
				grade[gradesize]='F';
				++gradesize;
				
				++percentagesize;
			}
		}
		
		++marksize;
		}
	detail(name,id);
	cout<<endl<<"SUBJECT"<<"        "<<"TOTAL MARKS"<<"     "<<"OBTAINED MARKS"<<"     "<<"percentage"<<"           "<<"GRADE"<<"            "<<"GPA"<<endl;
	result(subject,marks,percentage,grade,cgpa,subjectsize);
	return 0;
}