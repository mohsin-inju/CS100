#include<iostream>
#include<string>
#include<vector>
#include<fstream> //file handling
#include<iostream> //file handling
#include<sstream> //spilitng text read from text file based on a delimeter
using namespace std;

//creating struct for task
struct Task
{
    int id;
    string name;
    string description;
    string priority;
    string due_date;
    string category;
    string status;
    bool archived_status = false;
};


//defined login credentials for the user
const string USER_NAME = "admin";
const string USER_PWD = "1234";
int task_counter = 0;


//function to create a new task
bool create_new_task(Task &obj, int id){
    if(id){
        obj.id = id;
    }
    cin.ignore(); //to flush the buffer from \n character
    cout<<"\tenter the name of the task: ";
    getline(cin,obj.name);
    cout<<"\tenter the description of the task: ";
    getline(cin,obj.description);
    cout<<"\tenter the priority of the task (high,medium,low): ";
    getline(cin,obj.priority);
    cout<<"\tenter the due date of the task (follow format => {dd-mm-yy}): ";
    getline(cin,obj.due_date);
    cout<<"\tenter category of task (work,personal,study): ";
    getline(cin,obj.category);
    cout<<"\tenter status of the task (pending or completed): ";
    getline(cin,obj.status);

    return true;

}

void display_a_task(Task &obj){
    cout<<"\tID: "<<obj.id<<" ,Name: "<<obj.name<<" ,Description: "<<obj.description<<" ,Priority: "<<obj.priority<<" ,Due Date: "<<obj.due_date<<" ,Category: "<<obj.category<<" ,Status: "<<obj.status<<endl;
}

//savung created task in an object/struct to the file
void writing_to_file(Task &obj,ios::openmode mode = ios::app){
    //opening file in append mode, if the file does not exists it will be created automatically
    ofstream outFile("tasks.txt",mode);
    if(outFile.is_open()){
        outFile << obj.id<<","<<obj.name<<","<<obj.description<<","<<obj.priority<<","<<obj.due_date<<","<<obj.category<<","<<obj.status<<","<<(obj.archived_status?1:0)<<"\n";
    }
    outFile.close();

    cout<<"\t\ttask successfuly saved"<<endl;
}

//reading number of records from the file and stroing in count
int lines_of_record(string name){
    ifstream inputFile(name);
    if(!inputFile.is_open()){
        cout<<"\tno tasks found. Add a new task to start the process!"<<endl;
        return 0;
    }

    string record;
    int count =0;
    while(getline(inputFile,record)){
        count++;

    }
    inputFile.close();
    return count;
}

//function to edit exisiting task in the file
void editing_existing_task_in_file(vector<Task> &tasks,string filename){
    ofstream outFile(filename,ios::out);
    if(outFile.is_open()){
        for(int i=0;i<tasks.size();i++){
            outFile << tasks[i].id<<","<<tasks[i].name<<","<<tasks[i].description<<","<<tasks[i].priority<<","<<tasks[i].due_date<<","<<tasks[i].category<<","<<tasks[i].status<<","<<(tasks[i].archived_status?1:0)<<"\n";
        }
        cout<<"\t\tall tasks updated in file"<<endl;

    }
    outFile.close();
}


void displaying_exsiting_tasks(vector<Task> &tasks,string filename){
    int i=0;
    ifstream inputFile(filename);
    if(!inputFile.is_open()){
        cout<<"\tno tasks found.Add a new task"<<endl;
        return;
    }
    string record;
    //iterates through each line of the file storing each line in record varaible
    while(getline(inputFile,record)){
        //creating string stream to split record based on comma
        stringstream ss(record);
        string field; // field varaoble to hold each field
        if(getline(ss,field,',')){
            tasks[i].id = stoi(field);
            task_counter = stoi(field);
        }
        if(getline(ss,field,',')){
            tasks[i].name = field;
        }
        if(getline(ss,field,',')){
            tasks[i].description = field;
        }
        if(getline(ss,field,',')){
            tasks[i].priority = field;
        }
        if(getline(ss,field,',')){
            tasks[i].due_date = field;
        }
        if(getline(ss,field,',')){
            tasks[i].category = field;
        }
        if(getline(ss,field,',')){
            tasks[i].status = field;
        }
        if(getline(ss,field,',')){
            tasks[i].archived_status = stoi(field);
        }

        i++;
    }
    inputFile.close();

    for(int i=0;i<tasks.size();i++){
        display_a_task(tasks[i]);
    }
}

//function to select id and return that object 
int select_a_task(vector<Task> &tasks){
    int id_to_edit=0;
    cout<<"\tenter the id of the task you want to edit/delete/archive: ";
    cin>>id_to_edit;
    for(int i=0;i<tasks.size();i++){
        cout<<"\tTask ID: "<<tasks[i].id<<"\tName: "<<tasks[i].name<<endl;
        if(tasks[i].id == id_to_edit){
            return i;
            break;
        }
    }  
    return -1;
}

//function to create an existing task
void edit_existing_taks(Task &task,int option){
    switch(option){
        case 6:{
            cout<<"\tenter the new name of the task: ";
            getline(cin,task.name);
            break;
        }
        case 7:{
            cout<<"\tenter new description of the task: ";
            getline(cin,task.description);
            break;
        }
        case 8:{
            cout<<"\tenter new prioirty of the task: ";
            getline(cin,task.priority);
            break;
        }
        case 9:{
            cout<<"\tenter new due date of the task (dd-mm-yy format): ";
            getline(cin,task.due_date);
            break;
        }
        case 10:{
            cout<<"\tenter the new category of the task: ";
            getline(cin,task.category);
            break;
        }
        case 11:{
            cout<<"\tenter the new status of the task: ";
            getline(cin,task.status);
            break;
        }
        default:{
            cout<<"\terrro in editing the task"<<endl;
            break;
        }
    }
}

//function to delete a record in the file
void del_task(vector<Task> &tasks,int index,string filename){
    ofstream outFile(filename,ios::out);
    if(outFile.is_open()){
        for(int i=0;i<tasks.size();i++){
            if(i == index){
                continue;
            }
            outFile << tasks[i].id<<","<<tasks[i].name<<","<<tasks[i].description<<","<<tasks[i].priority<<","<<tasks[i].due_date<<","<<tasks[i].category<<","<<tasks[i].status<<","<<(tasks[i].archived_status?1:0)<<"\n";
        }
    }
    cout<<"\trecord deleted successfully"<<endl;
}

void archive_task(vector<Task>&tasks ,int index, string filename){
    ofstream outFile(filename,ios::out);
    if(outFile.is_open()){
        for(int i=0;i<tasks.size();i++){
            if(i==index){
                ofstream out("archivedTasks.txt",ios::app);
                if(out.is_open()){
                    out << tasks[i].id<<","<<tasks[i].name<<","<<tasks[i].description<<","<<tasks[i].priority<<","<<tasks[i].due_date<<","<<tasks[i].category<<","<<tasks[i].status<<","<<1<<"\n";
                }
            }else{
                outFile << tasks[i].id<<","<<tasks[i].name<<","<<tasks[i].description<<","<<tasks[i].priority<<","<<tasks[i].due_date<<","<<tasks[i].category<<","<<tasks[i].status<<","<<(tasks[i].archived_status?1:0)<<"\n";
            }
        }
        cout<<"\trecord archived successfully"<<endl;
    }
}

//function to display menue to user
void display_menu(){
    cout<<"\tchoose what you want to do"<<endl;
    cout<<"\tchoose 1 for creating a new task"<<endl;
    cout<<"\tchoose 2 for editing an existing task"<<endl;
    cout<<"\tchoose 3 for archiving an existing task"<<endl;
    cout<<"\tchoose 4 for deleting an existing task"<<endl;
    cout<<"\tchoose 5 for exiting the program"<<endl;
    cout<<"\tenter now: ";
}

void display_edit_task_menu(){
    cout<<"\tchoose 6 for editing name of the task"<<endl;
    cout<<"\tchoose 7 for editing description of the  task"<<endl;
    cout<<"\tchoose 8 for editing prioirty of an existing task"<<endl;
    cout<<"\tchoose 9 for editing due date of an existing task"<<endl;
    cout<<"\tchoose 10 for editing category of an existing task"<<endl;
    cout<<"\tchoose 11 for editing status of an existing task"<<endl;
    cout<<"\tchoose 12 for exiting the editing menu"<<endl;
    cout<<"\tenter now: ";
}

//function to authenticate user
bool auhtenticate(){
    string user_name;
    string user_pwd;
    cout<<"--------ENTER YOUR CREDENTIALS TO LOGIN TO YOUR APPLICATION--------"<<endl;
    cout<<"\tenter your user name: ";
    getline(cin,user_name);
    cout<<"\tenter your password: ";
    getline(cin,user_pwd);

    if(USER_NAME == user_name && USER_PWD == user_pwd)
        return true;
    else
        return false;

}

int main(){
    vector<int> task_ids = {0};
    int option = -1;
    int num_of_saved_record_in_file = 0;
    if(auhtenticate()){
        cout<<endl;
        cout<<"---------- WELCOME TO THE TO DO LIST APPLICATION----------"<<endl;
        while(option != 5){
            num_of_saved_record_in_file = lines_of_record("tasks.txt");
            vector<Task> tasks(num_of_saved_record_in_file); 
            cout<<"--------EXISTING TASKS--------"<<endl;
            displaying_exsiting_tasks(tasks,"tasks.txt");
            cout<<"-------------------------------"<<endl;
            display_menu();
            cin>>option;
            switch(option){
                case 1:{
                    task_counter++;
                    Task t1;
                    if(create_new_task(t1,task_counter)){
                        writing_to_file(t1);
                    }else{
                        cout<<"error creating and saving task to file"<<endl;
                        break;
                    }
                    break;
                }
                case 2:{
                    if(tasks.size() != 0 ){
                        int task_index = select_a_task(tasks);
                        //cout<<"the task index"<<task_index<<endl;
                        if(task_index == -1){
                            cout<<"\ttask id not found to edit"<<endl;
                            break;
                        }
                        int opt_2_menu=0;
                        while(opt_2_menu != 12){
                            display_edit_task_menu();
                            cin>>opt_2_menu;
                            if(opt_2_menu != 12){
                                
                                cin.ignore();// clear buffer before another inpput
                                edit_existing_taks(tasks[task_index],opt_2_menu);
                                editing_existing_task_in_file(tasks,"tasks.txt");
                            }
                            
                        }
                    }else{
                        cout<<"\tadd a new task to start editing"<<endl;
                    }
                    break;
                }
                case 3:{
                    if(tasks.size()!=0){
                        int task_index_to_archive = select_a_task(tasks);
                        archive_task(tasks,task_index_to_archive,"tasks.txt");
                    }
                    else{
                        cout<<"\tadd a new task to start archiving"<<endl;
                    }
                    break;
                }
                case 4:{
                    if(tasks.size()!=0){
                        int task_index_to_del = select_a_task(tasks);
                        del_task(tasks,task_index_to_del,"tasks.txt");
                    }else{
                        cout<<"\tadd a new task to start deletion"<<endl;
                    }
                    break;
                }
                default:
                    break;
            }
            
        }
    }else{
        cout<<"\tinvalid credentials exiting the application"<<endl;
        return -1;
    }
    
    return 0;
}