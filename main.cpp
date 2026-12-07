#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>

using namespace std;

void printMenu() {
    cout << "1 - Ler vocabulário do arquivo \"documentos.txt\" (cada linha do arquivo um documento para o vocabulário)" << endl;
    cout << "2 - Ler vocabulário de todos arquivos (preenchê-los em /archives)" << endl;
    cout << "3 - Exibir vocabulário" << endl;
    cout << "4 - Comparar documentos (preencher em /comparision)" << endl;
    cout << "5 - Carregar semântica (preencher documentos em \"/semantica\")" << endl;
    cout << "6 - Gerar frases" << endl;
    cout << "7 - Menu de explicação" << endl;
    cout << "Pressione qualquer outra tecla para sair" << endl;
}

void waitInputToReturn() {
    string input;
    cout << endl << endl << "Pressione qualquer tecla para voltar ao menu" << endl;
    cin >> input;
    cin.clear();
}

string formatLine(string unformatedLine) {
    string formatedLine;
    bool isLastCharSpace = true;

    for (int c = 0; unformatedLine[c] != '\0' ; c++) {
        if (unformatedLine[c] >= 'A' && unformatedLine[c] <= 'Z'  ){
            formatedLine.push_back(unformatedLine[c] + ' ');
            isLastCharSpace = false;
        } else if (unformatedLine[c] >= 'a' && unformatedLine[c] <= 'z' ){
            formatedLine.push_back(unformatedLine[c]);
            isLastCharSpace = false;
        } else if (unformatedLine[c] == ' ' && isLastCharSpace == false){
            formatedLine.push_back(' ');
            isLastCharSpace = true;
        }
    }

    return formatedLine;
}

vector<string> readFileDocuments(string documentName){
    ifstream document(documentName);

    if(!document.is_open()){
        return {};
    }

    vector<string> documents;
    string line;

    while(getline(document, line)){
        documents.push_back(formatLine(line));
    }

    return documents;
}

void printDocument(string document){
    cout << document << endl;
}

vector<string> getSingleDocumentVocabulary(string document) {

    vector<string> vocabulary;

    string word;

    for (int i = 0; i <= (int) document.size(); i++) {
        char letter = document[i];
        if (letter != ' ' && letter != '\0') {
            word.push_back(letter);
        } else if((int) word.size() > 0) {
            bool isVocabularyExists = false;
            for(int j = 0; j < (int)vocabulary.size(); j++) {
                if (vocabulary[j] == word){
                    isVocabularyExists = true;
                }
            }
            if(isVocabularyExists == false) {
                vocabulary.push_back(word);
            }
            word = "";
        }
    }

    return vocabulary;
}

vector<string> getAllDocumentsVocabulary(vector<string> documents) {

    vector<string> vocabulary;

    for (int i = 0; i < (int) documents.size(); i++){
        string word;

        for (int j = 0; j <= (int)documents[i].size(); j++) {
            char letter = documents[i][j];
            if (letter != ' ' && letter != '\0') {
                word.push_back(letter);
            } else if((int)word.size() > 0) {
                bool isVocabularyExists = false;
                for(int c = 0; c < (int)vocabulary.size(); c++) {
                    if (vocabulary[c] == word){
                        isVocabularyExists = true;
                    }
                }
                if(isVocabularyExists == false) {
                    vocabulary.push_back(word);
                }
                word = "";
            }
        }
    }

    return vocabulary;
}

void printVocabulary(vector<string> vocabulary){
    for (int c = 0; c < (int)vocabulary.size(); c++){
        if (c == (int)vocabulary.size() - 1 ){
            cout << vocabulary[c] << ".";
        } else{
            cout << vocabulary[c] << ", ";
        }
    }
}

void readVocabularyAndPrint() {
    string documentName = "documentos.txt";

    vector<string> documents = readFileDocuments(documentName);

    if ((int)documents.size() == 0){
        cout <<
        "Documento de entrada vazio, para utilizar o programa corretamente o arquivo \"documentos.txt\" deve estar preenchido com texto, sendo cada linha do arquivo um documento (frase) lido pelo programa."
        << endl;

        return;
    }

    vector<string> allDocumentsVocabulary = getAllDocumentsVocabulary(documents);
    vector<string> document1Vocabulary = getSingleDocumentVocabulary(documents[0]);

    printVocabulary(allDocumentsVocabulary);
    printVocabulary(document1Vocabulary);
}

int main(){
    char option;
    bool continueExecution = true;

    while(continueExecution) {
        system("clear");
        printMenu();
        cin >> option;

        switch (option) {
            case '1':
                system("clear");
                readVocabularyAndPrint();
                waitInputToReturn();
                break;
            case '2':
                cout << "Funcionalidade em desenvolvimento" << endl;
                continueExecution = false;
                break;
            case '3':
                cout << "Funcionalidade em desenvolvimento" << endl;
                continueExecution = false;
                break;
            case '4':
                cout << "Funcionalidade em desenvolvimento" << endl;
                continueExecution = false;
                break;
            case '5':
                cout << "Funcionalidade em desenvolvimento" << endl;
                continueExecution = false;
                break;
            case '6':
                cout << "Funcionalidade em desenvolvimento" << endl;
                continueExecution = false;
                break;
            case '7':
                cout << "Funcionalidade em desenvolvimento" << endl;
                continueExecution = false;
                break;
            default:
                cout << endl << "Execução encerrada" << endl;
                continueExecution = false;
                return 0;
        }
    }
}
