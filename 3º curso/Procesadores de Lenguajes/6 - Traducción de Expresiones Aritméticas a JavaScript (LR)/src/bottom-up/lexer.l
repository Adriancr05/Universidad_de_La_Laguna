%{
%}

%%

\s+         { /* ignore whitespace */ }
[0-9]+      { return 'NUMBER';        }
"+"         { return '+';             }
"-"         { return '-';             }
"**"        { return 'POW';           }
"*"         { return '*';             }
"/"         { return '/';             }
"!"         { return 'FACT';          }
"↑"         { return 'POW';           }
"("         { return '(';             }
")"         { return ')';             }
<<EOF>>     { return 'EOF';           }
.           { return 'INVALID';       }

%%