#pragma once
#include "bool_t.h"
#include "string_t.h"
typedef bool_t _bool;

/**** first design #include, #define VAR, #define FUNC() and #ifdef, #elif and #endif *****/
enum MacroType {
	define_t,
	include_t,
	line_t,
	undef_t,
	error_tt,
	pragma_t,
	defined_t,
	if_t,
	ifdef_t,
	ifndef_t,
	elif_t,
	else_t,
	endif_t,
	COMPILER_DATA,
	UNDEFINED,
	MAX_TYPE
};

struct Define_var_map
{
	int lineno;
	int def_pos;
	int end_scope_lineno;
	string_t Def_str;
	string_t Rep_str;
} Defvar[2048];

struct Define_fun_map
{
	int Def_fun_pos;
	int end_scope_lineno;
	string_t Def_fun_str;
	int args_len;
	string_t args_def[64];
	string_t args_caller[64];
	int def_args_end_pos;
	string_t body;
} Deffunc[1024];

struct Include_map
{
	string_t filename;
	int line_number;
	//  string_t filecontent;
}IncMap[1024];

struct single_if_def_map
{
	bool_t isFilled;
	MacroType macro_type;
	int scope_no;  // x coordinate of hash if/ifdef
	int branch_no; // y coordinate of hash if/ifdef
	int start_char_pos;
	int end_char_pos;
	string_t body;
	//int if_line_no;
	//int endif_line_no;
	int calculated_expr; // stores the macro true false evaluated by expr or if already defined, should be updated by lexer
	//string_t hash_elifs_var[64];
};

struct Entire_If_def_block_map
{
	struct single_if_def_map single_block[256][256];
	int max_scope_no;
	int max_branch_no;
	string_t OnlyLeftOverbodyForTrueCond; // should be used after evaluation only
	int Ifblock_start_pos; // parser will store the entire #if... #endif block inside tape
	int Ifblock_end_pos;
} IfBlockAnalyzer[512];

struct Lex_Macro_data
{
	int line_no;
	MacroType type;
	string_t macro_str_data;
	int def_var_map_index;
	int def_func_map_index;
	int def_include_map_index;
	int if_map_index;
}MacroLexAnalyzer[2048];

struct Lex_Non_macro_data
{

	int line_no;
	//string_t* non_macro_dat;
}CompilerData[20192];

int SetGetIndex_hash_def_var(int index, bool_t SetOrGet);
int insert_hash_defination_var(int lineno, int pos, string_t Def, string_t Rep);
int search_hash_defination_var(string_t Def);
void delete_hash_defination_var_by_index(int index);
bool_t update_hash_defination_end_scope(string_t Def, int end_scope_lineno);
int SetGetIndex_hash_def_func(int index, _bool SetOrGet);
int insert_hash_defination_func_data(int def_func_pos, string_t DefFun, int args_len, string_t* args, int args_end_pos, string_t func_body);
int search_hash_defination_func(string_t func_name);
int SetGetIndex_include_content(int index, _bool SetOrGet);
void insert_hash_include_content(string_t filename, int line_number);