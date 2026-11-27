#include "dump.h"

void GraphDump (Node* node)
{
    FILE* diff_dump = fopen ("diff_dump.txt", "w");
    fprintf (diff_dump, "digraph G{\nrankdir = TB;\n");
    fprintf (diff_dump, "node[fontsize = 14];\n");
    int ind = 0;
    GraphNodeDump (node, &ind, diff_dump);
    fprintf (diff_dump, "}");
    fclose (diff_dump);
    system ("dot -Tpng diff_dump.txt -o diff.png");

}

int GraphNodeDump (Node* node, int* index, FILE* diff_dump)
{
    int node_id = *index;
    char* color_data = GenerateColor (node);
    char* color_left_child = GenerateColor (node->left);
    char* color_right_child = GenerateColor (node->right);
    fprintf (diff_dump, "%d[shape = none, label =<"
                        "<table border = \"0\" cellborder = \"1\" cellspacing = \"0\">"
                        "<tr>"
                        "<td colspan=\"2\" bgcolor = \"%s\">",
                        node_id, color_data);
    switch (node->type)
    {
        case OP : fprintf (diff_dump, "data = \"%s\"</td>", TypeOperation (node->data.op)); break;
        case NUM : fprintf (diff_dump, "data = \"%g\"</td>", node->data.num); break;
        case VAR : fprintf (diff_dump, "data = \"%c\"</td>", node->data.var); break;
    }
    fprintf (diff_dump, "</tr>\n");

    if (node->left != NULL)
        fprintf (diff_dump,
        "<tr>"
        "<td bgcolor = \"%s\"> left_child: %p</td>"
        "<td bgcolor = \"%s\"> right_child: %p</td>"
        "</tr>",
        color_left_child, node->left, color_right_child, node->right);
    fprintf(diff_dump, "</table>>];\n");

    free(color_data);
    free(color_left_child);
    free(color_right_child);

    (*index)++;
    if (node->left)
    {
        int left_node_id = GraphNodeDump(node->left, index, diff_dump);
        fprintf (diff_dump, "%d->%d;\n", node_id, left_node_id);
    }
    if (node->right)
    {
        int right_node_id = GraphNodeDump(node->right, index, diff_dump);
        fprintf (diff_dump, "%d->%d;\n", node_id, right_node_id);
    }
    return node_id;
}

const char* TypeOperation (Operation op)
{
    switch (op)
    {
        case ADD    : return "+";
        case SUB    : return "-";
        case MUL    : return "*";
        case DIV    : return "/";
        case LOG    : return "log";
        case SIN    : return "sin";
        case COS    : return "cos";
        case TG     : return "tg";
        case CTG    : return "ctg";
        case SH     : return "sh";
        case CH     : return "ch";
        case DEG    : return "^";
        case TH     : return "th";
        case CTH    : return "cth";
        case ARCSIN : return "arcsin";
        case ARCCOS : return "arccos";
        case ARCTG  : return "arctg";
        case ARCCTG : return "arcctg";
    }
    return "0";
}

char* GenerateColor (Node* node)
{
    if (node == NULL)
        return strdup ("0 0 0");

    int ptr = (long long)node;
    srand(ptr);
    double h = (double)(rand () % 360) / 360;
    double s = 0.5;
    double v = 1;
    char *color = (char*)calloc(64, sizeof(char));
    sprintf (color, "%.3g %.3g %.3g", h, s, v);
    return color;
}

void LatexDump (Node* node)
{
    FILE* latex_dump = fopen ("latex_dump.tex", "w");
    fprintf (latex_dump,    "\\documentclass[12pt]{article}\n"
                            "\\usepackage[utf8]{inputenc}\n"
                            "\\usepackage[T2A]{fontenc}\n"
                            "\\usepackage[russian]{babel}\n"
                            "\\usepackage{amsmath}\n"
                            "\\usepackage{breqn}\n\n"
                            "\\begin{document}\n"
                            "\\begin{dmath*}\n");
    LatexNodeDump (node, latex_dump);

    fprintf (latex_dump, "\n\\end{dmath*}\n"
                         "\\end{document}\n");

    fclose (latex_dump);

}

#define _PRINT_INFIX(oper) fprintf (latex_dump, "(");\
                        LatexNodeDump (node->left, latex_dump);\
                        fprintf (latex_dump, oper);\
                        LatexNodeDump (node->right, latex_dump);\
                        fprintf (latex_dump, ")")
#define _PRINT_UN(oper1, oper2) fprintf (latex_dump, oper1);\
                        LatexNodeDump (node->left, latex_dump);\
                        fprintf (latex_dump, oper2);\
                        break
#define _TEX(val) fprintf (latex_dump, val)
#define _DUMP_L LatexNodeDump (node->left, latex_dump)
#define _DUMP_R LatexNodeDump (node->right, latex_dump)

void LatexNodeDump (Node* node, FILE* latex_dump)
{
    if (node == NULL)
        return;
    switch (node->type)
    {
        case NUM : fprintf (latex_dump, "%g", node->data.num); break;
        case VAR : fprintf (latex_dump, "%c", node->data.var); break;
        case OP  :
            switch (node->data.op)
            {
                case ADD    : _PRINT_INFIX(" + "); break;
                case SUB    : _PRINT_INFIX(" - "); break;
                case MUL    : _PRINT_INFIX(" \\cdot "); break;
                case DIV    : _TEX ("\\frac{");
                                _DUMP_L;
                                _TEX ("}{");
                                _DUMP_R;
                                _TEX ("}");
                                break;
                case LOG    : _TEX ("\\log_{");
                                _DUMP_R;
                                _TEX("}(");
                                _DUMP_L;
                                _TEX(")");
                                break;
                case DEG    : _TEX ("{");
                                _DUMP_L;
                                _TEX ("}^{");
                                _DUMP_R;
                                _TEX ("}");
                                break;

                case SIN    : _PRINT_UN("\\sin\\left(", "\\right)");
                case COS    : _PRINT_UN("\\cos\\left(", "\\right)");
                case TG     :_PRINT_UN("\\tan\\left(", "\\right)");
                case CTG    : _PRINT_UN("\\cot\\left(", "\\right)");
                case SH     : _PRINT_UN("\\sinh\\left(", "\\right)");
                case CH     : _PRINT_UN("\\cosh\\left(", "\\right)");
                case TH     : _PRINT_UN("\\tanh\\left(", "\\right)");
                case CTH    : _PRINT_UN("\\coth\\left(", "\\right)");
                case ARCSIN : _PRINT_UN("\\arcsin\\left(", "\\right)");
                case ARCCOS : _PRINT_UN("\\arccos\\left(", "\\right)");
                case ARCTG  : _PRINT_UN("\\arctan\\left(", "\\right)");
                case ARCCTG : _PRINT_UN("\\operatorname{arccot}\\left(", "\\right)");
            }
    }
}
