#include "tree.h"

void GraphDump (Node* node);
int GraphNodeDump (Node* node, int* index, FILE* diff_dump);
const char* TypeOperation (Operation op);
char* GenerateColor (Node* node);
void LatexDump (Node* node);
void LatexNodeDump (Node* node, FILE* latex_dump);
