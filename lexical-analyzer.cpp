#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define BUFFER_SIZE 100
#define MAX_STATES 25
#define MAX_ALPHABET 40
#define false 0
#define true 1

// Define token types
typedef enum {
    KEYWORD, IDENTIFIER, NUMBER, OPERATOR, DELIMITER, UNKNOWN
} TokenType;

// define a type for a DFA
typedef struct {
    char symbols[MAX_ALPHABET];
    int transition[MAX_STATES][MAX_ALPHABET]; // transition matrix
    int final[MAX_STATES];                    // final states
    int num_states;                           // state numbers
    int num_symbols;                          // Número de símbolos en el alfabeto
} DFA;

// List of keywords
const char *keywords[] = {"if", "else", "while", "return", "for", "struct", NULL};

// List of operators
const char *operators[] = {"+", "-", "*", "/", "=", "==", "!=", "<", ">", "<=", ">=", "&&", "++", "--", "%", NULL};

// List of delimiters
const char *delimiters[] = {"(", ")", "{", "}", ";", "\"", NULL};

// Structure to represent a token
typedef struct {
    TokenType type;
    char value[100];
} Token;

// Function to check if a string is a keyword
int isKeyword(const char *str) {
    for (int i = 0; keywords[i] != NULL; i++) {
        if (strcmp(str, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

// Function to check if a string is an operator
int isOperator(const char *str) {
    for (int i = 0; operators[i] != NULL; i++) {
        if (strcmp(str, operators[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

// Function to check if a string is a delimiter
int isDelimiter(const char *str) {
    for (int i = 0; delimiters[i] != NULL; i++) {
        if (strcmp(str, delimiters[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

// Function to create a token
Token createToken(TokenType type, const char *value) {
    Token token;
    token.type = type;
    strcpy(token.value, value);
    return token;
}

// Function to print a token
void printToken(Token token) {
    switch (token.type) {
        case KEYWORD:
            printf("Keyword: %s\t", token.value);
            break;
        case IDENTIFIER:
            printf("Identifier: %s\t", token.value);
            break;
        case NUMBER:
            printf("Number: %s\t", token.value);
            break;
        case OPERATOR:
            printf("Operator: %s\t", token.value);
            break;
        case DELIMITER:
            printf("Delimiter: %s\t", token.value);
            break;
        default:
            printf("Unknown: %s\t", token.value);
            break;
    }
}

// Lexical analyzer function
void lexicalAnalyzer(const char *source) {
    int i = 0;
    int length = strlen(source);
    char buffer[100];
    int bufferIndex = 0;

    while (i < length) {
        // Skip whitespace
        if (isspace(source[i])) {
            i++;
            continue;
        }

        // Check for keywords and identifiers
        if (isalpha(source[i])) {
            bufferIndex = 0;
            while (isalpha(source[i]) || isdigit(source[i]) || source[i] == '_') {
                buffer[bufferIndex++] = source[i++];
            }
            buffer[bufferIndex] = '\0';
            if (isKeyword(buffer)) {
                printToken(createToken(KEYWORD, buffer));
            } else {
                printToken(createToken(IDENTIFIER, buffer));
            }
            continue;
        }

        // Check for numbers
        if (isdigit(source[i])) {
            bufferIndex = 0;
            while (isdigit(source[i]) || source[i] == '.') {
                buffer[bufferIndex++] = source[i++];
            }
            buffer[bufferIndex] = '\0';
            printToken(createToken(NUMBER, buffer));
            continue;
        }

        // Check for operators
        bufferIndex = 0;
        
        for (int i = 0; source[i] != '\0'; i++) {
            // Check for operators
            bufferIndex = 0;

            // Check if the current character is part of an operator
            buffer[0] = source[i]; // Start with the current character

            // Check for a second character
            if (isOperator(buffer)) {
                // If the next character can form an operator, include it
                if (source[i + 1] != '\0') {
                    char temp[3] = {source[i], source[i + 1], '\0'}; // Temporary buffer for two-character operator
                    if (isOperator(temp)) {
                        buffer[1] = source[i + 1]; // Store second character
                        buffer[2] = '\0'; // Null-terminate
                        printToken(createToken(OPERATOR, buffer));
                        i++; // Move past the second character
                    } else {
                        buffer[1] = '\0'; // Null-terminate for single-character operator
                        printToken(createToken(OPERATOR, buffer));
                    }
                } else {
                    buffer[1] = '\0'; // Null-terminate for single-character operator
                    printToken(createToken(OPERATOR, buffer));
                }
                continue; // Move to the next character
            }
        }

        // Check for delimiters
        bufferIndex = 0;
        char delimiter[2]; // Create a buffer for the delimiter (1 char + null terminator)
        delimiter[0] = source[i];
        delimiter[1] = '\0'; // Null-terminate the string

        if (isDelimiter(delimiter)) {
            // Store the delimiter in the buffer
            buffer[0] = delimiter[0];
            buffer[1] = '\0';
            printToken(createToken(DELIMITER, buffer));
            i++;
            continue;
        }

        // If none of the above, it's an unknown token
        buffer[0] = source[i];
        buffer[1] = '\0';
        printToken(createToken(UNKNOWN, buffer));
        i++;
    }
}

// initialize the DFA with transition matrix
void initDFA(DFA *dfa, int nStates, int nSymbols, int transitions[MAX_STATES][MAX_ALPHABET], int final[], char symbols[]) {
    dfa->num_states = nStates;
    dfa->num_symbols = nSymbols;
    
    // copy transitions and symbols to DFA
    for (int i = 0; i < dfa->num_states; i++) {
        for (int j = 0; j < dfa->num_symbols; j++) {
            dfa->transition[i][j] = transitions[i][j];
        }
    }

    // add the symbols to the DFA
    for (int j = 0; j < dfa->num_symbols; j++) {
        dfa->symbols[j] = symbols[j];
    }

    // set final states
    for (int i = 0; i < dfa->num_states; i++) {
        dfa->final[i] = final[i];
    }
}

// traverse the automata using states and delta function being the matrix
int traverseDFA(DFA *automata, const char *input){
    //if traverse is completed and current state is a final state, return true
    //else if there is no transition or traverse was not completed return -1

    int currentState = 0;
    int symbolIndex;
    int i = 0;

    while (input[i] != '\0') {
        symbolIndex = -1;
        // search index of current symbol in dfa's alphabet
        for (int j = 0; j < automata->num_symbols; j++) {
            if (input[i] == automata->symbols[j]) {
                symbolIndex = j;
                break;
            }
        }

        if (symbolIndex == -1) {
            return false; // symbol not found
        }

        //go to next state
        currentState = automata->transition[currentState][symbolIndex];
        if (currentState == -1) {
            return false; // invalid transition
        }

        i++;
    }

    // Verificar si el estado actual es un estado final
    return automata->final[currentState] ? true : false;   
}

// DFA declaration
void lexicalAnalyzerDFA(
    DFA *keywordsAutomata, DFA *indentifiersAutomata, 
    DFA *numbersAutomata, DFA *operatorsAutomata, 
    DFA *delimitersAutomata, const char *buffer){

    if (traverseDFA(keywordsAutomata, buffer)){
        Token token = createToken(KEYWORD, buffer);
        printToken(token);
    } else if (traverseDFA(indentifiersAutomata, buffer)){
        Token token = createToken(IDENTIFIER, buffer);
        printToken(token);
    } else if (traverseDFA(numbersAutomata, buffer)){
        Token token = createToken(NUMBER, buffer);
        printToken(token);
    } else if (traverseDFA(operatorsAutomata, buffer)){
        Token token = createToken(OPERATOR, buffer);
        printToken(token);
    } else if (traverseDFA(delimitersAutomata, buffer)){
        Token token = createToken(DELIMITER, buffer);
        printToken(token);
    } else {
        Token token = createToken(UNKNOWN, buffer);
        printToken(token);
    }
}

// Function to convert NFA to DFA (to be completed)
// Implement this function based on their understanding
void convertNFAtoDFA(const char *source) { 
    // define transition matrix for keywords 
    int keywordsDFA[MAX_STATES][MAX_ALPHABET] = {
        //c  e  f  h  i  l  n  o  r  s  t  u  w
        {-1, 3,15,-1, 1,-1,-1,-1,10,18,-1,-1, 7}, // Estado 0
        {-1,-1, 2,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1}, // Estado 1
        {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1}, // Estado 2
        {-1,-1,-1,-1,-1, 4,-1,-1,-1,-1,-1,-1,-1}, // Estado 3
        {-1,-1,-1,-1,-1,-1,-1,-1,-1, 5,-1,-1,-1}, // Estado 4
        {-1, 6,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1}, // Estado 5
        {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1}, // Estado 6
        {-1,-1,-1, 8,-1,-1,-1,-1,-1,-1,-1,-1,-1}, // Estado 7
        {-1,-1,-1,-1, 9,-1,-1,-1,-1,-1,-1,-1,-1}, // Estado 8
        {-1,-1,-1,-1,-1, 5,-1,-1,-1,-1,-1,-1,-1}, // Estado 9
        {-1,11,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1}, // Estado 10
        {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,12,-1,-1}, // Estado 11
        {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,13,-1}, // Estado 12
        {-1,-1,-1,-1,-1,-1,-1,-1,14,-1,-1,-1,-1}, // Estado 13
        {-1,-1,-1,-1,-1,-1, 6,-1,-1,-1,-1,-1,-1}, // Estado 14
        {-1,-1,-1,-1,-1,-1,-1,16,-1,-1,-1,-1,-1}, // Estado 15
        {-1,-1,-1,-1,-1,-1,-1,-1,17,-1,-1,-1,-1}, // Estado 16
        {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1}, // Estado 17
        {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,19,-1,-1}, // Estado 18
        {-1,-1,-1,-1,-1,-1,-1,-1,20,-1,-1,-1,-1}, // Estado 19
        {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,21,-1}, // Estado 20
        {22,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1}, // Estado 21
        {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,17,-1,-1}  // Estado 22
    };

    int finalStatesKeywords[] = {2, 6, 17}; // final states
    char symbolsKeywords[] = {'c', 'e', 'f', 'h', 'i', 'l', 'n', 'o', 'r', 's', 't', 'u', 'w'}; // DFA symbols
    DFA keywordsAutomata;
    initDFA(&keywordsAutomata, 23, 13, keywordsDFA, finalStatesKeywords, symbolsKeywords);

    // define transition matrix for identifiers 
    int identifiersDFA[MAX_STATES][MAX_ALPHABET] = {
        //0  1  2  3  4  5  6  7  8  9  a  b  c  d  e  f  g  h  i  j  k  l  m  n  o  p  q  r  s  t  u  v  w  x  y  z 
        {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, // Estado 0
        { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}  // Estado 1
    };

    int finalStatesIdentifiers[] = {1}; // final states
    char symbolsIdentifiers[] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9',
                                'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 
                                'k', 'l', 'm', 'n', 'o', 'p', 'q', 'r', 's', 't', 
                                'u', 'v', 'w', 'x', 'y', 'z'}; // DFA symbols
    DFA identifiersAutomata;
    initDFA(&identifiersAutomata, 2, 36, identifiersDFA, finalStatesIdentifiers, symbolsIdentifiers);

    // define transition matrix for numbers 
    int numbersDFA[MAX_STATES][MAX_ALPHABET] = {
        //0 1  2  3  4  5  6  7  8  9  .
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, -1}, // Estado 0
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1,  2}, // Estado 1
        {2, 2, 2, 2, 2, 2, 2, 2, 2, 2, -1}  // Estado 2
    };
    
    int finalStatesNumbers[] = {1, 2}; // final states
    char symbolsNumbers[] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '.'}; // DFA symbols
    DFA numbersAutomata;
    initDFA(&numbersAutomata, 3, 11, numbersDFA, finalStatesNumbers, symbolsNumbers);

    // define transition matrix for operators 
    int operatorsDFA[MAX_STATES][MAX_ALPHABET] = {
        //+  -  *  /  %  &  <  >  =  !  
        { 1, 1, 2, 2, 2, 3, 4, 4, 4, 4}, // Estado 0
        { 2, 2,-1,-1,-1,-1,-1,-1,-1,-1}, // Estado 1
        {-1,-1,-1,-1,-1,-1,-1,-1,-1,-1}, // Estado 2
        {-1,-1,-1,-1,-1, 2,-1,-1,-1,-1}, // Estado 3
        {-1,-1,-1,-1,-1,-1,-1,-1, 4,-1}  // Estado 4
    };

    int finalStatesOperators[] = {1, 2, 4}; // final states
    char symbolsOperators[] = {'+', '-', '*', '/', '%', '&', '<', '>', '=', '!'}; // DFA symbols
    DFA operatorsAutomata;
    initDFA(&operatorsAutomata, 5, 10, operatorsDFA, finalStatesOperators, symbolsOperators);

    // define transition matrix for delimiters 
    int delimitersDFA[MAX_STATES][MAX_ALPHABET] = {
        // ( ) {  }  "  ;
        {1, 1, 1, 1, 1, 1}, // Estado 0
        {0, 0, 0, 0, 0, 0}  // Estado 1
    };

    int finalStatesDelimiters[] = {1}; // final states
    char symbolsDelimiters[] = {'(', ')', '{', '}', '"', ';'}; // DFA symbols
    DFA delimitersAutomata;
    initDFA(&delimitersAutomata, 2, 6, delimitersDFA, finalStatesDelimiters, symbolsDelimiters);

    // buffer to store the tokens
    char buffer[BUFFER_SIZE];
    int bufferIndex = 0;

    // read each token from source code separating by spaces
    for (int i = 0; source[i] != '\0'; i++) {
        char currentChar = source[i]; //read character

        // if a space is reached, process token
        if (isspace(currentChar)) {
            if (bufferIndex > 0) {
                buffer[bufferIndex] = '\0'; // Termina la cadena
                lexicalAnalyzerDFA(&keywordsAutomata, &identifiersAutomata, 
                &numbersAutomata, &operatorsAutomata, &delimitersAutomata, buffer); // Procesa el token
                bufferIndex = 0; // reset buffer index
            }
        // if space is not reached yet
        } else {
            // add character to token buffer
            if (bufferIndex < BUFFER_SIZE - 1) { // avoid overflow: aided chatGPT error handling condition
                buffer[bufferIndex++] = currentChar;
            }
        }
    }

    // process last token if it is not a space
    if (bufferIndex > 0) {
        buffer[bufferIndex] = '\0'; // end string
        lexicalAnalyzerDFA(&keywordsAutomata, &identifiersAutomata, 
        &numbersAutomata, &operatorsAutomata, &delimitersAutomata, buffer); // process the token
    }
}

int main(int argc, char *argv[]) { 
    // Open the source code file in read mode
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file %s\n", argv[1]);
        return 1;
    }

    // Get the size of the file
    fseek(file, 0, SEEK_END);
    long fileSize = ftell(file);
    rewind(file);

    // Allocate memory to store the contents of the file
    char *sourceCode = (char *)malloc(fileSize + 1); // +1 for null terminator
    if (sourceCode == NULL) {
        printf("Error: Memory allocation failed\n");
        fclose(file);
        return 1;
    }

    // Read the contents of the file into the buffer
    fread(sourceCode, 1, fileSize, file);
    sourceCode[fileSize] = '\0'; // Null-terminate the string

    // Close the file
    fclose(file);

    printf("\n\n\t\t NDFA implemantation: \n\n");
    lexicalAnalyzer(sourceCode);
    printf("\n\n\t\t DFA implemantation: \n\n");
    convertNFAtoDFA(sourceCode);
    free(sourceCode);

    return 0;
}