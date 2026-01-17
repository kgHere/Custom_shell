#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <_string.h>

int interation_count = 0;

typedef struct {
    pid_t pid;
    pid_t ppid;
    char content[120];
} id_infor;

id_infor pro[120];

int pstree_execution();
int parsing(char *name, char **p);
int built_ins(char **p);
int execute_commands(char **p);
int implement_help();
void redirect_intOut(char **args);



int main() {
    char *p[101];
    int temp=0;
    char counta[101];
    for(int i=0;i>-1;i++){
        temp=0;
        printf("Kg-Shell: ");   
        fgets(counta, 101, stdin);
        size_t len = strlen(counta);

        counta[strcspn(counta, "\n")] = '\0';
        if(strcmp(counta,"exit") == 0){
            printf("closing the shell\n");
            exit(0);
            return 0;
        }
        int k=0;

        parsing(counta, p);

        while(p[k]!=NULL){
            if(strcmp(p[k],"pstree")==0){
                temp=2;
                pstree_execution();
            }
            k++;
        }

        k=0;
        if(temp==0){
        while(p[k]!=NULL){
            if((strcmp(p[k],"<")==0)||(strcmp(p[k],">")==0)){
                temp=1;
            }
            k++;
        }}
        if(temp==1){
        pid_t pid = fork();
        if (pid > 0) {
            pro[interation_count].pid = pid;
            pro[interation_count].ppid = getpid();
            strncpy(pro[interation_count].content, p[0], 100);
            pro[interation_count].content[100-1] = '\0';
            interation_count= interation_count + 1;
            wait(NULL);
        } else if (pid == 0) {
            redirect_intOut(p);
            if (execvp(p[0], p) == -1) {
                perror("failed to execute the command");
            }
        } else if(pid<0) {
           printf("Fork is not created");
        }
        }
       
        if(temp==0){
        if(built_ins(p)){
            continue;
        }
        else{
            execute_commands(p);
        }}
    }
    return 0;
}



int implement_help(){
    printf("\n");
    printf("This is the help section of the Kg-shell: \n\n");
    printf("In this shell you have to write the command ,some with arguments and then enter to execute the command\n\n");
    printf("Commands: \n");
    printf("ls: List all the files of the current directory \n");
    printf("cd: To change the path, this command use with the argument(path)\n");
    printf("exit: Use this to exit the shell\n");
    printf("help: To get the know how to use shell\n");
    return 0;
}


int built_ins(char **p){
    if(strcmp(p[0],"ls")==0||strcmp(p[0],"cd")==0){
            execute_commands(p);
            return 1;
        }
    if(strcmp(p[0],"help")==0){
        implement_help();
        return 1;
    }
    return 0;
}



int execute_commands(char **p){
    char path[100];
    pid_t process= fork();
    if(process==0){
        if (strcmp(p[0], "cd") == 0) {
            if (p[1] == NULL) {
                printf("Path or folder name is not mentioned\n ");
            } else if (chdir(p[1]) != 0) {
                perror("cd command not executed");
            }else{
                getcwd(path, sizeof(path));
                printf("Directory changed to: %s\n",path);
            }
        }
        else{
            if(execvp(p[0],p)==-1){
                perror("command does not execute ");
            }
        }
    }  
    else if(process>0){

        pro[interation_count].pid = process;
        pro[interation_count].ppid = getpid();
        strncpy(pro[interation_count].content, p[0], 100);
        pro[interation_count].content[100-1] = '\0';
        interation_count = interation_count +1;
        wait(NULL);
    }
    else if(process<0){
        perror("command does not execute ");
    }
    return 0;

}


int parsing(char *name, char **p){
    int i=0;
    char *space = strtok(name," "); 

    for(;space!=NULL;){
        p[i]=space;
        space = strtok(NULL, " "); 
        i=i+1;
    }
    p[i]= NULL;
    return 0;
}



void redirect_intOut(char **input_pointer) {
    int direct = 0, putfile = -1, outfile = -1;
    for(;input_pointer[direct]!=NULL;){
        if (strcmp(input_pointer[direct], "<") == 0) {
            putfile = open(input_pointer[direct + 1], O_RDONLY);
            if (putfile <= 1) {
                printf("There is something wrong in the entered file");
                return;
            }
            dup2(putfile, 0);
            close(putfile);
            int counta=direct;
            while(input_pointer[counta] != NULL){
                input_pointer[counta] = input_pointer[counta + 2];
                counta=counta+1;
            }
        } else if (strcmp(input_pointer[direct], ">") == 0) {
            outfile = open(input_pointer[direct + 1], O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (outfile < 0) {
                printf("There is some problem while working with output sign");
                return;
            }
            dup2(outfile, 1);
            close(outfile);
            int tempk=direct;
            while(input_pointer[tempk] != NULL){
                input_pointer[tempk] = input_pointer[tempk + 2];
                tempk=tempk+1;
            }
        } else {
            direct=direct+1;
        }
    }
}



int pstree_execution() {
    printf("This is the process tree :\n");
    int counta=0;
    while(counta < interation_count){
        int k=0;
        while(k < counta){
            if (pro[k].pid==pro[counta].ppid) {
                printf("    ");
            }
            k=k+1;
        }
        printf("|-- Process ID: %d (Parent ID: %d) Execution Command: %s\n", pro[counta].pid, pro[counta].ppid, pro[counta].content);
        counta = counta + 1;
    }
    return 1;
}
