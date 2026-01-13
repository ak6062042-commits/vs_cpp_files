//view inventory
//ADD REMOVE
//borrow return
//name author catagory id  language YEAR
#include<iostream>
#include<string>
#include<iomanip>
using namespace std;
int total_books=30;
string book_catagory[6]={"MEDICEN","ELECTRONICS","ECONOMICS","PHYSCOLOGY","APPLIED PHYSICS","LITERATURE"};

string book_names[6][5]={
{"MEDICEN1","MEDICEN2","MEDICEN3","MEDICEN4","MEDICEN5"},
{"ELECTRONICS1","ELECTRONICS2","ELECTRONICS3","ELECTRONICS4","ELECTRONICS5"},
{"ECONOMICS1","ECONOMICS2","ECONOMICS3","ECONOMICS4","ECONOMICS5"},
{"PHYSCOLOGY1","PHYSCOLOGY2","PHYSCOLOGY3","PHYSCOLOGY4","PHYSCOLOGY5"},
{"APPLIED PHYSICS1","APPLIED PHYSICS2","APPLIED PHYSICS3","APPLIED PHYSICS4","APPLIED PHYSICS5"},
{"LITERATURE1","LITERATURE2","LITERATURE3","LITERATURE4","LITERATURE5"}
};
int book_ids[6][5]={
{111,111,121,131,141},
{102,112,122,132,142},
{203,213,223,233,243},
{304,314,324,334,344},
{405,415,425,435,445},
{506,516,526,536,546}
};
string books_author[6][5]={
{"MED_AUTHOR1","MED_AUTHOR2","MED_AUTHOR3","MED_AUTHOR4","MED_AUTHOR5"},
{"ELECTRON_AUTHOR1","ELECTRON_AUTHOR2","ELECTRON_AUTHOR3","ELECTRON_AUTHOR4","ELECTRON_AUTHOR5"},
{"ECONOM_AUTHOR1","ECONOM_AUTHOR2","ECONOM_AUTHOR3","ECONOM_AUTHOR4","ECONOM_AUTHOR5"},
{"PHCSOLOGY_AUTHOR1","PHCSOLOGY_AUTHOR2","PHCSOLOGY_AUTHOR3","PHCSOLOGY_AUTHOR4","PHCSOLOGY_AUTHOR5"},
{"PHYSICS_AUTHOR1","PHYSICS_AUTHOR2","PHYSICS_AUTHOR3","PHYSICS_AUTHOR4","PHYSICS_AUTHOR5"},
{"LITERATURE_AUTHOR1","LITERATURE_AUTHOR2","LITERATURE_AUTHOR3","LITERATURE_AUTHOR4","LITERATURE_AUTHOR5"}
};
string language[6][5]={
{"ENGLISH","GERMAN","PERSIAN","ENGLISH","ENGLISH"},
{"ENGLISH","GERMAN","PERSIAN","ENGLISH","ENGLISH"},
{"ENGLISH","GERMAN","PERSIAN","ENGLISH","ENGLISH"},
{"ENGLISH","GERMAN","PERSIAN","ENGLISH","ENGLISH"},
{"ENGLISH","GERMAN","PERSIAN","ENGLISH","ENGLISH"},
{"ENGLISH","GERMAN","PERSIAN","ENGLISH","ENGLISH"}
};
int book_year[6][5]={
{2001,2001,2006,2008,2009},
{2001,2002,2003,2004,2005},
{2015,1991,20018,2000,209},
{2009,2010,2012,2013,2015},
{1981,2020,2000,2001,2000},
{1999,2019,2000,2008,2007}
};
string book_status[6][5]={
{"AVAILABLE","AVAILABLE","AVAILABLE","AVAILABLE","AVAILABLE"},
{"AVAILABLE","AVAILABLE","AVAILABLE","AVAILABLE","AVAILABLE"},
{"AVAILABLE","AVAILABLE","AVAILABLE","AVAILABLE","AVAILABLE"},
{"AVAILABLE","AVAILABLE","AVAILABLE","AVAILABLE","AVAILABLE"},
{"AVAILABLE","AVAILABLE","AVAILABLE","AVAILABLE","AVAILABLE"},
{"AVAILABLE","AVAILABLE","AVAILABLE","AVAILABLE","AVAILABLE"}
};
/*string* book_string_inventory[2][2]={
{book_catagory,book_names},
{books_author,book_status}
};
int* book_int_inventory[1][1]={
{book_ids},
{book_years}
};*/
bool found=false;

void remove_book(){
	int id;
	found=false;
	int istore,jstore;
	cout<<endl<<"enter book id:";
	cin>>id;
	for(int i=0;i<6;i++){
		for(int j=0;j<5;j++){
			if(book_ids[i][j]==id){
				found=true;
				istore=i;
				jstore=j;
				break;
			}
		}
		if(found){
			break;
		}
	}
	if(!found){
		cout<<endl<<"no book of same id found"<<endl;
	}
	else{
		book_names[istore][jstore]="NULL";
		book_ids[istore][jstore]=0;
		books_author[istore][jstore]="NULL";
		language[istore][jstore]="NULL";
		book_year[istore][jstore]=0;
		book_status[istore][jstore]="NULL";
		--total_books;
	}
}
void add_book(){
	int istore,jstore;
	int id,year;
	string author,status,languages,name;
	found=false;
	for(int i=0;i<6;i++){
		for(int j=0;j<5;j++){
			if(book_status[i][j]=="NULL"){
				found=true;
				istore=i;
				jstore=j;
				break;
			}
		}
		if(found){
			break;
			}
		}
		if(!found){
			cout<<endl<<"no new books can be added"<<endl;
		}
		else{
			//id
			cout<<endl<<"enter book id:";
			cin>>id;
			book_ids[istore][jstore]=id;
			//year
			cout<<endl<<"ENTER YEAR:";
			cin>>year;
			book_year[istore][jstore]=year;
			cin.ignore();
			//name
			cout<<endl<<"enter book name:";
			getline(cin,name);
			book_names[istore][jstore]=name;
			//author
			cout<<endl<<"enter author name:";
			getline(cin,author);
			books_author[istore][jstore]=author;
			//status
			book_status[istore][jstore]="AVAILABLE";
			//language
			cout<<endl<<"enter book's language:";
			getline(cin,languages);
			language[istore][jstore]=languages;
			cout<<endl<<"book added successfully";
			++total_books;
		}
	}
int	borrower_id[30],borrower_size=0;
string borrower_name[30];
int book_i[30],book_j[30];
void borrow_book(){
	found=false;
	string to_borrow;
	int istore,jstore;
	string status="BORROWED";
	int library_id;
	string name;
	cout<<endl<<"borrower library id:";
	cin>>library_id;
	cin.ignore();
	cout<<endl<<"borrower name:";
	getline(cin,name);
	cout<<endl<<"enter name of the book to be borrowed:";
	getline(cin,to_borrow);
	for(int i=0;i<6;i++){
		for(int j=0;j<5;j++){
			if(book_names[i][j]==to_borrow){
				found=true;
				istore=i;
				jstore=j;
				break;
			}
		}
		if(found){
				break;
			}
	}
	if(!found){
		cout<<endl<<"no such book"<<endl;
	}
	else{
		book_status[istore][jstore]=status;
		borrower_id[borrower_size]=library_id;
		borrower_name[borrower_size]=name;
		book_i[borrower_size]=istore;
		book_j[borrower_size]=jstore;
	++borrower_size;
		--total_books;
	}
}
void return_book(){
	int i_status,j_status;
	found=false;
	int istore;
	int id;
	cout<<endl<<"enter borrower id:";
	cin>>id;
	for(int i=0;i<borrower_size;i++){
		if(borrower_id[i]==id){
			found=true;
			istore=i;
			break;
		}
	}
	if(!found){
		cout<<endl<<"no record"<<endl;
	}
	else{
		for(int i=istore;i<borrower_size-1;i++){
			borrower_id[i]=borrower_id[i+1];
			borrower_name[i]=borrower_name[i+1];
		}
		--borrower_size;
		book_i[istore]=i_status;
		book_j[istore]=j_status;
		book_status[i_status][j_status]="AVAILABLE";
		++total_books;
	}
}
void all_borrowers(){
	if(borrower_size==0){
		cout<<endl<<"no borrower"<<endl;
	}
	else{
	cout<<endl<<"NAMES"<<setw(15)<<"ID"<<setw(15)<<"BORROWED BOOK NAME"<<endl;
	for(int i=0;i<borrower_size;i++){
		int i_name,j_name;
		book_i[i]=i_name;
		book_j[i]=j_name;
		cout<<borrower_name[i]<<setw(15)<<borrower_id[i]<<setw(15)<<book_names[i_name][j_name];
	}
}
}
void view_inventory_details(){
	cout<<endl<<"BOOK ID"<<setw(20)<<"BOOK NAME"<<setw(20)<<"BOOK AUTHOR"<<setw(20)<<"BOOK LANGUAGE"
	<<setw(20)<<"BOOK YEAR"<<setw(20)<<"BOOK STATUS"<<endl;
	for(int i=0;i<6;i++){
		for(int j=0;j<5;j++){
			cout<<book_ids[i][j]<<setw(20)<<book_names[i][j]<<setw(20)<<books_author[i][j]<<setw(20)
			<<language[i][j]<<setw(20)<<book_year[i][j]<<setw(20)<<book_status[i][j]<<endl<<endl;
		}
	}
}
int main(){
	int select;
	cout<<endl<<"LIBRARY MANAGEMENT SYSTEM"<<endl;
	while(true){
	cout<<endl<<"type(1) view inventory"<<endl<<"type(2) add book"<<endl<<"type(3) remove book"<<endl<<"type(4) borrow book"
	<<endl<<"type(5) return book"<<"type(6) view borrower details"<<endl<<"type(0) exit"<<endl;
	cout<<endl<<"select option:";
	cin>>select;
	switch(select){
		case 1:
			view_inventory_details();
			break;
	    case 2:
	    	add_book();
	    	break;
	    case 3:
	    	remove_book();
		    break;
		case 4:
			borrow_book();
			break;
		case 5:
			return_book();
		    break;
		case 6:
			all_borrowers();
			break;
		case 0:
		 cout<<endl<<"exiting"<<endl;
		 return 0;
		 break;
		 default:
		 cout<<endl<<"incorrect selection"<<endl;
		 break;			
	}
}
	return 0;
}