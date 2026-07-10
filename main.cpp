#include <iostream>
#include <vector>
#include <string>
#include <fstream>

void saveTasks(const std::vector<std::string>& tasks);
void removeTask(std::vector<std::string>& tasks);
void addTask(std::vector<std::string>& tasks);
void listTasks(const std::vector<std::string>& tasks);
int showMenu();
void loadTasks(std::vector<std::string>& tasks);


void loadTasks(std::vector<std::string>& tasks){
    tasks.clear();
    std::ifstream file("saveTasks.txt");
    if(file.is_open()){
        std::string line;
        while(getline(file , line)){
            tasks.push_back(line);
        }
        file.close();
    }else {
        return;
    }
}

void saveTasks(const std::vector<std::string>& tasks) {
    std::ofstream file("saveTasks.txt");
    if (file.is_open()) {
        for(const std::string& task :tasks){
            file << task << std::endl;
        }
            file.close();
    }else {
        std::cout<< "Error: Could not open file."<<std::endl;
    }
}

void removeTask(std::vector<std::string>& tasks){
    listTasks(tasks);
    if(!tasks.empty()){
        int index;
        std::cout<<"Enter the index of the task to remove: ";
        std::cin>>index;
        if(index >= 1 && index <= tasks.size()){
            tasks.erase(tasks.begin() + index - 1);
            std::cout<< "Task removed successfully!" << std::endl;
        }else {
            std::cout<< "Invalid index. Please try again." << std::endl;
        }
    }
}

void addTask(std::vector<std::string>& tasks) {
    std::string task;
    std::cout << "Enter the task: ";
    std::cin.ignore(); // Clear the input buffer
    std::getline(std::cin, task);
    tasks.push_back(task);
    std::cout << "Task added successfully!" << std::endl;
}

void listTasks(const std::vector<std::string>& tasks) {
    if (tasks.empty()) {
        std::cout << "The List Of Tasks Is Empty"<< std::endl;
    }else {
        for(size_t index = 0; index < tasks.size();index++){
            std::cout<<index + 1 << ". " << tasks[index] << std::endl;
        }
    }

}
int showMenu(){
    std::cout<<"====================================================="<<std::endl;
    std::cout<<"/           Welcome to the Command-Line To-Do List  /"<<std::endl;
    std::cout<<"====================================================="<<std::endl;
    for(int i=0;i<5;i++) std::cout<<std::endl;
    std::cout<<"          1  -  ADD TASKS                            "<<std::endl;
    std::cout<<"          2  -  REMOVE TASKS                         "<<std::endl;
    std::cout<<"          3  -  LIST TASKS                           "<<std::endl;
    std::cout<<"          4  -  EXIT                                 "<<std::endl;
    for(int i=0;i<3;i++) std::cout<<std::endl;
    std::cout<<"====================================================="<<std::endl;
    std::cout<<"Enter your choice: ";
    int choice;
    std::cin >> choice;


    return choice;
}
int main(){
    int choice;
    std::vector<std::string> tasks;
    loadTasks(tasks);
    do {
        choice = showMenu();
        switch(choice){
            case 1:
                addTask(tasks);
                break;
            case 2:
                removeTask(tasks);
                break;
            case 3:
                listTasks(tasks);
                break;
            case 4:
                saveTasks(tasks);
                std::cout<< "GoodBye!"<< std::endl;
                break;
            default:
                std::cout<<"Invalid choice. Please try again." << std::endl;
        }       

    }while(choice != 4);

    return 0;
}