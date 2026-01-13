#include<iostream>
#include<string>
#include<iomanip>
using namespace std;
string cars[5]={"Toyota","Ford","Chevy","Subaru","Cadillac"};
int customer_ids[5],id_name_size=0;
string customer_names[5];
string status[5]={"AVAILABLE","AVAILABLE","AVAILABLE","AVAILABLE","AVAILABLE"};
bool found=false;
int istore;

void avail_able(){
found=false;
for(int i=0; i<5; i++){
cout<<cars[i]<<setw(15)<<status[i]<<endl;
}
}
string rented_reservedcar[6];
void reserve(){
	found=false;
	int id;
	string name;
	cin.ignore();
	cout<<endl<<"type car to reserve:";
	getline(cin,name);
	for(int i=0;i<5;i++){
		if(cars[i]==name){
			istore=i;
			found=true;
			break;
		}
	}
if(status[istore]=="RENTED" || status[istore]=="RESERVED"){
				cout<<endl<<"this car is not available"<<endl;
			}
else{
	if(!found){
		cout<<endl<<"no such car available"<<endl;
	}
	else{
		rented_reservedcar[id_name_size]=cars[istore];
		cout<<endl<<"eneter customer id:";
		cin>>id;
		cin.ignore();
		cout<<endl<<"eneter customer name:";
		getline(cin,name);
		customer_ids[id_name_size]=id;
		customer_names[id_name_size]=name;
		++id_name_size;
		cout<<endl;
		status[istore]="RESERVED";
	}
}
}
void rented(){
	cin.ignore();
	found=false;
	int istore;
	int id;
	string name;
	cout<<endl<<"type car to rent:";
	getline(cin,name);
	for(int i=0;i<5;i++){
		if(cars[i]==name){
			found=true;
			istore=i;
			break;
		}
	}
if(status[istore]=="RENTED" || status[istore]=="RESERVED"){
				cout<<endl<<"this car is not available"<<endl;
			}
else{
	if(!found){
		cout<<endl<<"no such car available"<<endl;
	}
	else{
		rented_reservedcar[id_name_size]=cars[istore];
		cout<<endl<<"eneter customer id:";
		cin>>id;
		cin.ignore();
		cout<<endl<<"eneter customer name:";
		getline(cin,name);
		customer_ids[id_name_size]=id;
		customer_names[id_name_size]=name;
		++id_name_size;
		cout<<endl;
		status[istore]="RENTED";
	}
}
}
void return_car(){
	cin.ignore();
	found=false;
	int id;
	cout<<endl<<"enter customer id:";
	cin>>id;
	for(int i=0;i<id_name_size;i++){
		if(customer_ids[i]==id){
			found=true;
			istore==i;
			break;
		}
	}
	if(!found){
		cout<<endl<<"no customer data"<<endl;
	}
	else{
		cout<<endl<<"customer detail";
		cout<<endl<<endl<<"name"<<setw(15)<<"id"<<setw(15)<<"rented car"<<endl;
			cout<<customer_names[istore]<<setw(15)<<customer_ids[istore]<<setw(15)<<rented_reservedcar[istore];
	}
	for(int i=istore;i<id_name_size-1;i++){
		customer_names[i]=customer_names[i+1];
		customer_ids[i]=customer_ids[i+1];
		rented_reservedcar[i]=rented_reservedcar[i+1];
	}
	status[istore]="AVAILABLE";
	--id_name_size;
}
void customer_detail(){
	for(int i=0;i<id_name_size;i++){
		cout<<endl<<endl<<"name"<<setw(15)<<"id"<<setw(15)<<"rented/reserved car"<<endl;
			cout<<customer_names[i]<<setw(15)<<customer_ids[i]<<setw(15)<<rented_reservedcar[i]<<endl;
	}
}
int main()
{
	    int choice;
    do{
    cout<<"Geico Car Management System"<<endl;
    cout<<"---------------------------"<<endl;
    cout<<"1.Show Available Cars"<<endl;
    cout<<"2.Reserve A Car"<<endl;
    cout<<"3.Rent A Car"<<endl;
    cout<<"4.Return A Car"<<endl;
    cout<<"5.View Customer Details"<<endl;
    cout<<endl<<"0.EXIT";
    cout<<endl<<"Enter Your Choice: ";
    cin>>choice;
switch(choice){
	case 1:
		avail_able();
	break;
	case 2:
		reserve();
	break;
	case 3:
		rented();
	break;
	case 4:
		return_car();
	break;
	case 5:
		customer_detail();
	break;
	case 0:
		cout<<endl<<"EXITING";
	break;
	default:
	cout<<endl<<"invalid selection"<<endl;
	break;	
}
    
    }
    while(choice!=0);
   return 0; 
}