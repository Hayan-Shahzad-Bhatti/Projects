#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
using namespace std;

void add_contact(string name[], string contact[], int size){
    string *ptr_name = &name[0];
    string *ptr_contact = &contact[0];
    ofstream file;
    file.open("record.txt",ios::app);
    if(!file){
        cout<<"Something wrong with the file"<<endl;
    }
    for(int i=0;i<size;i++)
    {
        cout<<"Enter "<<i+1<<" Name : ";
        cin.ignore();
        getline(cin,*(ptr_name+i));
        cout<<"Enter Contact-Number: ";
        cin>>*(ptr_contact+i);
        file<<*(ptr_name+i)<<setw(30)<<*(ptr_contact+i)<<endl;
    }
    cout<<"Data Saved Successfully!..."<<endl;
     file.close();
}

void show_all_contact(string name[], string contact[], int size){
    string *ptr_name = &name[0];
    string *ptr_contact = &contact[0];
    ifstream fout;
    fout.open("record.txt");
    string s;
    while(getline(fout,s))
    {
        cout<<s<<endl;
    }
    cout<<"All Data Showed"<<endl;
    fout.close();
}

void search_by_Name(){
    ifstream file;
    file.open("record.txt");
    int choice;
    jump:
    cout<<"Press 1 for Search By Name"<<endl;
    cout<<"Press 2 for Search By Contact"<<endl;
    cout<<"Enter Choice : ";
    cin>>choice;
    if(choice==1){
        int count = 0;
         string name;
         cout<<"Enter Name: ";
         cin.ignore();
         getline(cin,name);
         string s;
         while(getline(file,s))
         {
            string n1,n2,c;
            file>>n1>>n2>>c;
            string n3;
            n3 = n1+" "+n2;
            if(name==n3)
            {
                cout<<"Information: "<<endl;
                cout<<"Contact: "<<c<<endl;
                count++;
                break;
            }
         }
         if(count==0){
            cout<<"Data Not Found!"<<endl;
         }
    }
    else if(choice==2){
        int count = 0;
        string con;
        cout<<"Enter Contact Number: ";
        cin>>con;
        ifstream fout;
        fout.open("record.txt");
        string s;
        while(getline(fout,s)){
            string n1,n2,c;
           fout >> n1 >> n2 >> c;
           if(con==c){
            cout<<"Information: "<<endl;
            cout<<"Name: "<<n1<<" "<<n2<<endl;
            count++;
            break;
           }
        }
        if(count==0){
            cout<<"Data Not Found!"<<endl;
        }
        fout.close();
    }
    else{
        cout<<"Invaild Input!"<<endl;
        goto jump;
    }
    file.close();
}


int main()
{
    int num;
    cout<<"Enter Number of Persons You want to add: ";
    cin>>num;
    string *name = new string[num];
    string *contact = new string[num];
    add_contact(name, contact, num);
    show_all_contact(name, contact, num);
    search_by_Name();
    delete[] name;
    delete[] contact;
    return 0;
}