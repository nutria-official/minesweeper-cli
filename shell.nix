{ pkgs ? import <nixpkgs> {} }:

pkgs.mkShell {
  buildInputs = with pkgs; [
    clang
    ncurses
  ];

  shellHook = ''
    export LD_LIBRARY_PATH="${pkgs.raylib}/lib:$LD_LIBRARY_PATH"
    echo "Minesweeper-cli environtment loaded. Compile with ./run.c"
  '';
}
