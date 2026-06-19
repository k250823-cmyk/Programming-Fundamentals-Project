#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<time.h>
#include<ctype.h>
#include<conio.h>

#define MAXQ 50

char namesArr[100][50];
char topicArr[100][50];
char difficultyArr[100][50];
int scoreArr[100];
char timeArr[100][50];

char topicNames[][20] = {"Math", "Science", "History"};
char difficultyNames[][20] = {"Easy", "Medium", "Hard"};


int loadScores(){
    FILE *fp = fopen("scores.txt","r");
    if(!fp){
    	printf("Error: Unable to open scores.txt for reading.\n");
    	return 0;
	}

    int n=0;
    while(fscanf(fp,"%49[^,],%49[^,],%49[^,],%d,%49[^\n]\n",
        namesArr[n],
        topicArr[n],
        difficultyArr[n],
        &scoreArr[n],
        timeArr[n])==5){
        n++;
    }
    fclose(fp);
    return n;
}

void showLeaderboard(){
    int n=loadScores();
    int i,j;
    if(n==0){
        printf("No scores found.\n");
        return;
    }

    for(i=0;i<n-1;i++){
        for(j=i+1;j<n;j++){
            if(scoreArr[j]>scoreArr[i]){
                char tempName[50],tempTime[50],tempTopic[50],tempDiff[50];;
                int c;

                strcpy(tempName,namesArr[i]);
                strcpy(namesArr[i],namesArr[j]); // swapping of names
                strcpy(namesArr[j],tempName);

                strcpy(tempTopic,topicArr[i]); 
				strcpy(topicArr[i],topicArr[j]); // swapping of topic
				strcpy(topicArr[j],tempTopic); 
				
                strcpy(tempDiff,difficultyArr[i]);
				strcpy(difficultyArr[i],difficultyArr[j]); // swapping of difficulty level
				strcpy(difficultyArr[j],tempDiff);
				
                c=scoreArr[i]; 
				scoreArr[i]=scoreArr[j]; // swapping of score
				scoreArr[j]=c;

                strcpy(tempTime,timeArr[i]); 
                strcpy(timeArr[i],timeArr[j]);// swapping of time
                strcpy(timeArr[j],tempTime);
            }
        }
    }

    printf("\n\t\tLEADERBOARD (Exam Mode)\n\n");
	printf("Name\t   Score\tTopic\t  Difficulty Level\t   Time(submission)\n");

	for(i=0;i<n;i++){
    	printf("%s\t     %d\t        %s\t       %s\t       %s\n",
        namesArr[i],
        scoreArr[i],
        topicArr[i],
        difficultyArr[i],
        timeArr[i]);
	}
}

void saveScore(char name[],char topic[],char diff[],int score,int mode){
    
	if(mode != 1){
		return; // only save exam mode scores
	}
	FILE *fp = fopen("scores.txt","a");
    if(!fp){
    	printf("Error: Unable to open scores.txt for writing.\n");
    	return;
	}

    time_t now =time(NULL);
    char *t =ctime(&now); // ctime returns address of character array
    t[strcspn(t,"\n")] =0; // newline char remove
	
    fprintf(fp,"%s,%s,%s,%d,%s\n",
    name,
    topic,  // Topic name
    diff,  // Difficulty name
    score,t);

    fclose(fp);
}

char qArr[MAXQ][256]; //256 char long question
char aArr[MAXQ][100]; // 100 char long options
char bArr[MAXQ][100];
char cArr[MAXQ][100];
char dArr[MAXQ][100];
char correctArr[MAXQ];

int loadQuestions(char filename[]){
    FILE *fp =fopen(filename,"r");
    if (!fp){
        printf("Cannot open %s\n",filename);
        return 0;
    }

    int n=0; // counter of questions loaded

    while(n<MAXQ &&
        fgets(qArr[n],sizeof(qArr[n]),fp) &&
        fgets(aArr[n],sizeof(aArr[n]),fp) &&
        fgets(bArr[n],sizeof(bArr[n]),fp) && // reads all 5 lines of a question block(with options  
        fgets(cArr[n],sizeof(cArr[n]),fp) && // if any line fails to read loop stops)
        fgets(dArr[n],sizeof(dArr[n]),fp)){

        qArr[n][strcspn(qArr[n],"\n")] = 0;
        aArr[n][strcspn(aArr[n],"\n")] = 0;
        bArr[n][strcspn(bArr[n],"\n")] = 0;
        cArr[n][strcspn(cArr[n],"\n")] = 0;
        dArr[n][strcspn(dArr[n],"\n")] = 0;

        char ans[20];
        if(!fgets(ans,sizeof(ans),fp)) break;
        sscanf(ans,"ANSWER: %c",&correctArr[n]); // scans correct answer
        n++; // question read count increases
    }
    fclose(fp);
    return n;
}

struct Option{
    char text[100]; // represents option text
    char label;     // represents option label(A,B,C,D)
};

char getAnswer(){
    char ans;
    while(1){
        ans = _getch();
        if(ans>='a' && ans<='d') ans -= 32; // convert lowercase to uppercase
        if(ans>='A' && ans<='D'){
            printf("%c\n", ans);
            return ans;
        }
        printf("\nInvalid input! Enter A, B, C, or D: ");
    }
}

int askQuestion(int idx){
	int i;
    printf("\n%s\n",qArr[idx]);

    char options[4][100];
    char correct = correctArr[idx];     // e.g 'A'
    int correctIndex = correct-'A';   // converts 'A'->0, 'B'->1

    // Copy original options(may contain "A) "so strip label)
    strcpy(options[0],aArr[idx]);
    strcpy(options[1],bArr[idx]);
    strcpy(options[2],cArr[idx]);
    strcpy(options[3],dArr[idx]);

    // Remove A) , B), etc from options
    for(i=0;i<4;i++) {
        if (options[i][1] == ')' || options[i][2] == ')'){
            memmove(options[i],options[i]+3,strlen(options[i])); // shift the string to right removing label
        }
    }

    // Mapping array (keeps track where each orignal option goes)
    int map[4]={0, 1, 2, 3};

    for (i=3;i>0;i--){
        int r = rand()%(i + 1); // generates random index b/w 0 and i

        // swap option text
        char temp[100];
        strcpy(temp,options[i]);
        strcpy(options[i],options[r]);
        strcpy(options[r],temp);

        // swap mapping
        int t = map[i];
        map[i] = map[r];
        map[r] = t;
    }

    // Determine new correct position
    int newCorrectIndex=-1;
    for(i=0;i<4; i++){         // Loop through shuffled position
        if (map[i]==correctIndex){
            newCorrectIndex=i;
            break;
        }
    }

    char newCorrect ='A'+newCorrectIndex; // convert back to letter

    // Display shuffled options
    for(i=0; i<4;i++){
        printf("%c) %s\n",'A'+i,options[i]);
    }

    printf("\nYou have 20 seconds to answer.\nEnter your answer: ");

    time_t start =time(NULL); // time when user begin
    char ans = 0;

    while(1){
        if(time(NULL)-start>=20){
            printf("\nTIME UP!\n");
            return 0;
        }

        if(_kbhit()){  // return true if a key was pressed
            ans=getAnswer();
            printf("%c\n",ans);
            break;
        }
    }

    // Check correct answer
    if (ans==newCorrect)
        return 1;

    return 0;
}

int askPracticeQuestion(int idx) {
    printf("\n%s",qArr[idx]);
    printf("\n%s",aArr[idx]);
    printf("\n%s",bArr[idx]);
    printf("\n%s",cArr[idx]);
    printf("\n%s",dArr[idx]);

    printf("\nEnter your answer : ");

    char ans=getAnswer();

    if(ans==correctArr[idx] || ans==correctArr[idx]+32){
        printf("Correct Answer!\n");
        return 1;
    } else {
        printf("Wrong! Correct answer is : %c\n",correctArr[idx]);
        return 0;
    }
}

int getValidChoice(int min, int max){
    char input[100];
    int choice,i;
    while(1){
        scanf("%s",input);
        int isDigitOnly = 1;
        for(i=0;input[i];i++){
            if(!isdigit(input[i])){
                isDigitOnly = 0;
                break;
            }
        }
        if(isDigitOnly){
            choice = atoi(input);
            if(choice>=min && choice<=max)
                return choice;
        }
        printf("Invalid input! Please enter a number between %d and %d: ", min, max);
    }
}

void startQuiz(){
    srand(time(NULL));
	int i;
    char name[50];
    printf("Enter your name : ");
    scanf(" %49[^\n]", name);
    int c;
	while ((c = getchar()) != '\n' && c != EOF);
    
    printf("\nSelect Mode:\n1. Exam Mode(With Timer)\n2. Practice Mode(No Timer + Instant Feedback)\nSelect your choice : ");
	int mode = getValidChoice(1,2);


    printf("\nSelect Topic:\n1. Math\n2. Science\n3. History\nEnter your choice : ");
    int topic = getValidChoice(1,3);

    printf("\nSelect Difficulty:\n1. Easy\n2. Medium\n3. Hard\nEnter your choice : ");
    int diff = getValidChoice(1,3);

    char filename[50];

    if(topic==1 && diff==1){
    	strcpy(filename, "math_easy.txt");	
	}
    if(topic==1 && diff==2){
    	 strcpy(filename, "math_medium.txt");
	}
    if(topic==1 && diff==3){
    	strcpy(filename, "math_hard.txt");
	}

    if(topic==2 && diff==1) {
    	strcpy(filename, "science_easy.txt");
	}
    if(topic==2 && diff==2){
    	strcpy(filename, "science_medium.txt");
	}
    if(topic==2 && diff==3){
    	strcpy(filename, "science_hard.txt");	
	}

    if(topic==3 && diff==1){
    	strcpy(filename, "history_easy.txt");	
	}
    if(topic==3 && diff==2){
    	strcpy(filename, "history_medium.txt");
	}
    if(topic==3 && diff==3) {
    	strcpy(filename, "history_hard.txt");
	}

    int total = loadQuestions(filename);

    if(total == 0){
        printf("No questions loaded.\n");
        return;
    }
    
    for(i=total-1;i>0;i--){
        int r = rand()%(i+1); // generates random index b/w 0 and i

        char tq[256];
        strcpy(tq,qArr[i]);
        strcpy(qArr[i],qArr[r]); // swapping of question text
        strcpy(qArr[r],tq);

        char t1[100],t2[100],t3[100],t4[100],tc;

        strcpy(t1,aArr[i]); 
		strcpy(aArr[i],aArr[r]); 
		strcpy(aArr[r],t1);
		
        strcpy(t2,bArr[i]);
		strcpy(bArr[i],bArr[r]);   // swapping of options 'A','B' etc
		strcpy(bArr[r],t2);
		 
        strcpy(t3,cArr[i]); 
		strcpy(cArr[i],cArr[r]);
		strcpy(cArr[r],t3);
		 
        strcpy(t4,dArr[i]); 
		strcpy(dArr[i],dArr[r]); 
		strcpy(dArr[r],t4);

        tc = correctArr[i];
        correctArr[i] =correctArr[r]; // swapping of correct answer
        correctArr[r] =tc;
    }

    int score=0;
	for(i=0;i<10;i++){
   		printf("\nQUESTION %d:\n", i+1);
    	if(mode == 1){
    		score +=askQuestion(i);
		}
    	else{
    		score +=askPracticeQuestion(i);
		}
	}

    printf("\nQuiz Finished! Your score is : %d\n", score);
    saveScore(name,topicNames[topic-1],difficultyNames[diff-1],score,mode); // topic-1 as arra index starts from 0
    
    if(score==10)
        printf("Excellent! Perfect score!\n");
    else if(score>=8)
        printf("Great job! You performed very well.\n");
    else if(score>=5)
        printf("Good effort! Keep practicing.\n");
    else if(score>=2)
        printf("You need more practice. Don't give up!\n");
    else
        printf("Better luck next time! Study and try again.\n");
}

int main(){
    printf("\tQUIZ MANAGEMENT SYSTEM\n");
    while(1){
        printf("\n1. Start Quiz\n2. View Leaderboard\n3. Exit\nEnter your choice : ");
        int menu = getValidChoice(1,3); // to accept only 1,2 and 3 choices 

        switch (menu){
            case 1:
                startQuiz();
                break;
                
            case 2:
                showLeaderboard();
                break;

            case 3:
                printf("Exiting...\n");
                return 0;
        }
    }
    return 0;
}

