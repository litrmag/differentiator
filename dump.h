#include "tree.h"

void DiffDump (Node* node);
int NodeDump (Node* node, int* index, FILE* diff_dump);
const char* TypeOperation (Operation op);
char* GenerateColor (Node* node);
