#include <iostream>
#include <random>
#include <vector>
#include <string>
#include <string.h>

using namespace std;

int pwdSize;

vector<vector<char>> selectedOptions;

vector<char> char_pool;

vector<char> alphabetLOWER {
    'a', 'b', 'c', 'd', 'e', 'f', 'g',
    'h', 'i', 'j', 'k', 'l', 'm', 'n',
    'o', 'p', 'q', 'r', 's', 't', 'u',
    'v', 'w', 'x', 'y', 'z'
};

vector<char> alphabetUPPER {
    'A', 'B', 'C', 'D', 'E', 'F', 'G',
    'H', 'I', 'J', 'K', 'L', 'M', 'N',
    'O', 'P', 'Q', 'R', 'S', 'T', 'U',
    'V', 'W', 'X', 'Y', 'Z'
};

vector<char> numbers {
    '0', '1', '2', '3', '4', '5', '6', '7', '8', '9'
};

vector<char> special {
    '!', '@', '#', '$', '%', '^', '&', '*',
    '-', '_', '=', '+', '?'
};

void clearScr(){
    cout << "\033[2J\033[1;1H";
}

int randINT(int start, int end){
    static mt19937 gen(random_device{}());

    uniform_int_distribution<int> dist(start, end);

    return dist(gen);
}

void generateCharPool(vector<vector<char>>& vecs){
    for(vector<char>& v : vecs){
        for(char& c : v){
            char_pool.push_back(c);
        }
    }
}

string generatePWD(int pwd_size){
    short int maxIndex = char_pool.size() - 1;
    string result;
    for(int i=0; i<pwd_size; ++i){
        result.push_back(char_pool[randINT(0, maxIndex)]);
    }
    return result;
}

void getGeneratePwdOptions(){
    clearScr();
    char inp;

    cout << "How long should the password be?: ";
    cin >> pwdSize;

    //LOWER AND UPPER LETTERS
    while(true){
        clearScr();
        cout << "Use lowercase and uppercase letters? y/n: ";
        cin >> inp;
        if(inp == 'y'){
            selectedOptions.push_back(alphabetLOWER);
            selectedOptions.push_back(alphabetUPPER);
            break;
        } else if(inp == 'n'){
            
            while(true){
                clearScr();
                cout << "Use only lowercase letters? y/n: ";
                cin >> inp;
                if(inp == 'y'){
                    selectedOptions.push_back(alphabetLOWER);
                    break;
                }else if(inp == 'n'){

                    while(true){
                        clearScr();
                        cout << "Use only uppercase letters? y/n: ";
                        cin >> inp;
                        if(inp == 'y'){
                            selectedOptions.push_back(alphabetUPPER);
                            break;
                        }else if(inp == 'n'){
                            break;
                        }else{
                            cout << "Invalid input, try again.";
                        }
                    }

                    break;

                }else{
                    cout << "Invalid input, try again." << endl;
                }
            }

            break;
        }else{
            cout << "Invalid input, try again." << endl;
        }
    }

    //NUMS
    while(true){
        clearScr();
        cout << "Use integer numbers (0-9)? y/n: ";
        cin >> inp;
        if(inp =='y'){
            selectedOptions.push_back(numbers);
            break;
        }else if(inp == 'n'){
            break;
        }else{
            cout << "Invalid input, try again." << endl;;
        }
    }

    //SPECIAL CHARS
    while(true){
        clearScr();
        cout << "Use special chars (ex.: $, @, =)? y/n: ";
        cin >> inp;
        if(inp =='y'){
            selectedOptions.push_back(special);
            break;
        }else if(inp == 'n'){
            break;
        }else{
            cout << "Invalid input, try again." << endl;;
        }
    }

    generateCharPool(selectedOptions);
}

int menu(){
    clearScr();
    cout << "PwdGenerator\n" << endl;
    cout << "[1]-Create a password" << endl;
    cout << "[0]-Exit" << '\n' << endl;
    cout << "Insert an option: ";
    short int inp;
    cin >> inp;
    switch (inp) {
        case 0:
            return 0;
            break;

        case 1:
            getGeneratePwdOptions();
            return 1;
            break;
        
        default:
            menu();
            break;
    }
    return 1;
}

void helpMenu(){
    clearScr();
    cout << "How to use:" << endl;
    cout << "> ./pwdgenerator | for interface mode" << endl;
    cout << "> ./pwdgenerator SIZE ARGUMENTS | for direct mode" << endl;
    cout << "Argument list:" << endl;
    cout << "l -> use lowercase letters" << endl;
    cout << "u -> use uppercase letters" << endl;
    cout << "n -> use integers numbers" << endl;
    cout << "s -> use special chars" << endl;
}

int main(int argc, char* argv[]){

    if(argc == 1){

        if(menu()){
            clearScr();
            cout<< "There is your password! :" << endl;
            cout << generatePWD(pwdSize) << endl;

        }
    }else{
        
        if(strcmp(argv[1], "-help") == 0){
            clearScr();
            helpMenu();
            return 0;
        }

        pwdSize = stoi(argv[1]);

        for(int i=2; i<argc; ++i){
            for(char c : string(argv[i])){
                if(c == 'l' || c == 'L'){ selectedOptions.push_back(alphabetLOWER); }
                if(c == 'u' || c == 'U'){ selectedOptions.push_back(alphabetUPPER); }
                if(c == 'n' || c == 'N'){ selectedOptions.push_back(numbers); }
                if(c == 's' || c == 'S'){ selectedOptions.push_back(special); }
            }
        }

        generateCharPool(selectedOptions);

        clearScr();
        cout<< "There is your password! :" << endl;
        cout << generatePWD(pwdSize) << endl;
    }

    return 0;
}
