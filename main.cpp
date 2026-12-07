#include <fstream>
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <cstdlib>
#include <cmath>
#include <ctime>

using namespace std;

void printMenu()
{
    cout << "- - - - - BAG OF WORDS - - - - -" << endl
         << endl;
    cout << "1 - Ler vocabulário de um arquivo" << endl;
    cout << "2 - Exibir vocabulário carregado" << endl;
    cout << "3 - Exibir matriz de frequências" << endl;
    cout << "4 - Comparar vocabulários de arquivos" << endl;
    cout << "5 - Gerar frases" << endl;
    cout << "6 - Salvar vocabulário" << endl;
    cout << "7 - Carregar vocabulário" << endl;
    cout << "8 - Menu de Ajuda" << endl
         << endl;
    cout << "Pressione qualquer outra tecla para sair" << endl
         << endl;
}

void waitInputToReturn()
{
    string input;
    cout << endl
         << "Pressione qualquer tecla para voltar ao menu" << endl
         << endl;
    cin >> input;
    cin.clear();
}

string formatLine(string unformatedLine)
{
    string formatedLine;
    bool isLastCharSpace = true;

    for (int c = 0; unformatedLine[c] != '\0'; c++)
    {
        if (unformatedLine[c] >= 'A' && unformatedLine[c] <= 'Z')
        {
            formatedLine.push_back(unformatedLine[c] + ' ');
            isLastCharSpace = false;
        }
        else if (unformatedLine[c] >= 'a' && unformatedLine[c] <= 'z')
        {
            formatedLine.push_back(unformatedLine[c]);
            isLastCharSpace = false;
        }
        else if (unformatedLine[c] == ' ' && isLastCharSpace == false)
        {
            formatedLine.push_back(' ');
            isLastCharSpace = true;
        }
    }

    return formatedLine;
}

vector<string> readFileDocuments(string documentName)
{
    ifstream document(documentName);

    if (!document.is_open())
    {
        return {};
    }

    vector<string> documents;
    string line;

    while (getline(document, line))
    {
        documents.push_back(formatLine(line));
    }

    return documents;
}

void printDocument(string document)
{
    cout << document << endl;
}

vector<string> getSingleDocumentVocabulary(string document)
{

    vector<string> vocabulary;

    string word;

    for (int i = 0; i <= (int)document.size(); i++)
    {
        char letter = document[i];
        if (letter != ' ' && letter != '\0')
        {
            word.push_back(letter);
        }
        else if ((int)word.size() > 0)
        {
            bool isVocabularyExists = false;
            for (int j = 0; j < (int)vocabulary.size(); j++)
            {
                if (vocabulary[j] == word)
                {
                    isVocabularyExists = true;
                }
            }
            if (isVocabularyExists == false)
            {
                vocabulary.push_back(word);
            }
            word = "";
        }
    }

    return vocabulary;
}

vector<string> getAllDocumentsVocabulary(vector<string> documents)
{

    vector<string> vocabulary;

    for (int i = 0; i < (int)documents.size(); i++)
    {
        string word;

        for (int j = 0; j <= (int)documents[i].size(); j++)
        {
            char letter = documents[i][j];
            if (letter != ' ' && letter != '\0')
            {
                word.push_back(letter);
            }
            else if ((int)word.size() > 0)
            {
                bool isVocabularyExists = false;
                for (int c = 0; c < (int)vocabulary.size(); c++)
                {
                    if (vocabulary[c] == word)
                    {
                        isVocabularyExists = true;
                    }
                }
                if (isVocabularyExists == false)
                {
                    vocabulary.push_back(word);
                }
                word = "";
            }
        }
    }

    return vocabulary;
}

void printVocabulary(vector<string> vocabulary)
{
    cout << endl;
    if (vocabulary.size() <= 0)
    {
        cout << "Vocabulário vazio";
    }
    for (int c = 0; c < (int)vocabulary.size(); c++)
    {
        if (c == (int)vocabulary.size() - 1)
        {
            cout << vocabulary[c] << ".";
        }
        else
        {
            cout << vocabulary[c] << ", ";
        }
    }
    cout << endl;
}

bool isWordInDocument(string word, vector<string> document)
{
    for (int i = 0; i < document.size(); i++)
    {
        if (document[i] == word)
        {
            return true;
        }
    }

    return false;
}

void printMatrix(int documentNumber, int vocabularyNumber, vector<vector<bool>> frequenceMatrix, vector<string> allDocumentsVocabulary)
{
    const int maxColumnsPerBlock = 7;

    for (int blockStart = 0; blockStart < vocabularyNumber; blockStart += maxColumnsPerBlock)
    {
        int blockEnd = blockStart + maxColumnsPerBlock;
        if (blockEnd > vocabularyNumber)
        {
            blockEnd = vocabularyNumber;
        }

        cout << endl
             << "   ";
        for (int j = blockStart; j < blockEnd; j++)
        {
            if (allDocumentsVocabulary[j].size() % 2 == 0)
            {
                cout << " ";
            }
            cout << allDocumentsVocabulary[j] << " | ";
        }
        cout << endl;
        for (int i = 0; i < documentNumber; i++)
        {
            cout << " " << i + 1 << " ";
            for (int j = blockStart; j < blockEnd; j++)
            {
                for (int k = 0; k < floor(allDocumentsVocabulary[j].size() / 2); k++)
                {
                    cout << " ";
                }
                cout << (frequenceMatrix[i][j] ? 'X' : ' ');
                for (int k = 0; k < floor(allDocumentsVocabulary[j].size() / 2); k++)
                {
                    cout << " ";
                }
                cout << " | ";
            }
            cout << endl;
        }
    }
}

string readUserFilePath()
{
    string filePath;
    cout << "Insira o caminho do arquivo de vocabulário:" << endl
         << endl;
    cin >> filePath;
    cout << endl;
    return filePath;
}
void readVocabularyFrom(vector<string> &vocabulary, string filePath)
{

    vector<string> documents = readFileDocuments(filePath);

    if ((int)documents.size() == 0)
    {
        cout << endl
             << "Documento de entrada vazio ou não encontrado, para utilizar o programa corretamente crie um arquivo .txt, referencie-o corretamente na leitura e formate-o corretamente (cada linha do arquivo um documento (frase) lido pelo programa) - Em dúvida utilizar a opção de ajuda no menu."
             << endl;

        return;
    }

    vector<string> allDocumentsVocabulary = getAllDocumentsVocabulary(documents);

    for (int i = 0; i < allDocumentsVocabulary.size(); i++)
    {
        if (!isWordInDocument(allDocumentsVocabulary[i], vocabulary))
        {
            vocabulary.push_back(allDocumentsVocabulary[i]);
        }
    }

    cout << endl
         << "Documento lido com sucesso!" << endl;
}

void printMatrixFileDocsXVocabulary(vector<string> &vocabulary, string filePath)
{

    vector<string> documents = readFileDocuments(filePath);
    int documentNumber = documents.size();

    if ((int)documents.size() == 0)
    {
        cout << "Documento de entrada vazio ou não encontrado, para utilizar o programa corretamente crie um arquivo .txt, referencie-o corretamente na leitura e formate-o corretamente (cada linha do arquivo um documento (frase) lido pelo programa) - Em dúvida utilizar a opção de ajuda no menu."
             << endl;

        return;
    }

    int vocabularyNumber = vocabulary.size();

    vector<vector<bool>> frequenceMatrix(documentNumber, vector<bool>(vocabularyNumber));

    for (int i = 0; i < documentNumber; i++)
    {
        vector<string> currentDocument = getSingleDocumentVocabulary(documents[i]);

        for (int j = 0; j < vocabularyNumber; j++)
        {
            frequenceMatrix[i][j] = isWordInDocument(vocabulary[j], currentDocument);
        }
    }

    printMatrix(documentNumber, vocabularyNumber, frequenceMatrix, vocabulary);
}

void compareFiles(string filePath1, string filePath2)
{
    vector<string> documents1 = readFileDocuments(filePath1);
    vector<string> documents2 = readFileDocuments(filePath2);
    vector<string> allDocuments1Vocabulary = getAllDocumentsVocabulary(documents1);
    vector<string> allDocuments2Vocabulary = getAllDocumentsVocabulary(documents2);
    int vocabularyNumber1 = allDocuments1Vocabulary.size();
    int vocabularyNumber2 = allDocuments2Vocabulary.size();

    if ((int)documents1.size() == 0 || (int)documents2.size() == 0)
    {
        cout << "Documentos de entrada vazios ou não encontrados, para utilizar o programa corretamente crie um arquivo .txt, referencie-o corretamente na leitura e formate-o corretamente (cada linha do arquivo um documento (frase) lido pelo programa) - Em dúvida utilizar a opção de ajuda no menu."
             << endl;

        return;
    }

    int comparableWords1 = 0;

    for (int i = 0; i < vocabularyNumber1; i++)
    {
        bool isWordInAnotherVocabulary = false;
        for (int j = 0; j < vocabularyNumber2; j++)
        {
            if (allDocuments1Vocabulary[i] == allDocuments2Vocabulary[j])
            {
                isWordInAnotherVocabulary = true;
            }
        }
        if (isWordInAnotherVocabulary)
        {
            comparableWords1++;
        }
    }

    int comparableWords2 = 0;

    for (int i = 0; i < vocabularyNumber2; i++)
    {
        bool isWordInAnotherVocabulary = false;
        for (int j = 0; j < vocabularyNumber1; j++)
        {
            if (allDocuments2Vocabulary[i] == allDocuments1Vocabulary[j])
            {
                isWordInAnotherVocabulary = true;
            }
        }
        if (isWordInAnotherVocabulary)
        {
            comparableWords2++;
        }
    }

    cout << fixed << setprecision(2);
    cout << (((double)comparableWords1) / vocabularyNumber1) * 100 << endl;
    cout << (((double)comparableWords2) / vocabularyNumber2) * 100 << endl;
}

void saveVocabulary(vector<string> &vocabulary)
{
    ofstream file("vocabulary/vocabulary.txt");

    for (int i = 0; i < (int)vocabulary.size(); i++)
    {
        file << vocabulary[i] << endl;
    }

    cout << endl
         << "Vocabulário salvo com sucesso em \"vocabulary/vocabulary.txt\"!" << endl;
}

void loadVocabulary(vector<string> &vocabulary)
{
    ifstream file("vocabulary/vocabulary.txt");

    if (!file.is_open())
    {
        cout << endl
             << "Nenhum vocabulário salvo foi encontrado em \"vocabulary/vocabulary.txt\"." << endl;
        return;
    }

    string word;
    while (getline(file, word))
    {
        if ((int)word.size() > 0 && !isWordInDocument(word, vocabulary))
        {
            vocabulary.push_back(word);
        }
    }

    cout << endl
         << "Vocabulário carregado com sucesso!" << endl;
}

void generateSentences(vector<string> &vocabulary)
{
    if ((int)vocabulary.size() == 0)
    {
        cout << endl
             << "Vocabulário vazio, carregue um vocabulário antes de gerar frases (opções 1 ou 7)." << endl;
        return;
    }

    const int sentenceCount = 5;
    const int minWordsPerSentence = 3;
    const int maxWordsPerSentence = 7;

    cout << endl;
    for (int s = 0; s < sentenceCount; s++)
    {
        int wordCount = minWordsPerSentence + rand() % (maxWordsPerSentence - minWordsPerSentence + 1);

        for (int w = 0; w < wordCount; w++)
        {
            int randomIndex = rand() % vocabulary.size();
            cout << vocabulary[randomIndex];
            if (w < wordCount - 1)
            {
                cout << " ";
            }
        }
        cout << "." << endl;
    }
}

void printHelpMenu()
{
    cout << endl;
    cout << "1 - Ler vocabulário de um arquivo:" << endl;
    cout << "    Pede o caminho de um arquivo .txt (cada linha do arquivo é um documento/frase)" << endl;
    cout << "    e acrescenta todas as palavras novas encontradas nele ao vocabulário global." << endl
         << endl;

    cout << "2 - Exibir vocabulário carregado:" << endl;
    cout << "    Mostra todas as palavras que já foram acrescentadas ao vocabulário global até agora." << endl
         << endl;

    cout << "3 - Exibir matriz de frequências:" << endl;
    cout << "    Pede o caminho de um arquivo .txt e exibe uma matriz documento x vocabulário," << endl;
    cout << "    marcando com 'X' as palavras do vocabulário global presentes em cada documento do arquivo." << endl;
    cout << "    Caso o vocabulário tenha mais de 7 palavras, a matriz é dividida em blocos de até 7 colunas." << endl
         << endl;

    cout << "4 - Comparar vocabulários de arquivos:" << endl;
    cout << "    Pede o caminho de dois arquivos .txt e calcula, em porcentagem, o quanto o vocabulário" << endl;
    cout << "    de um arquivo está presente no vocabulário do outro (nos dois sentidos)." << endl
         << endl;

    cout << "5 - Gerar frases:" << endl;
    cout << "    Gera frases aleatórias de 3 a 7 palavras, sorteadas a partir do vocabulário global carregado." << endl
         << endl;

    cout << "6 - Salvar vocabulário:" << endl;
    cout << "    Grava o vocabulário global atual no arquivo \"vocabulary/vocabulary.txt\" (uma palavra por linha)." << endl
         << endl;

    cout << "7 - Carregar vocabulário:" << endl;
    cout << "    Lê o arquivo \"vocabulary/vocabulary.txt\" e acrescenta suas palavras ao vocabulário global." << endl
         << endl;

    cout << "8 - Menu de Ajuda:" << endl;
    cout << "    Exibe esta explicação sobre cada opção do menu." << endl;
}

void clearTerminal()
{
    system("clear");
}

int main()
{
    char option;
    bool continueExecution = true;
    vector<string> globalVocabulary;
    srand(time(0));

    while (continueExecution)
    {
        clearTerminal();
        printMenu();
        cin >> option;

        switch (option)
        {
        case '1':
            clearTerminal();
            readVocabularyFrom(globalVocabulary, readUserFilePath());
            waitInputToReturn();
            break;
        case '2':
            clearTerminal();
            printVocabulary(globalVocabulary);
            waitInputToReturn();
            break;
        case '3':
            clearTerminal();
            printMatrixFileDocsXVocabulary(globalVocabulary, readUserFilePath());
            waitInputToReturn();
            break;
        case '4':
            clearTerminal();
            compareFiles(readUserFilePath(), readUserFilePath());
            waitInputToReturn();
            break;
        case '5':
            clearTerminal();
            generateSentences(globalVocabulary);
            waitInputToReturn();
            break;
        case '6':
            clearTerminal();
            saveVocabulary(globalVocabulary);
            waitInputToReturn();
            break;
        case '7':
            clearTerminal();
            loadVocabulary(globalVocabulary);
            waitInputToReturn();
            break;
        case '8':
            clearTerminal();
            printHelpMenu();
            waitInputToReturn();
            break;
        default:
            clearTerminal();
            cout << endl
                 << "Execução encerrada" << endl;
            continueExecution = false;
            return 0;
        }
    }
}