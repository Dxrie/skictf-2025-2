#include <stdio.h>
#include <string.h>

void init() {
  setbuf(stdin, NULL);
  setbuf(stdout, NULL);
  setbuf(stderr, NULL);
}

void printBanner() {
  printf(".____    .__        .__  __  .__                        \n");
  printf("|    |   |__| _____ |__|/  |_|  |   ____   ______ ______\n");
  printf("|    |   |  |/     \\|  \\   __\\  | _/ __ \\ /  ___//  ___/\n");
  printf("|    |___|  |  Y Y  \\  ||  | |  |_\\  ___/ \\___ \\ \\___ \\ \n");
  printf("|_______ \\__|__|_|  /__||__| |____/\\___  >____  >____  >\n");
  printf("        \\/        \\/                   \\/     \\/     \\/ \n");
}

void promptForName() {
  char buffer[16];

  printf("What's your name? ");
  fgets(buffer, sizeof(buffer), stdin);

  printf("Name: ");
  printf(buffer);

  puts("This program is still under testing.");
  puts("Please report if you found any vulnerabilities and don't take "
       "advantage of it.");
}

void vuln() {
  char buffer[144];

  printf("What do you want me to say back? ");
  fgets(buffer, sizeof(buffer), stdin);

  printf(buffer);

  printf("One more? ");
  fgets(buffer, sizeof(buffer), stdin);

  printf(buffer);

  printf("Last one? ");
  fgets(buffer, sizeof(buffer), stdin);

  printf(buffer);
}

int main() {
  init();
  printBanner();
  promptForName();
  vuln();

  return 0;
}
