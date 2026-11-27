#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "dump.c"

Node* NewNode (TypeNode type, Data data, Node* left, Node* right);
void DeleteTree (Node* node);

Node* Copy (const Node* node);
Node* Diff (const Node* node);

void AllReduction (Node* node);

void ConstantReduction (Node* node);
void MulByZeroOrOne (Node* node);
void AddZero (Node* node);
void DivByOne (Node* node);
void DegZeroOrOne (Node* node);

void LinkNode (Node* node, Node* node_left, Node* node_right);
double CalculateOperation (Operation op, double num_1, double num_2);
double Log (double x, double b);

#define _ADD(x, y) NewNode(OP, Data{.op = ADD},    (x), (y))
#define _SUB(x, y) NewNode(OP, Data{.op = SUB},    (x), (y))
#define _MUL(x, y) NewNode(OP, Data{.op = MUL},    (x), (y))
#define _DIV(x, y) NewNode(OP, Data{.op = DIV},    (x), (y))
#define _DEG(x, y) NewNode(OP, Data{.op = DEG},    (x), (y))
#define _LOG(x, y) NewNode(OP, Data{.op = LOG},    (x), (y))
#define _SIN(x)    NewNode(OP, Data{.op = SIN},    (x), (NULL))
#define _COS(x)    NewNode(OP, Data{.op = COS},    (x), (NULL))
#define _TG(x)     NewNode(OP, Data{.op = TG},     (x), (NULL))
#define _CTG(x)    NewNode(OP, Data{.op = CTG},    (x), (NULL))
#define _SH(x)     NewNode(OP, Data{.op = SH},     (x), (NULL))
#define _CH(x)     NewNode(OP, Data{.op = CH},     (x), (NULL))
#define _TH(x)     NewNode(OP, Data{.op = TH},     (x), (NULL))
#define _CTH(x)    NewNode(OP, Data{.op = CTH},    (x), (NULL))
#define _ARCSIN(x) NewNode(OP, Data{.op = ARCSIN}, (x), (NULL))
#define _ARCCOS(x) NewNode(OP, Data{.op = ARCCOS}, (x), (NULL))
#define _ARCTG(x)  NewNode(OP, Data{.op = ARCTG},  (x), (NULL))
#define _ARCCTG(x) NewNode(OP, Data{.op = ARCCTG}, (x), (NULL))



#define _VAR(x) NewNode(VAR, Data{.var = (x)}, NULL, NULL)
#define _NUM(x) NewNode(NUM, Data{.num = (x)}, NULL, NULL)
#define _EXP exp(1.0)
//TODO минус ноль в упрощении

int main ()
{
    Node* node = _DEG(_ADD(_VAR('x'), _DEG(_ADD(_DEG(_VAR('x'), _NUM(2)), _NUM(1)), _NUM(0.5))), _LOG(_ADD(_DEG(_VAR('x'), _NUM(2)), _NUM(1)), _NUM(_EXP)));
    Node* node_diff = Diff (node);
    AllReduction (node_diff);
    GraphDump (node_diff);
    LatexDump (node_diff);
}


Node* NewNode (TypeNode type, Data data, Node* left, Node* right)
{
    Node* node = (Node*)calloc(1, sizeof (Node));
    if (node == NULL)
    {
        printf ("Memory allocation error\n");
        exit (1);
    }
    node->type = type;
    node->data = data;
    node->left = left;
    node->right = right;

    return node;
}

void DeleteTree (Node* node)
{
    if(!node)
        return;
    DeleteTree (node->left);
    DeleteTree (node->right);
    free(node);
}

Node* Copy (const Node* node)
{
    if (node == NULL)
        return NULL;
    return NewNode (node->type, node->data, Copy (node->left), Copy (node->right));
}

Node* Diff (const Node* node)
{
    #define _DL Diff (node->left)
    #define _DR Diff (node->right)
    #define _CN Copy (node)
    #define _CL Copy(node->left)
    #define _CR Copy (node->right)

    switch (node->type)
    {
        case NUM :  return _NUM(0);
        case VAR :  return _NUM(1);
        case OP :   switch (node->data.op)
                    {
                        case ADD :  return _ADD (_DL, _DR);
                        case SUB : return _SUB (_DL, _DR);
                        case MUL :  return _ADD (_MUL(_DL, _CR), _MUL (_CL, _DR));
                        case DIV : return _DIV (_SUB(_MUL(_DL, _CR), _MUL(_CL, _DR)), _MUL(_CR, _CR));
                        case DEG : return _MUL(_CN, _ADD(_MUL(_DR, _LOG(_CL, _NUM(_EXP))), _MUL(_CR, _DIV(_DL, _CL))));
                        case LOG : return _DIV(_SUB(_MUL(_DIV(_DL, _CL), _LOG(_CR, _NUM(_EXP))), _MUL(_DIV(_DR, _CR), _LOG(_CL, _NUM(_EXP)))), _DEG(_LOG(_CR, _NUM(_EXP)), _NUM(2)));
                        case SIN : return _MUL(_DL, _COS(_CL));
                        case COS : return _MUL(_NUM(-1), _MUL(_DL, _SIN(_CL)));
                        case TG  : return _DIV(_DL, _DEG(_COS(_CL), _NUM(2)));
                        case CTG : return _DIV(_MUL(_NUM(-1), _DL), _DEG(_SIN(_CL), _NUM(2)));
                        case SH  : return _MUL(_DL, _CH(_CL));
                        case CH  : return _MUL(_DL, _SH(_CL));
                        case TH  : return _DIV(_DL, _DEG(_CH(_CL), _NUM(2)));
                        case CTH : return _DIV(_MUL(_NUM(-1), _DL), _DEG(_SH(_CL), _NUM(2)));
                        case ARCSIN : return _DIV(_DL, _DEG(_SUB(_NUM(1), _DEG(_CL, _NUM(2))), _NUM(0.5)));
                        case ARCCOS : return _DIV(_MUL(_NUM(-1), _DL), _DEG(_SUB(_NUM(1), _DEG(_CL, _NUM(2))), _NUM(0.5)));
                        case ARCTG : return _DIV(_DL, _ADD(_NUM(1), _DEG(_CL, _NUM(2))));
                        case ARCCTG : return _DIV(_MUL(_NUM(-1), _DL),  _ADD(_NUM(1), _DEG(_CL, _NUM(2))));
                    }
    }
    return NULL;

    #undef _DL
    #undef _DR
    #undef _CN
    #undef _CL
    #undef _CR
}

void AllReduction (Node* node)
{
    ConstantReduction (node);
    MulByZeroOrOne (node);
    AddZero (node);
    DivByOne (node);
    DegZeroOrOne (node);
}

void ConstantReduction (Node* node)
{
    if (node->type != OP)
        return;
    if (node->left != NULL)
        ConstantReduction (node->left);
    if (node->right != NULL)
        ConstantReduction (node->right);
    if (node->left != NULL && node->right != NULL && node->left->type == NUM && node->right->type == NUM)
    {
        double num_1 = node->left->data.num;
        double num_2 = node->right->data.num;
        Operation oper = node->data.op;
        DeleteTree (node->left);
        DeleteTree (node->right);
        node->type = NUM;
        node->data.num = CalculateOperation (oper, num_1, num_2);
        node->left = NULL;
        node->right = NULL;
    }
}

void MulByZeroOrOne (Node* node)
{
    if (node->type != OP)
        return;
    if (node->left != NULL)
        MulByZeroOrOne (node->left);
    if (node->right != NULL)
        MulByZeroOrOne (node->right);

    if (node->data.op != MUL) return;

    Node* node_left = NULL;
    Node* node_right = NULL;

    if (node->left->type == NUM && (node->left->data.num == 0 || node->left->data.num == 1))
    {
        node_left = node->left;
        node_right = node->right;

    } else if (node->right->type == NUM && (node->right->data.num == 0 || node->right->data.num == 1)) {
        node_left = node->right;
        node_right = node->left;
    }

    if (!(node_left != NULL && node_right != NULL)) return;

    if (node_left->data.num == 0)
    {
        DeleteTree (node->left);
        DeleteTree (node->right);
        node->type = NUM;
        node->data.num = 0;
        node->left = NULL;
        node->right = NULL;
    } else if (node_left->data.num == 1) {
        LinkNode (node, node_left, node_right);
    }
}

void AddZero (Node* node)
{
    if (node->type != OP)
        return;
    if (node->left != NULL)
        AddZero (node->left);
    if (node->right != NULL)
        AddZero (node->right);
    if (!(node->data.op == ADD || node->data.op == SUB)) return;

    Node* node_left = NULL;
    Node* node_right = NULL;

    if (node->left->type == NUM && node->left->data.num == 0)
    {
        node_left = node->left;
        node_right = node->right;

    } else if (node->right->type == NUM && node->right->data.num == 0) {
        node_left = node->right;
        node_right = node->left;
    }
    if (!(node_left != NULL && node_right != NULL))
        return;
    LinkNode (node, node_left, node_right);
}

void LinkNode (Node* node, Node* node_left, Node* node_right) //перекрепление вершины
{
    node->type = node_right->type;
    node->data = node_right->data;
    node->left = node_right->left;
    node->right = node_right->right;
    free (node_right);
    free (node_left);
}

void DivByOne (Node* node)
{
    if (node->type != OP)
        return;
    if (node->left != NULL)
        DivByOne (node->left);
    if (node->right != NULL)
        DivByOne (node->right);
    if (node->data.op != DIV) return;

    Node* node_left = NULL;
    Node* node_right = NULL;

    if (node->right->type == NUM && node->right->data.num == 1) {
        node_left = node->right;
        node_right = node->left;
    }
    if (!(node_left != NULL && node_right != NULL))
        return;
    LinkNode (node, node_left, node_right);
}

void DegZeroOrOne (Node* node)
{
    if (node->type != OP)
        return;
    if (node->left != NULL)
        DegZeroOrOne (node->left);
    if (node->right != NULL)
        DegZeroOrOne (node->right);

    if (node->data.op != DEG) return;

    Node* node_left = NULL;
    Node* node_right = NULL;

    if (node->right->type == NUM && (node->right->data.num == 0 || node->right->data.num == 1))
    {
        node_left = node->left;
        node_right = node->right;

    }

    if (!(node_left != NULL && node_right != NULL)) return;

    if (node_left->data.num == 0)
    {
        DeleteTree (node->left);
        DeleteTree (node->right);
        node->type = NUM;
        node->data.num = 1;
        node->left = NULL;
        node->right = NULL;
    } else if (node_left->data.num == 1) {
        LinkNode (node, node_left, node_right);
    }
}

double CalculateOperation (Operation op, double num_1, double num_2)
{
    switch (op)
    {
        case ADD : return num_1 + num_2;
        case SUB : return num_1 - num_2;
        case MUL : return num_1 * num_2;
        case DIV : return num_1 / num_2;
        case LOG : return Log (num_1, num_2);
        case DEG : return pow (num_1, num_2);

        case SIN : return sin (num_1); //TODO
        case COS : return cos (num_1);
        case TG : return tan (num_1);
        case CTG : return cos (num_1) / sin (num_1);
        case SH : return sinh (num_1);
        case CH : return cosh (num_1);
        case TH : return tanh (num_1);
        case CTH : return 1 / tanh (num_1);
        case ARCSIN : return asin (num_1);
        case ARCCOS : return acos (num_1);
        case ARCTG : return atan (num_1);
        case ARCCTG : return acos (0.0) - atan (num_1);

    }
    return 0;
}

double Log (double x, double b)
{
    return log(x) / log(b);
}
