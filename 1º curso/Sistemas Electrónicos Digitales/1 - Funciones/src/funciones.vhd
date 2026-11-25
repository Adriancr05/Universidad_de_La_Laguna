library IEEE;
use IEEE.STD_LOGIC_1164.ALL;

entity funciones is
    Port ( a  : in STD_LOGIC;
           b  : in STD_LOGIC;
           c  : in STD_LOGIC;
           d  : in STD_LOGIC;
           f1 : out STD_LOGIC;
           f2 : out STD_LOGIC);
end funciones;

architecture Behavioral of funciones is

begin

    f1 <= a or not c or (b and d);
    f2 <= (not a and b and not c) or
          (not a and b and d) or
          (not a and not b and c) or
          (not a and c and d) or
          (not a and not c and not d) or
          (a and b and c and not d) or
          (a and not b and not c and not d);

end Behavioral;