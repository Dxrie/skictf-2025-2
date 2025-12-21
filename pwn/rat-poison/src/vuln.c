#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_INDEX 10
#define MAX_INPUT 1024

typedef struct {
  char *title;
  size_t size;
} Book;

Book *books[MAX_INDEX + 1];

void init() {
  setbuf(stdin, NULL);
  setbuf(stdout, NULL);
  setbuf(stderr, NULL);
  alarm(1000);

  for (int i = 0; i <= MAX_INDEX; ++i)
    books[i] = NULL;
}

void read_line(char *buf, size_t n) {
  ssize_t r = read(0, buf, n);
  if (r <= 0) {
    puts("read error");
    exit(0);
  }

  if (buf[r - 1] == '\n')
    buf[r - 1] = '\0';
  else
    buf[r] = '\0';
}

void printMenu() {
  puts("Hello, I'm Colin Edric Bu Hui's Librarian for SMK Kristen Immanuel 1");
  puts("Go ahead and make yourself at home!");
  puts("");
  puts("[=======Options=======]");
  puts("1. Add a book");
  puts("2. Delete a book");
  puts("3. View a book");
  puts("4. Edit a book");
  puts("5. Exit the library");
  puts("[=====================]");
  printf("> ");
}

int receiveInput() {
  int option;
  scanf("%d", &option);

  return option;
}

void addBook() {
  int bookIndex;
  int bookSize;

  printf("Book index (0-10): ");
  if (scanf("%d", &bookIndex) != 1) {
    puts("Bad input");
    return;
  }
  if (bookIndex > MAX_INDEX || bookIndex < 0) {
    puts("Index out of range");
    return;
  }
  if (books[bookIndex] != NULL) {
    puts("Slot already used");
    return;
  }

  printf("Book size: ");
  if (scanf("%d", &bookSize) != 1) {
    puts("Bad input");
    return;
  }
  if (bookSize <= 0 || bookSize >= 4096) {
    puts("Size exceeding limit");
    return;
  }

  Book *b = malloc(sizeof(Book));

  if (!b) {
    printf("Malloc failed, exiting...");
    exit(1);
  }

  b->size = (size_t)bookSize;
  b->title = malloc(b->size);

  if (!b->title) {
    printf("Malloc failed, exiting...");
    exit(1);
  }

  printf("Enter the book title: ");
  read_line(b->title, b->size);

  books[bookIndex] = b;
  puts("Book added");
}

void deleteBook() {
  int bookIndex;

  printf("Book index to delete (0-10): ");
  if (scanf("%d", &bookIndex) != 1) {
    puts("Bad input");
    return;
  }
  if (bookIndex < 0 || bookIndex > MAX_INDEX) {
    puts("Index out of range");
    return;
  }
  if (books[bookIndex] == NULL) {
    puts("No book exists on that index");
    return;
  }

  free(books[bookIndex]->title);
  printf("Book at index %d has been deleted\n", bookIndex);
}

void viewBook() {
  int bookIndex;

  printf("Book index to view (0-10): ");
  if (scanf("%d", &bookIndex) != 1) {
    puts("Bad input");
    return;
  }
  if (bookIndex < 0 || bookIndex > MAX_INDEX) {
    puts("Index out of range");
    return;
  }
  if (books[bookIndex] == NULL) {
    puts("No book exists on that index");
    return;
  }

  printf("Book title: ");
  puts(books[bookIndex]->title);
}

void editBook() {
  int bookIndex;

  printf("Book index to edit (0-10): ");
  if (scanf("%d", &bookIndex) != 1) {
    puts("Bad input");
    return;
  }
  if (bookIndex < 0 || bookIndex > MAX_INDEX) {
    puts("Index out of range");
    return;
  }
  if (books[bookIndex] == NULL) {
    puts("No book exists on that index");
    return;
  }

  printf("Enter the new book title: ");
  read_line(books[bookIndex]->title, books[bookIndex]->size);

  puts("Book edited");
}

int main() {
  init();

  while (1) {
    printMenu();

    int var = receiveInput();

    switch (var) {
    case 1:
      addBook();
      break;
    case 2:
      deleteBook();
      break;
    case 3:
      viewBook();
      break;
    case 4:
      editBook();
      break;
    case 5:
      printf("Ok, goodbye!");
      exit(0);
      break;
    default:
      printf("That option doesn't exist");
      break;
    }
  }

  return 0;
}
