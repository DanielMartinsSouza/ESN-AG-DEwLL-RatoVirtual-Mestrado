#include <iostream>

using namespace std;

char nameDir[] = "output";

void apaga_arquivos(int nroExec)
{
    char nome[64];

    sprintf(nome,"%s/pop_%d.dat", nameDir, nroExec);
    remove(nome);
    sprintf(nome,"%s/MelhoresIndividuos_%d.dat", nameDir, nroExec);
    remove(nome);
    sprintf(nome,"%s/fit_%d.dat", nameDir, nroExec);
    remove(nome);
    sprintf(nome,"%s/mfi_%d.dat", nameDir, nroExec);
    remove(nome);
    cout << "Arquivos apagados com sucesso!" << endl << endl;
}