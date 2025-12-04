#include <iostream.h>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <conio.h>
#include <iomanip>
 
using namespace std;
int main() {
    FILE *fp, *ft;
    char another, choice;
 
struct student {
        char first_name[50], last_name[50];
        char course[100];
        int section;
    };
 
    struct student e;
    char xfirst_name[50], xlast_name[50];
    long int recsize;
 
    fp=fopen("users.txt","rb+");
 
    if (fp == NULL) {
        fp = fopen("users.txt","wb+");
 
        if (fp==NULL)
        {
             puts("Cannot open file");
             return 0;
        }
    }
 
 
 recsize = sizeof(e);
 
 while(1) {
     system("cls");
 
     cout << "\t\t====== SISTEM DE INFORMAÇAO DE ESTUDANTES ======";
     cout <<"\n\n                                          ";
     cout << "\n\n";
     cout << "\n \t\t\t 1. Adicionar Registro";
     cout << "\n \t\t\t 2. Lista de Alunos";
     cout << "\n \t\t\t 3. Modificar Registro";
     cout << "\n \t\t\t 4. Deletar Registro ";
     cout << "\n \t\t\t 5. Sair do Programa";
     cout << "\n\n";
     cout << "\t\t\t Selecione uma Opção :=> ";
     fflush(stdin);
     choice = getche();
     switch(choice)
     {
      case '1' :
            fseek(fp,0,SEEK_END);
            another ='Y';
            while(another == 'Y' || another == 'y')
            {
                  system("cls");
                cout << "Digite o Primeiro Nome: ";
                cin >> e.first_name;
                cout << "Digite o Sobrenome : ";
                cin >> e.last_name;
                cout << "Digite o Curso    : ";
                cin >> e.course;
                cout << "Digite a Turma   : ";
                cin >> e.section;
                fwrite(&e,recsize,1,fp);
                cout << "\n Adicionar novo registro? (Y/N) ";
                fflush(stdin);
                another = getchar();
            }
            break;
   case '2':
            system("cls");
           rewind(fp);
           cout << "=== Visualizar Registros no Banco de Dados ===";
           cout << "\n";
           while (fread(&e,recsize,1,fp) == 1){
           cout << "\n";
           cout <<"\n" << e.first_name << setw(10)  << e.last_name;
           cout << "\n";
           cout <<"\n" <<e.course <<  setw(8)  << e.section;
           }
           cout << "\n\n";
           system("pause");
           break;
 
   case '3' :
            system("cls");
          another = 'Y';
          while (another == 'Y'|| another == 'y')
          {
              cout << "\n Digite o Sobrenome do Estudante : ";
              cin >> xlast_name;
 
            rewind(fp);
            while (fread(&e,recsize,1,fp) == 1)
            {
                if (strcmp(e.last_name,xlast_name) == 0)
                {
                cout << "Digite o novo nome : ";
                cin >> e.first_name;
                cout << "Digite o novo sobrenome : ";
                cin >> e.last_name;
                cout << "Digite o novo curso    : ";
                cin >> e.course;
                cout << "Digite a nova turma   : ";
                cin >> e.section;
                fseek(fp, - recsize, SEEK_CUR);
                fwrite(&e,recsize,1,fp);
                break;
                }
                else
                cout<<"Registro não Encontrado";
            }
            cout << "\n Modificar outro registro (Y/N) ";
                fflush(stdin);
                another = getchar();
            }
            break;
 
 
     case '4':
       system("cls");
           another = 'Y';
          while (another == 'Y'|| another == 'y')
          {
              cout << "\n Digite o sobrenome do mestudante para deletar : ";
              cin >> xlast_name;
 
              ft = fopen("temp.dat", "wb");
 
              rewind(fp);
              while (fread (&e, recsize,1,fp) == 1)
 
                 if (strcmp(e.last_name,xlast_name) != 0)
                {
                    fwrite(&e,recsize,1,ft);
                }
                fclose(fp);
                fclose(ft);
                remove("users.txt");
                rename("temp.dat","users.txt");
 
                fp=fopen("users.txt","rb+");
 
                cout << "\n Deletar outro registro (Y/N) ";
                fflush(stdin);
                another = getchar();
              }
 
              break;
 
              case '5':
              fclose(fp);
              cout << "\n\n";
              cout << "\t\t     OBRIGADO POR UTILIZAR ESTE SOFTWARE";
              cout << "\n\n";
              exit(0);
          }
     }
 
 
system("pause");
return 0;
}