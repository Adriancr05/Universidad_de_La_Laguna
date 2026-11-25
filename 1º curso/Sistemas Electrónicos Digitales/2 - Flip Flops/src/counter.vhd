library IEEE;
use IEEE.STD_LOGIC_1164.ALL;

entity counter is
    Port ( clk   : in STD_LOGIC;
           reset : in STD_LOGIC;
           ce    : in STD_LOGIC;
           count : out STD_LOGIC_VECTOR (3 downto 0));
end counter;

architecture Behavioral of counter is

    component ffD_reset
        port (clk   : in std_logic;
              ce    : in std_logic;
              reset : in std_logic;
              d     : in std_logic;
              q     : out std_logic);
    end component;

    component ffT_reset
        port (clk   : in std_logic;
              ce    : in std_logic;
              reset : in std_logic;
              t     : in std_logic;
              q     : out std_logic);
    end component;

    component ffT_preset
        port (clk    : in std_logic;
              ce     : in std_logic;
              preset : in std_logic;
              t      : in std_logic;
              q      : out std_logic);
    end component;

    signal qa, qb, qc, qd: std_logic;
    signal ta, tb, tc, dd: std_logic;

begin

    unitA : ffT_reset
        port map (clk   => clk,
                  ce    => ce,
                  reset => reset,
                  t     => ta,
                  q     => qa);
    unitB : ffT_preset
        port map (clk    => clk,
                  ce     => ce,
                  preset => reset,
                  t      => tb,
                  q      => qb);
    unitC : ffT_preset
        port map (clk    => clk,
                  ce     => ce,
                  preset => reset,
                  t      => tc,
                  q      => qc);
    unitD : ffD_reset
        port map (clk   => clk,
                  ce    => ce,
                  reset => reset,
                  d     => dd,
                  q     => qd);

    ta <= qa or (qb and not qc and not qd) or (not qb and qc and not qd);
    tb <= qa or (qb and qc) or (qb and not qd) or (not qb and not qc and qd);
    tc <= qa or (not qb and qc);
    dd <= (not qa and not qb and not qd) or (qb and qc and qd) or (not qb and not qc and qd);

    count <= qa & qb & qc & qd;

end Behavioral;