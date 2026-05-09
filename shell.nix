{ pkgs ? import <nixpkgs> {} }:

pkgs.mkShell {
  buildInputs = with pkgs; [
    clang
    ncurses
  ];

  shellHook = ''
    echo "Minesweeper-cli environtment loaded"
  '';
}
