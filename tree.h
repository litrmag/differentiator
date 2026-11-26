enum TypeNode
{
    OP = 1,
    NUM = 2,
    VAR = 3
};

enum Operation
{
    ADD = 1,
    SUB = 2,
    MUL = 3,
    DIV = 4,
    LOG = 5,
    DEG = 6,
    SIN = 7,
    COS = 8,
    TG = 9,
    CTG = 10,
    SH = 11,
    CH = 12,
    TH = 13,
    CTH = 14,
    ARCSIN = 15,
    ARCCOS = 16,
    ARCTG = 17,
    ARCCTG = 18
};

union Data
{
    double num;
    Operation op;
    char var;
};

struct Node
{
    TypeNode type;
    Data data;
    Node* left;
    Node* right;
};
