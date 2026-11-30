/* lexer written in Jison for the Dragon Book language */
/* translation of the by hand lexer in files lexer.js and tokens.js */

%{
// Keywords mapping
const keywords = new Map([
  ['if', 'IF'],
  ['else', 'ELSE'], 
  ['while', 'WHILE'],
  ['do', 'DO'],
  ['break', 'BREAK'],
  ['true', 'TRUE'],
  ['false', 'FALSE'],
  ['int', 'INT'],
  ['float', 'FLOAT'],
  ['char', 'CHAR'],
  ['bool', 'BOOL'],
  ['print', 'PRINT'],
]);
%}

%%

/* Whitespace and newlines */
\s+                                                         { /* skip whitespace */ }

/* Multi-line comments */
"/*"([^*]|\*+[^*/])*\*+"/"                                  { /* skip block comment */ }

/* Single-line comments */
"//"[^\n]*                                                  { /* skip line comment */ }

/* Real numbers (must come before integers) */
[0-9]+"."[0-9]+([eE][+-]?[0-9]+)?|[0-9]+[eE][+-]?[0-9]+     { return 'REAL'; }

/* Integer numbers */
[0-9]+                                                      { return 'NUM'; }

/* String literals (single-quoted and double-quoted) */
\'([^\'\\]|\\.)*\'|\"([^\"\\]|\\.)*\"                       { return 'STRING'; }

/* Identifiers and keywords */
[a-zA-Z_][a-zA-Z0-9_]*                                      {
                                                              const kw = keywords.get(yytext);
                                                              if (kw) return kw;
                                                              return 'ID';
                                                            }

/* Two-character operators */
"<="                                                        { return 'LE'; }
">="                                                        { return 'GE'; }
"=="                                                        { return 'EQ'; }
"!="                                                        { return 'NE'; }
"||"                                                        { return 'OR'; }
"&&"                                                        { return 'AND'; }

/* Single-character tokens */
"{"                                                         { return '{'; }
"}"                                                         { return '}'; }
"["                                                         { return '['; }
"]"                                                         { return ']'; }
"("                                                         { return '('; }
")"                                                         { return ')'; }
";"                                                         { return ';'; }
"="                                                         { return '='; }
"<"                                                         { return '<'; }
">"                                                         { return '>'; }
"+"                                                         { return '+'; }
"-"                                                         { return '-'; }
"*"                                                         { return '*'; }
"/"                                                         { return '/'; }
"!"                                                         { return '!'; }

/* End of file */
<<EOF>>                                                     { return 'EOF'; }

/* Catch-all for any other character */
.                                                           { 
                                                              const loc = (yylloc?.first_line) ? ` at line ${yylloc.first_line}, column ${yylloc.first_column}` : '';
                                                              throw new Error('Illegal character: ' + yytext + loc); 
                                                            }
