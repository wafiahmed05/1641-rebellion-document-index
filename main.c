#include <ctype.h>  //for isalnum
#include <stdio.h>
#include <stdlib.h>
#include <string.h>  //for strcpy and strcmp

#define MAX_STRING_SIZE 200  // max length of a string
#define ARRAY_SIZE 99991     // best be prime
#define NAME_PROMPT \
  "Enter term to get frequency or type \"quit\" to escape\n>>> "  // you can use
                                                                  // this string
                                                                  // as your
                                                                  // invitation
                                                                  // to the user
#define NEW_LINE_PROMPT \
  ">>> "  // you can use this string as your invitation to the user where the
          // user should input the name

typedef struct Person {
  char person_id[MAX_STRING_SIZE];
  char deposition_id[MAX_STRING_SIZE];
  char surname[MAX_STRING_SIZE];
  char forename[MAX_STRING_SIZE];
  char age[MAX_STRING_SIZE];
  char person_type[MAX_STRING_SIZE];
  char gender[MAX_STRING_SIZE];
  char nationality[MAX_STRING_SIZE];
  char religion[MAX_STRING_SIZE];
  char occupation[MAX_STRING_SIZE];
} Person;

typedef struct PersonNode {
  Person* person;           // pointer to the person structure
  struct PersonNode* next;  // pointer to the next node in the linked list
} PersonNode;

typedef struct Element {
  char key[MAX_STRING_SIZE];
  PersonNode* head;
} Element;

Element* hashTable[ARRAY_SIZE];
int collisions = 0;
int num_terms = 0;

int hash_1(char* s) {
  int hash = 0;
  while (*s) {
    hash = (hash + *s - 'A') % ARRAY_SIZE;
    s++;
  }
  return abs(hash);
}

int hash_3(char* s) {
  int hash = 0;
  while (*s) {
    hash = 1 + (hash + *s - 'A') % (ARRAY_SIZE - 1);
    s++;
  }
  return abs(hash);
}

Element* createNewElement(char* name) {
  Element* new_element = (struct Element*)malloc(sizeof(struct Element));
  strcpy(new_element->key, name);
  new_element->head = NULL;
  return new_element;
}

Element* search(char* name) {
  int k = 0;
  int hash = (hash_1(name) + k * hash_3(name)) % ARRAY_SIZE;
  while ((hashTable[hash]->key != NULL)) {
    if (strcmp(hashTable[hash]->key, name) == 0)
      return hashTable[hash];  // element was found
    // else keep going
    k++;
    hash =
        (hash_1(name) + k * hash_3(name)) % ARRAY_SIZE;  // double hash search
  }  // key is null
  return NULL;
}

void insert(char* name, Person* new_person) {  // inserts into hash index
  // element does not exist, create element and add it to the table
  int k = 0;
  int hash = (hash_1(name) + k * hash_3(name)) % ARRAY_SIZE;
  while (hashTable[hash] != NULL) {  // go to first empty index in table
    collisions++;
    k++;
    hash = (hash_1(name) + k * hash_3(name)) % ARRAY_SIZE;  // double hashing
    if (k >= ARRAY_SIZE) {  // hash table is full
      return;
    }
  }  // hash is now the first empty slot,
  Element* new_element = createNewElement(name);
  hashTable[hash] = new_element;
  PersonNode* new_node = (PersonNode*)malloc(sizeof(PersonNode));
  new_node->person = new_person;
  new_node->next = NULL;
  new_element->head = new_node;
  num_terms++;
}

// prints the number of occurences, or 0 if not in the file
void printNumberOfOccurences(char* name) {
  Element* search_element = search(name);
  if (search_element == NULL) {
    printf("Name not present \n");
  } else {
    printf("%-20s %-20s %-20s %-20s %-20s %-20s %-20s %-20s %-20s %-20s \n",
           "Person ID", "Deposition ID", "Surname", "Forename", "Age",
           "Person Type", "Gender", "Nationality", "Religion", "Occupation");
    PersonNode* current = search_element->head;
    while (current != NULL) {
      printf("%-20s %-20s %-20s %-20s %-20s %-20s %-20s %-20s %-20s %-20s \n",
             current->person->person_id, current->person->deposition_id,
             current->person->surname, current->person->forename,
             current->person->age, current->person->person_type,
             current->person->gender, current->person->nationality,
             current->person->religion, current->person->occupation);
      current = current->next;
    }
  }
}

// searches the name in the array, if it is there increment its count, if not,
// add it
void addToTableOrList(char* name, Person* new_person) {
  Element* search_element = search(name);
  if (search_element != NULL) {  // element already exists, add to linked list
    PersonNode* new_node = (PersonNode*)malloc(sizeof(PersonNode));
    new_node->person = new_person;
    new_node->next = search_element->head;
    search_element->head = new_node;
    return;
  }
  insert(name, new_person);
}

// adds next field to buffer
int next_field(FILE* csv, char* buffer, int max_len, int* is_quote) {
  for (int i = 0; i < max_len; i++) {  // used to iterate over buffer
    char c = fgetc(csv);
    if (feof(csv)) {
      return 0;
    }
    if (c == '"') {
      *is_quote = !*is_quote;
      c = fgetc(csv);  // move file pointer along one
      if (c == '"') {  // "" has been read in
        *is_quote = !*is_quote;
        return 3;
      }
    }
    if (c == ',' && !*is_quote)
      return 1;
    if (c == '\n')
      return 2;
    buffer[i] = c;
  }
}

//  Reads the contents of a file and adds them to the hash table - returns 1 if
//  file was successfully read and 0 if not.
int load_file(char* fname) {
  FILE* f;
  char buf[MAX_STRING_SIZE];
  int is_quote = 0;
  for (int n = 0; n <= MAX_STRING_SIZE; n++)  // initialising record
    buf[n] = '\0';
  // boiler plate code to ensure we can open the file
  f = fopen(fname, "r");
  if (!f) {
    printf("Unable to open %s\n", fname);
    return 0;
  }
  char c = fgetc(f);
  while (c != '\n')  // skip first line
    c = fgetc(f);
  int k = 0;
  int m = 0;
  int func_no = 10;
  while (func_no != 0) {  // EOF IS NOT REACHED
    func_no = next_field(f, buf, MAX_STRING_SIZE, &is_quote);
    if (func_no == 3) {
      buf[0] = ' ';
      buf[1] = '\0';
      c = fgetc(f);
    }
    switch (k) {
      case 0:  // person id
        Person* new_person = (struct Person*)malloc(sizeof(struct Person));
        strcpy(new_person->person_id, buf);
        break;
      case 1:  // deposition id
        strcpy(new_person->deposition_id, buf);
        break;
      case 2:  // surname
        strcpy(new_person->surname, buf);
        break;
      case 3:  // forename
        strcpy(new_person->forename, buf);
        break;
      case 4:  // age
        strcpy(new_person->age, buf);
        break;
      case 5:  // person type
        strcpy(new_person->person_type, buf);
        break;
      case 6:  // gender
        strcpy(new_person->gender, buf);
        break;
      case 7:  // nationality
        strcpy(new_person->nationality, buf);
        break;
      case 8:  // religion
        strcpy(new_person->religion, buf);
        break;
      case 9:  // occupation
        strcpy(new_person->occupation, buf);
        addToTableOrList(new_person->surname, new_person);
        break;
    }
    k = (k + 1) % 10;
    memset(buf, '\0', strlen(buf));  // clear buffer for next string
  }

  printf("\nFile %s loaded\n", fname);
  float load = (float)num_terms / (float)ARRAY_SIZE;
  printf(" Capacity: %i\n Num Terms: %i\n Collisions : %i\n Load: %.2f\n",
         ARRAY_SIZE, num_terms, collisions, load);
  fclose(f);
  return 1;
}

// remove all nodes at end of progrma
void deleteList(PersonNode** head) {
  PersonNode* current = *head; 
  PersonNode* next;
  while (current != NULL) {
    next = current->next;
    free(current->person);
    free(current);
    current = next;
  }
  *head = NULL;
}

// frees all the linked list nodes in hash table and 
// frees all elements in hash table 
void deleteHashTable(){
    for (int i = 0; i < ARRAY_SIZE; i++){
        if (hashTable[i] != NULL){
            deleteList(&(hashTable[i]->head));
            free(hashTable[i]);
            hashTable[i] = NULL;
        }
    }
}
int main(int argc, char* argv[]) {
  char name[MAX_STRING_SIZE];
  // *argv = "people.csv";
  load_file(argv[1]);
  printf(NAME_PROMPT);
  scanf(" %[^\n]", name);  // read in input from terminal

  // while user does not type quit, keep prompting for input and printing
  // occurences of given name
  while (strcmp(name, "quit") != 0) {
    printNumberOfOccurences(name);
    printf(NEW_LINE_PROMPT);
    scanf(" %[^\n]", name);
  }
  deleteHashTable();
  return 0;
}