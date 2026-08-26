#include <iostream>
#include <string>
#include<unistd.h>
#include <sys/wait.h>
#include<stdlib.h>
#include <sstream>
#include <vector>

void executeCommand(std::vector<std::string>& parts);
std::vector<std::string> parseCommand(const std::string& input);

int main(){

  while (true){

    std::string input;
    std::cout << "> ";

    if (!std::getline(std::cin, input)){
      break;
    }
    std::vector<std::string> parts = parseCommand(input);   
   if (!parts.empty()){
      if (parts[0] == "cd"){
        if (chdir(parts[1].c_str()) == -1){
          perror("chdir");
        }
      }
      else{
        executeCommand(parts);
      }
}  }
  return 0;
}

void executeCommand(std::vector<std::string>& parts){

  pid_t pid = fork();

  if (pid == -1) 
    perror("fork"); 
  else if (pid == 0) {

    std::vector<char*> args;
    for (std::size_t i = 0 ; i<parts.size();i++){
      args.push_back(parts[i].data());
    }
    args.push_back(nullptr);
    
    execvp(args[0],args.data());
    perror("execvp");
    _exit(127);
  }
  else{

    int status{};
    waitpid(pid,&status,0);
    if (WIFEXITED(status)){
      int exit_code = WEXITSTATUS(status);

      if (exit_code != 0){
        std::cerr << "Command exited with status "<< exit_code << '\n';
      }
    }
  }
}

std::vector<std::string> parseCommand(const std::string& input){
    std::vector<std::string> parts;
    std::string word;

    std::stringstream ss(input);

    while(ss >> word){
       parts.push_back(word);
    }
    return parts;

}
