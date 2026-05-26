#include <iostream>
#include <stdio.h>
#include <string.h>
#include <windows.h>
#include <chrono>
using namespace std;
using namespace chrono;

struct player {
    char username[100];
    int winnumber;
    int losnumber;
    int timewin;
}Player[1000];

struct gameground {
    int satr;
    int sotoon;
    int mins;
    int time;
};
void playSoundLoop() {
    const char* filePath = "C:\\programing\\Khanjar Bar Tar Hanjar Remix.mp3";
    string command = "start /min wmplayer \"" + string(filePath) + "\"";
    system(command.c_str());
    Sleep(10000);

}
void playSoundLoop2() {
    const char* filePath = "C:\\programing\\Tabl.mp3";
    string command = "start /min wmplayer \"" + string(filePath) + "\"";
    system(command.c_str());
    Sleep(10000);

}

bool isFirst(gameground g , char arrplace[][30]){
    int k=0;
    for (int i = 0; i < g.sotoon; i++)
        for (int j = 0; j < g.satr; j++)
            if(arrplace[i][j]!= 'M' && arrplace[i][j]!= '*' && arrplace[i][j]!= 'Q' && arrplace[i][j]!= 'O')
                k =1;
    if(k==1)
        return false;
    else
        return true;
}


void game(gameground a, char arrplace[][30]) {
    for (int i = 0; i < a.sotoon; i++)
        for (int j = 0; j < a.satr; j++)
            arrplace[i][j] = '*';
    srand(time(0));
    int i = 0;
    while (i < a.mins) {
        int row = rand() % a.sotoon;
        int col = rand() % a.satr;
        if (arrplace[row][col] != 'M') {
            arrplace[row][col] = 'M';
            i++;
        }
    }
}

void neshan(int a, int b, char arr[][30], gameground g) {
    int count = 0;
    if (a + 1 < g.sotoon && b + 1 < g.satr)
        if (arr[a + 1][b + 1] == 'M')
            count++;
    if (a + 1 < g.sotoon && b - 1 >= 0)
        if (arr[a + 1][b - 1] == 'M')
            count++;
    if (a - 1 >= 0 && b - 1 >= 0)
        if (arr[a - 1][b - 1] == 'M')
            count++;
    if (a - 1 >= 0 && b + 1 < g.satr)
        if (arr[a - 1][b + 1] == 'M')
            count++;
    if (b + 1 < g.satr)
        if (arr[a][b + 1] == 'M')
            count++;
    if (b - 1 >= 0)
        if (arr[a][b - 1] == 'M')
            count++;
    if (a + 1 < g.sotoon)
        if (arr[a + 1][b] == 'M')
            count++;
    if (a - 1 >= 0)
        if (arr[a - 1][b] == 'M')
            count++;
    if (count == 0) {
        arr[a][b] = '0';
        if (a + 1 < g.sotoon && b + 1 < g.satr && arr[a + 1][b + 1] !='0')
            neshan(a + 1, b + 1, arr, g);
        if (a + 1 < g.sotoon && b - 1 >= 0 && arr[a + 1][b - 1] !='0')
            neshan(a + 1, b - 1, arr, g);
        if (a - 1 >= 0 && b - 1 >= 0 && arr[a - 1][b - 1] !='0')
            neshan(a - 1, b - 1, arr, g);
        if (a - 1 >= 0 && b + 1 < g.satr && arr[a - 1][b + 1] !='0')
            neshan(a - 1, b + 1, arr, g);
        if (b + 1 < g.satr && arr[a][b + 1] !='0')
            neshan(a, b + 1, arr, g);
        if (b - 1 >= 0 && arr[a][b - 1] !='0')
            neshan(a, b - 1, arr, g);
        if (a + 1 < g.sotoon && arr[a + 1][b] !='0')
            neshan(a + 1, b, arr, g);
        if (a - 1 >= 0 && arr[a - 1][b] !='0')
            neshan(a - 1, b, arr, g);
    } else {
        arr[a][b] = (char) (count + 48);
    }


}
bool isgamevin(char a[][30] , gameground g) {
    int key = 0;
    for (int i = 0; i < g.sotoon; i++) {
        for (int j = 0; j < g.satr; j++) {
            if (a[i][j] == '*' || a[i][j] == 'Q' )
                key = 1;
        }}
    if (key == 1)
        return false;
    else
        return true;

}
void printplay(char arrayee[][30] , gameground g){
    for (int i = 0; i < g.sotoon; i++) {
        for (int j = 0; j < g.satr; j++) {
            if (arrayee[i][j] == '*' || arrayee[i][j] == 'M')
                cout << '*' << " ";
            else if(arrayee[i][j] == 'Q' || arrayee[i][j] == 'O')
                cout << '^' << " ";
            else
                cout << arrayee[i][j] << " ";
        }
        cout << endl;
    }

}
void readPlayersFromFile( player Players[],int& k) {
    FILE* fptr = fopen("D.txt", "rb");
    if(fptr){
        if (fptr == nullptr) {
            cout << "Error opening file" << endl;
        }
        player p;
        while(fread(&p , sizeof(player) ,1 , fptr)){
            Players[k] = p;
            k++;
        }
        fclose(fptr);
    }
}
void writePlayersToFile( player Players[] ,int t) {
    FILE* fptr = fopen("D.txt", "wb");
    if (fptr == nullptr) {
        cout << "Error opening file" << endl;
        return;
    }

fwrite(Players , sizeof(player) , t , fptr);



fclose(fptr);
}

void setTextColor(int color) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
}

void setBackgroundColor(int color) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(hConsole, &csbi);

    WORD attributes = csbi.wAttributes;
    attributes &= 0xFF0F;
    attributes |= (color << 4);

    SetConsoleTextAttribute(hConsole, attributes);
}
void playBeep(int frequency, int duration) {
    Beep(frequency, duration);
}
void playLoseSound() {
    Beep(400, 500);  // فرکانس پایین و مدت زمان متوسط
    Beep(300, 500);  // فرکانس پایین‌تر و مدت زمان متوسط
    Beep(200, 1000); // فرکانس پایین‌تر و مدت زمان طولانی‌تر
}
#include <windows.h>

void playVictorySound() {
    Beep(784, 300); // G5
    Beep(880, 300); // A5
    Beep(988, 300); // B5
    Beep(1047, 300); // C6
    Beep(1175, 300); // D6
    Beep(1319, 300); // E6
    Beep(1480, 600); // F#6
    Beep(1568, 900); // G6
}
void playErrorSound() {
    Beep(600, 200);
    Beep(400, 200);
    Beep(300, 300);
}

int main() {
    setBackgroundColor(4);
    setTextColor(6);
    int k=0;
    readPlayersFromFile( Player ,k);
    while(true){
        cout << "************_________SHAPOU_GAME________***********" << endl;
        cout << "welcome to the game please choose one of this option:" << endl;
        cout << "___________________________________________________________________" << endl;
        cout << "1.start new game" << endl << "2.show score bord" << endl << "3.exit" << endl;
        int choise;
        int k2=k;
        int move;
        cin >> choise;
        if (choise == 1) {
            cout << "1.Easy" << endl << "2.intermediate" << endl << "3.hard" << endl;
            cout << "select difficulty level :";
            int selection;
            gameground ground;
            char arr[30][30];
            cin >> selection;
            if (selection == 1) {
                ground.satr = 9;
                ground.sotoon = 9;
                ground.mins = 10;
                ground.time = 1000;
            }
            if (selection == 2) {
                ground.satr = 16;
                ground.sotoon = 16;
                ground.mins = 40;
                ground.time = 2000;
            }
            if (selection == 3) {
                ground.satr = 30;
                ground.sotoon = 30;
                ground.mins = 99;
                ground.time = 3000;
            }
            game(ground, arr);
            for (int i = 0; i < ground.sotoon; i++) {
                for (int j = 0; j < ground.satr; j++) {
                    if (arr[i][j] == '*' || arr[i][j] == 'M')
                        cout << '*' << " ";
                }
                cout << endl;
            }
            auto start = high_resolution_clock::now();
            while (true) {
                if(k > k2)
                    break;
                k2=k;
                auto now = high_resolution_clock::now();
                auto duration = duration_cast<seconds>(now - start).count();
                cout << "Time elapsed: " << duration << " seconds" << endl;
                setTextColor(duration % 15);
                if (duration > ground.time){
//                    playLoseSound();
                    cout << "oh no your time is finished goodbye :) game over" << endl;
                    playSoundLoop();
                    for (int i = 0; i < ground.sotoon; i++) {
                        for (int j = 0; j < ground.satr; j++) {
                            if (arr[i][j] == 'Q' || arr[i][j] == '*'){
                                neshan(i , j , arr , ground);
                                cout << arr[i][j] << " ";
                            }
                            else if(arr[i][j] == 'O')
                                cout << "M ";
                            else
                                cout << arr[i][j] << " ";
                        }
                        cout << endl;
                    }
                    cout << "please inter your username :";
                    char usernam[100];
                    cin.ignore();
                    cin .getline(usernam ,100) ;
                    bool isbefor=false;
                    for(int i=0 ; i<k ; i++){
                        if(strcmp(Player[i].username , usernam) ==0){
                            isbefor = true;
                            Player[i].losnumber += 1;
                            k2 = k-1;
                        }
                    }
                    if (not isbefor) {
                        strcpy(Player[k].username , usernam);
                        Player[k].winnumber = 0;
                        Player[k].losnumber = 1;
                        k++;
                    }
                }
                cout << "make your move" << endl;
                cout << "1. Choose a room " << endl << "2. Make a flag" << endl << "3. Remove a flag" << endl
                     << "4. exit" << endl;
                cin >> move;
                int a, b;
                if (move == 1) {
                    if(k > k2)
                        break;
                    k2= k;
                    cout << "enter a satr and sotoon" << endl;
                    cout << "satr :";
                    cin >> a;
                    cout << "sotoon :";
                    cin >> b;
                    while (((ground.sotoon - a) < 0 || (ground.sotoon - a) >= ground.sotoon) ||
                           (b - 1 < 0 || b - 1 >= ground.satr) ) {
                        playErrorSound();
                        cout << "satr :";
                        cin >> a;
                        cout << "sotoon :";
                        cin >> b;
                    }
                    while(arr[(ground.sotoon - a)][b - 1]=='M' && isFirst(ground , arr))
                        game(ground , arr);
                    if(arr[(ground.sotoon - a)][b - 1] == 'Q' || arr[(ground.sotoon - a)][b - 1] == 'O' ){
                        int key;
                        cout << "are you sure to choose this flag room???"<< endl << "1. Yes hahaha 2.No Im joking!!!" << endl;
                        cin >> key;
                        if(key== 1){
                            if(arr[(ground.sotoon - a)][b - 1] == 'Q')
                                arr[(ground.sotoon - a)][b - 1] = '*';
                            else
                                arr[(ground.sotoon - a)][b - 1] = 'M';
                        }
                    }
                    if (arr[(ground.sotoon - a)][b - 1] == 'M') {
                        playLoseSound();
//                        playSoundLoop();
                        cout << "oh no you choose the min goodbye :) game over" << endl;
                        for (int i = 0; i < ground.sotoon; i++) {
                            for (int j = 0; j < ground.satr; j++) {
                                if (arr[i][j] == 'Q' || arr[i][j] == '*'){
                                    neshan(i , j , arr , ground);
                                    cout << arr[i][j] << " ";
                                }
                                else if(arr[i][j] == 'O')
                                    cout << "M ";
                                else
                                    cout << arr[i][j] << " ";
                            }
                            cout << endl;
                        }
                        cout << "please inter your username :";
                        char usernam[100];
                        cin.ignore();
                        cin .getline(usernam ,100) ;
                        int isbefor=0;
                        for(int i=0 ; i<k ; i++){
                            if(strcmp(Player[i].username , usernam) ==0){
                                isbefor = 1;
                                Player[i].losnumber += 1;
                                k2 = k-1;
                            }
                        }
                        if (isbefor == 0) {
                            strcpy(Player[k].username , usernam);
                            Player[k].winnumber = 0;
                            Player[k].losnumber = 1;
                            k++;
                        }
                    }
                    else if(arr[(ground.sotoon - a)][b - 1] != 'O' && arr[(ground.sotoon - a)][b - 1] != 'Q'){
                        neshan((ground.sotoon - a), b - 1, arr, ground);
                        printplay(arr , ground);
                    }
                    if (isgamevin(arr, ground) && arr[(ground.sotoon - a)][b - 1] !='M') {
                        int Timewin = duration/selection;
                        playVictorySound();
//                        playSoundLoop2();
                        cout << "baba benazam ***  You are the winner of the game Get your prize" << endl;
                        for (int i = 0; i < ground.sotoon; i++){
                            for (int j = 0; j < ground.satr; j++){
                                if(arr[i][j]== 'O')
                                    cout << 'M';
                                else
                                    cout << arr[i][j] << " ";
                            }
                            cout << endl;
                        }

                        cout << "please inter your username :";
                        char usernam[100];
                        cin.ignore();
                        cin .getline(usernam ,100) ;
                        bool isbefor=false;
                        for(int i=0 ; i<k ; i++){
                            if(strcmp(Player[i].username , usernam) ==0){
                                isbefor = true;
                                Player[i].losnumber += 1;
                                k2=k-1;
                            }
                        }
                        if (not isbefor) {
                            strcpy(Player[k].username , usernam);
                            Player[k].winnumber = 0;
                            Player[k].losnumber = 1;
                            k++;
                        }
                    }
                }
                else if (move == 2){
                    cout << "oh my god you want to make a flag ok which room ?" << endl;
                    int a , b;
                    cout << "satr :";
                    cin >> a;
                    cout << "sotoon :";
                    cin >> b;
                    if(arr[(ground.sotoon - a)][b -1] == '*')
                        arr[(ground.sotoon - a)][b -1]= 'Q';
                    else if(arr[(ground.sotoon - a)][b -1] == 'M')
                        arr[(ground.sotoon - a)][b -1]= 'O';
                    else{
                        playErrorSound();
                        cout << "You cant make the flag here man!!!" << endl;
                    }
                    printplay(arr , ground);
                }
                else if (move == 3){
                    cout << "Wow you want to remove the flag !!" << endl;
                    int a , b;
                    cout << "satr :";
                    cin >> a;
                    cout << "sotoon :";
                    cin >> b;
                    if(arr[(ground.sotoon - a)][b -1] == 'Q'|| arr[(ground.sotoon - a)][b -1] == 'O')
                        arr[(ground.sotoon - a)][b -1]= '*';
                    else{
                        playErrorSound();
                        cout << "What are you doing man be careful" << endl;
                    }
                    printplay(arr , ground);

                }
                else if(move == 4)
                    break;

            }

        }
        else if(choise == 2){
            for (int i = 0; i < k - 1; i++) {
                for (int j = 0; j < k - i - 1; j++) {
                    if (Player[j].winnumber < Player[j + 1].winnumber) {
                        player temp = Player[j];
                        Player[j] = Player[j + 1];
                        Player[j + 1] = temp;
                    }
                }
            }
            for (int i = 0; i < k - 1; i++) {
                for (int j = 0; j < k - i - 1; j++) {
                    if (Player[j].winnumber == Player[j + 1].winnumber && Player[j].losnumber > Player[j + 1].losnumber) {
                        player temp = Player[j];
                        Player[j] = Player[j + 1];
                        Player[j + 1] = temp;
                    }
                }
            }
            for (int i = 0; i < k - 1; i++) {
                for (int j = 0; j < k - i - 1; j++) {
                    if (Player[j].winnumber == Player[j + 1].winnumber && Player[j].losnumber == Player[j + 1].losnumber
                    && Player[j].timewin > Player[j + 1].timewin) {
                        player temp = Player[j];
                        Player[j] = Player[j + 1];
                        Player[j + 1] = temp;
                    }
                }
            }
            for(int i=0; i < k; i++){
                cout << i+1 << " ) "  << Player[i].username << " || wins : " << Player[i].winnumber<< " || loose :"<<  Player[i].losnumber << " ||Time in game for wining :"<<
                Player[i].timewin;
                cout << endl;
            }
        }
        else if(choise == 3)
            return 0;
        writePlayersToFile( Player ,k);
    }
    return 0;

}
