# C Systems Programming Midterm Prep: Files & `main` Arguments

This guide covers what to expect on the midterm and provides 9 practice exercises with beginner-friendly hints and terminal examples.

---

## What to Expect on the Midterm

Expect short, focused programs that combine **command-line arguments** (`argc`, `argv`) with **file handling**. Your course splits files into two distinct categories—make sure you don't mix up their functions:

| Feature | Text Files (`<stdio.h>`) | Binary Files — POSIX (`<unistd.h>`, `<fcntl.h>`, `<sys/stat.h>`) |
| :--- | :--- | :--- |
| **File Handle** | `FILE *fp;` | `int fd;` |
| **Open** | `fopen(name, "r")` / `"w"` / `"a"` | `open(name, O_RDONLY)` or `open(name, O_WRONLY \| O_CREAT \| O_TRUNC, S_IRUSR \| S_IWUSR)` |
| **Error Check** | `if (fp == NULL)` | `if (fd < 0)` |
| **Read** | `fscanf()`, `fgets()` | `read(fd, &var, sizeof(var))` |
| **Write** | `fprintf()`, `fputs()` | `write(fd, &var, sizeof(var))` |
| **Move Position** | `fseek()`, `ftell()`, `rewind()` | `lseek(fd, offset, SEEK_SET / SEEK_CUR / SEEK_END)` |
| **Close** | `fclose(fp);` | `close(fd);` |

### Quick Cheat Sheet for Beginners
* **`argc` and `argv`:**
  * `argc` is the **count** of arguments typed in the terminal (including `./a.out`).
  * `argv` is an array of **strings** (`char *`). `argv[0]` is `"./a.out"`, `argv[1]` is the first argument, `argv[2]` is the second, etc.
  * To get a **single character** from an argument, use `argv[i][0]`.
  * To convert an argument to an **integer**, use `atoi(argv[i])` (requires `#include <stdlib.h>`).
* **Always check for errors:** Check `argc` before using `argv[i]`, check if opening a file failed (print an error with `perror("Error")` or `fprintf(stderr, ...)`), and always close your files at the end.

---

## Part 1: Text Files + `main` Arguments

### Exercise 1: Word Filter
Write a program invoked as `./a.out <filename> <char>` that opens the text file in `argv[1]` and reads it word by word:
1. Print the total number of words whose length is **less than or equal to 4**.
2. Print the total number of words that contain the character passed in `argv[2][0]`.

**Hints:**
* Check `if (argc != 3)` first so the program doesn't crash if arguments are missing.
* Read words in a loop using `while (fscanf(fp, "%s", word) != EOF)`.
* Use `strlen(word)` (from `<string.h>`) to check the length.
* Use `strchr(word, target)` (from `<string.h>`) to check if `target` (`argv[2][0]`) is inside `word`—it returns `NULL` if the character is not found.

**Example:**
Suppose `sample.txt` contains:
```text
cat dog apple tree car banana
```
Terminal run & output:
```bash
$ ./a.out sample.txt a
Words with length <= 4: 4
Words containing 'a': 4
```
*(Words <= 4: `cat`, `dog`, `tree`, `car`. Words with `'a'`: `cat`, `apple`, `car`, `banana`.)*

---

### Exercise 2: Mini-Grep with Line Numbers & Output File
Write a program invoked as `./a.out <input_file> <output_file> <keyword>` that reads `<input_file>` line by line:
* For every line containing `<keyword>`, write that line to `<output_file>` prefixed with its line number (e.g., `Line 3: ...`).
* At the end, print to `stdout` how many matching lines were found.

**Hints:**
* Open `argv[1]` with `"r"` and `argv[2]` with `"w"`.
* Read line by line using `while (fgets(buf, sizeof(buf), in) != NULL)`. Keep a `line_num` counter starting at `1` that increments on every loop iteration.
* Use `strstr(buf, argv[3]) != NULL` to check if the keyword appears anywhere in the line.
* Note: `fgets()` keeps the `\n` at the end of the line, so you don't need an extra `\n` in `fprintf(out, "Line %d: %s", line_num, buf);`.

**Example:**
Suppose `notes.txt` contains:
```text
Hello world
C programming is fun
Files in C are useful
Goodbye
```
Terminal run & output:
```bash
$ ./a.out notes.txt matches.txt C
Found 2 matching lines.
$ cat matches.txt
Line 2: C programming is fun
Line 3: Files in C are useful
```

---

### Exercise 3: Multi-File Word Counter
Write a program invoked as `./a.out <file1> <file2> ... <fileN>` (accepting any number of filenames):
* Loop through `argv[1]` to `argv[argc - 1]`. If a file fails to open, print an error to `stderr` and skip it (do not exit the whole program).
* For each valid file, print its filename, its total number of words, and its longest word.

**Hints:**
* Check `if (argc < 2)` at the start.
* Use a `for (int i = 1; i < argc; i++)` loop. Inside it, if `fopen(argv[i], "r") == NULL`, print to `stderr` and use `continue;` to move to the next file.
* Remember to reset your word counter and `max_len = 0` for each new file, and call `fclose(fp)` before the loop moves to the next file!

**Example:**
Suppose `a.txt` has `hi hello` and `b.txt` has `one two three`.
Terminal run & output:
```bash
$ ./a.out a.txt missing.txt b.txt
File: a.txt | Words: 2 | Longest: hello
Error: could not open missing.txt
File: b.txt | Words: 3 | Longest: three
```

---

### Exercise 4: Rewind & Split Numbers
Given a text file containing an unknown number of integers, write a program `./a.out <input_file> <threshold>` that:
1. Reads through the file once to count how many integers are strictly greater than `atoi(argv[2])`.
2. Uses `rewind()` (or `fseek()`) to return to the start of the file, reads the integers again, and prints only the ones greater than the threshold along with their average.

**Hints:**
* Convert the threshold with `int limit = atoi(argv[2]);`.
* Read integers using `while (fscanf(fp, "%d", &num) != EOF)`.
* After the first loop ends, call `rewind(fp);` so the next `fscanf()` starts from the beginning of the file again.
* Watch out for division by zero when calculating the average (if `count == 0`, don't divide by `count`), and cast to `double` (e.g., `(double)sum / count`) so you don't lose the decimal part.

**Example:**
Suppose `nums.txt` contains:
```text
3 10 5 20 8
```
Terminal run & output:
```bash
$ ./a.out nums.txt 7
Count > 7: 3
Numbers: 10 20 8
Average: 12.67
```

---

## Part 2: Binary Files (POSIX) + `main` Arguments

### Exercise 5: Byte Inspector & File Size
Write a program invoked as `./a.out <binary_file> <char>` using `open()`, `read()`, `lseek()`, and `close()`:
1. Find and print the exact size of the file in bytes using `lseek(fd, 0, SEEK_END)` (don't forget to seek back to `0` afterward).
2. Read the file 1 byte at a time and count how many bytes match `argv[2][0]` and how many bytes are uppercase ASCII letters (`'A'` to `'Z'`).

**Hints:**
* Include `<unistd.h>` and `<fcntl.h>`.
* `off_t size = lseek(fd, 0, SEEK_END);` gives the file size in bytes. Print it with `%ld`.
* Immediately call `lseek(fd, 0, SEEK_SET);` before reading, otherwise you are stuck at the end of the file!
* Read 1 byte at a time into a `char c;` using `while ((n = read(fd, &c, 1)) > 0)`.
* Check uppercase with `if (c >= 'A' && c <= 'Z')`.

**Example:**
Suppose `test.bin` contains `Hello World!` (12 bytes):
```bash
$ ./a.out test.bin l
File size: 12 bytes
Occurrences of 'l': 3
Uppercase letters: 2
```

---

### Exercise 6: Binary Integer Writer & Reader
Write a program invoked as `./a.out <bin_file> <num1> <num2> ... <numN>` that:
1. Creates `<bin_file>` with `open()` using `O_RDWR | O_CREAT | O_TRUNC` and permissions `S_IRUSR | S_IWUSR`.
2. Converts each numeric argument (`argv[2]` to `argv[argc - 1]`) with `atoi()` and writes it as a raw `int` (`sizeof(int)` bytes) using `write()`.
3. Uses `lseek()` to jump back to the beginning, then reads the integers back one by one with `read()` and prints their sum and maximum value.

**Hints:**
* Include `<sys/stat.h>` for `S_IRUSR` and `S_IWUSR`.
* Writing an `int`:
  ```c
  int val = atoi(argv[i]);
  write(fd, &val, sizeof(int));
  ```
* After writing all numbers, call `lseek(fd, 0, SEEK_SET);`.
* Reading them back: `while (read(fd, &val, sizeof(int)) > 0)`.
* Initialize `max` to the **first** integer read (not `0`, in case all numbers are negative!).

**Example:**
```bash
$ ./a.out numbers.bin 10 -5 42 7
Sum: 54
Max: 42
```

---

### Exercise 7: Direct Jump with `lseek`
Using the binary file of integers you created in Exercise 6, write a program `./a.out <bin_file> <index>` that:
* Uses `lseek()` to jump directly to the `<index>`-th integer (0-based) without looping through the earlier ones.
* Reads and prints that integer.
* If the index is out of bounds, prints an error message to `stderr`.

**Hints:**
* Each `int` takes `sizeof(int)` bytes (usually 4 bytes). So the byte offset for `index` is `index * sizeof(int)`.
* Check if `index < 0` first.
* After calling `lseek(fd, index * sizeof(int), SEEK_SET);`, check the return value of `read(fd, &val, sizeof(int))`. If it returns `0` (or `< sizeof(int)`), the index was past the end of the file!

**Example:**
Using `numbers.bin` from Exercise 6 (`10, -5, 42, 7`):
```bash
$ ./a.out numbers.bin 2
Value at index 2: 42

$ ./a.out numbers.bin 10
Error: index 10 is out of bounds.
```

---

### Exercise 8: Filtered Mini-`cp`
Write a program `./a.out <src_file> <dst_file>` using POSIX calls that copies `<src_file>` into `<dst_file>` (created with permissions `0644` using the `S_I...` flags), but:
* Copies 1 byte at a time, skipping any byte equal to `' '` (space) or `'\n'`.
* Prints how many bytes were read in total vs. how many bytes were actually written.

**Hints:**
* Permissions `0644` means owner read/write, group read, others read: `S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH`.
* Inside your `while (read(src_fd, &c, 1) > 0)` loop, increment `total_read++`.
* Only call `write(dst_fd, &c, 1)` and increment `total_written++` if `c != ' ' && c != '\n'`.

**Example:**
Suppose `in.txt` contains `a b\nc d\n` (8 bytes):
```bash
$ ./a.out in.txt out.txt
Total bytes read: 8
Total bytes written: 4
$ cat out.txt
abcd
```

---

## Part 3: Bonus — Structs + Binary Files

### Exercise 9: Binary Student Records
Define a `typedef struct` for a `Student` with `int am;`, `char name[30];`, and `float grade;`. Write a program `./a.out <bin_file> <N>` that:
1. Reads `N` students from `stdin` and writes each `Student` struct directly to `<bin_file>` using `write(fd, &s, sizeof(Student))`.
2. Seeks back to the start, reads them back one struct at a time, and prints only the students with `grade >= 5.0`.

**Hints:**
* Notice how clean binary files make structs: you don't need to write each field separately—`write(fd, &s, sizeof(Student))` saves the entire struct in one call!
* Read each student from the keyboard with `scanf("%d %29s %f", &s.am, s.name, &s.grade);`.
* Remember to `lseek(fd, 0, SEEK_SET);` before reading them back with `while (read(fd, &s, sizeof(Student)) > 0)`.

**Example:**
```bash
$ ./a.out students.bin 3
101 Nikos 8.5
102 Maria 4.0
103 Kostas 6.5

Passing students:
AM: 101 | Name: Nikos | Grade: 8.50
AM: 103 | Name: Kostas | Grade: 6.50
```

---

## Παλιά Θέματα Προόδων (2022–2025)

> **Τι πέφτει στάνταρ:** Όλες οι χρονιές εστιάζουν σε **δυαδικά αρχεία (POSIX)** με `open()`, `read()`, `write()`, `lseek()`, `close()` και ορίσματα από τη `main(int argc, char *argv[])`, δουλεύοντας σε επίπεδο **1 byte** (`unsigned char`).

---

### Θέμα 2022 — Αντιγραφή & Μέτρηση Byte
Πρόγραμμα με ορίσματα από το τερματικό: `./a.out <input_bin> <output_bin>`

* **α)** Να διαβάζει το byte από την **5η θέση** του αρχείου εισόδου και να το γράφει στο δυαδικό αρχείο εξόδου.
* **β)** Να βρίσκει **πόσες φορές εμφανίζεται** αυτό το byte σε ολόκληρο το αρχείο εισόδου και να τυπώνει το πλήθος στην οθόνη.

**Τι χρειάζεσαι:**
* `open(argv[1], O_RDONLY)` και `open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR)`
* `lseek(fd_in, 4, SEEK_SET)` (για την 5η θέση σε 0-based αρίθμηση) και `read(fd_in, &target, 1)`
* `write(fd_out, &target, 1)`
* Επαναφορά στην αρχή με `lseek(fd_in, 0, SEEK_SET)` και βρόχο `while (read(fd_in, &b, 1) > 0)` για τη μέτρηση.

---

### Θέμα 2023 — Τροποποίηση Byte, Μέγεθος Αρχείου & Αναζήτηση
Δυαδικό αρχείο με ορίσματα από τη `main`:

* **α)** Άνοιγμα δυαδικού αρχείου, μετακίνηση σε συγκεκριμένη θέση (π.χ. **24ο byte**) με `lseek()` και ανάγνωση ή **τροποποίηση (αντικατάσταση)** του byte εκείνου.
* **β)** Υπολογισμός του συνολικού **μεγέθους του αρχείου σε bytes**.
* **γ)** Αναζήτηση συγκεκριμένων λέξεων / ακολουθιών χαρακτήρων μέσα σε δυαδικό αρχείο.

**Τι χρειάζεσαι:**
* Για αλλαγή byte μέσα σε υπάρχον αρχείο: άνοιγμα με **`O_RDWR`** (όχι `O_TRUNC`!) και `lseek(fd, offset, SEEK_SET)` πριν το `write()`.
* Για το μέγεθος σε bytes: `off_t size = lseek(fd, 0, SEEK_END);` (και μετά `lseek(fd, 0, SEEK_SET)` αν συνεχίζεις να διαβάζεις).
* Για αναζήτηση λέξης σε δυαδικό: διάβασμα σε buffer ή σύγκριση byte-προς-byte / `memcmp()` (προσοχή: η `strstr()` σταματάει στο πρώτο `'\0'` byte, που είναι πολύ συχνό στα δυαδικά αρχεία).

---

### Θέμα 2024 — Μέγιστο & $n$-οστό Byte
Δυαδικό αρχείο με ορίσματα από τη `main` (π.χ. `./a.out <bin_file> <n>`):

* **α)** Να βρίσκει το **μέγιστο byte** του αρχείου και να το τυπώνει.
* **β)** Να βρίσκει το **$n$-οστό byte** του αρχείου και να το τυπώνει.

**Τι χρειάζεσαι:**
* Χρησιμοποίησε **`unsigned char`** (τιμές `0–255`) αντί για απλό `char` (`-128` έως `127`), ώστε bytes με τιμή > 127 να μην θεωρούνται αρνητικά στη σύγκριση `if (b > max)`.
* Για το $n$-οστό byte: `lseek(fd, n - 1, SEEK_SET)` (ή `n` αν η εκφώνηση μετράει από το 0) και `read(fd, &b, 1)`.
* Εκτύπωση με `printf("%u\n", b)` (δεκαδικό) ή `printf("0x%02X\n", b)` (δεκαεξαδικό).

---

### Θέμα 2025 — Ανάγνωση 2 Bytes & XOR Όλων των Bytes
Δυαδικό αρχείο με όρισμα από τη `main` (`./a.out <bin_file>`):

* **α)** Να διαβάζει **δύο bytes** από το αρχείο και να τα τυπώνει.
* **β)** Να υπολογίζει το **XOR (`^`) όλων των bytes** του αρχείου και να τυπώνει το αποτέλεσμα.

**Τι χρειάζεσαι:**
* Ανάγνωση 2 bytes: `unsigned char pair[2]; read(fd, pair, 2);` (ή δύο διαδοχικές `read` του 1 byte).
* Πριν το XOR loop: **μην ξεχάσεις `lseek(fd, 0, SEEK_SET)`** αν τα 2 πρώτα bytes πρέπει να συμπεριληφθούν στο συνολικό XOR!
* Υπολογισμός XOR:



## Ασκήσεις Εξάσκησης σε Αρχεία Κειμένου (Τύπου Παλιών Θεμάτων)

> **Σημαντικό για την πρόοδο:** Επειδή ο έλεγχος γίνεται **αποκλειστικά με βάση την έξοδο (black-box testing)** και edge cases, δώστε βάση σε **κενά αρχεία**, **λάθος πλήθος ορισμάτων (`argc`)**, **ανύπαρκτα αρχεία**, **τιμές εκτός ορίων (`n`)** και **ακριβή μορφή εκτύπωσης**. Για αρχεία κειμένου, η `stdio.h` (`fopen`, `fscanf`, `fgets`, `fgetc`, `rewind`, `fprintf`) είναι πιο γρήγορη και ασφαλής από τις χαμηλού επιπέδου κλήσεις POSIX.

---

### Άσκηση Α (Τύπου 2022) — Λέξη-Στόχος & Συχνότητα Εμφάνισης
**Κλήση:** `./a.out <input.txt> <output.txt>`

* **α)** Να διαβάζει την **5η λέξη** του `<input.txt>` και να τη γράφει στο `<output.txt>`.
* **β)** Να επιστρέφει στην αρχή του αρχείου (`rewind(fp)`), να μετράει **πόσες φορές εμφανίζεται** ακριβώς αυτή η λέξη σε όλο το `<input.txt>` (με `strcmp`) και να τυπώνει το πλήθος στην οθόνη (`stdout`).

**Edge cases για έλεγχο:**
* Το αρχείο έχει λιγότερες από 5 λέξεις.
* Κενό αρχείο.
* Λείπει το `argv[2]`.

---

### Άσκηση Β (Τύπου 2023) — Αντικατάσταση Χαρακτήρα & Στατιστικά Αρχείου
**Κλήση:** `./a.out <input.txt> <output.txt> <old_char> <new_char>`

* **α)** Να διαβάζει το `<input.txt>` χαρακτήρα-προς-χαρακτήρα με `fgetc()` και να γράφει το αποτέλεσμα στο `<output.txt>`, αντικαθιστώντας κάθε εμφάνιση του `argv[3][0]` με το `argv[4][0]`.
* **β)** Να τυπώνει στην οθόνη (`stdout`) το συνολικό πλήθος των αντικαταστάσεων που έγιναν και το συνολικό πλήθος χαρακτήρων του αρχείου.

**Tip:** Αποθηκεύετε πάντα την επιστροφή της `fgetc()` σε **`int`** (π.χ. `int c = fgetc(fpr);`) και όχι σε `char`, ώστε να αναγνωρίζεται σωστά το `EOF`.

**Edge cases για έλεγχο:**
* Ο `<old_char>` δεν εμφανίζεται πουθενά (0 αντικαταστάσεις).
* Κενό αρχείο.
* Το `<input.txt>` δεν υπάρχει.

---

### Άσκηση Γ (Τύπου 2024) — Μέγιστος, Ελάχιστος & $n$-οστός Αριθμός
**Κλήση:** `./a.out <numbers.txt> <n>` *(όπου το `numbers.txt` περιέχει ακεραίους χωρισμένους με κενά ή αλλαγές γραμμής)*

* **α)** Να βρίσκει και να τυπώνει τον **μέγιστο** και τον **ελάχιστο** ακέραιο του αρχείου.
* **β)** Να βρίσκει και να τυπώνει τον **$n$-οστό ακέραιο** (με αρίθμηση από το 1) του αρχείου.

**Tip:** Αρχικοποιήστε τα `max` και `min` με τον **πρώτο αριθμό που διαβάζετε από το αρχείο** και **όχι με `0`**, αλλιώς το πρόγραμμα θα βγάλει λάθος αποτέλεσμα αν όλοι οι αριθμοί είναι αρνητικοί.

**Edge cases για έλεγχο:**
* Όλοι οι αριθμοί είναι αρνητικοί (π.χ. `-50 -12 -3`).
* `n <= 0` ή `n` μεγαλύτερο από το πλήθος των αριθμών.
* Κενό αρχείο.

---

### Άσκηση Δ (Τύπου 2025) — Πρώτες 2 Γραμμές & Αναζήτηση Λέξης-Κλειδιού
**Κλήση:** `./a.out <input.txt> <keyword>`

* **α)** Να διαβάζει και να τυπώνει τις **2 πρώτες γραμμές** του `<input.txt>` με χρήση `fgets()`.
* **β)** Να επιστρέφει στην αρχή του αρχείου (`rewind(fp)`), να μετράει πόσες γραμμές σε **ολόκληρο το αρχείο** περιέχουν το `<keyword>` (με χρήση `strstr()`) και να τυπώνει το πλήθος στην οθόνη (`stdout`).

**Edge cases για έλεγχο:**
* Το αρχείο έχει μόνο 1 γραμμή ή είναι κενό.
* Το `<keyword>` υπάρχει στην 1η γραμμή (ελέγχει αν έγινε σωστά το `rewind(fp)`).
* Το `<keyword>` δεν εμφανίζεται καμία φορά (πρέπει να τυπώσει `0`).

---

### Checklist πριν την Παράδοση (Black-Box Έλεγχος)
* **Compile με flags:** Πάντα `gcc -Wall -Wextra file.c` για να πιάνετε τυχόν λάθη τύπων ή αδήλωτες συναρτήσεις.
* **Έλεγχος `argc`:** Πάντα πριν ακουμπήσετε τα `argv[1]`, `argv[2]` κ.λπ.
* **Επαναφορά δείκτη:** `rewind(fp)` (για `FILE *`) ή `lseek(fd, 0, SEEK_SET)` (για file descriptors) πριν από κάθε νέο πέρασμα του αρχείου.
* **Κλείσιμο αρχείων:** `fclose(fp)` / `close(fd)` σε κάθε διαδρομή εξόδου.
  ```c
  unsigned char result = 0, b;
  while (read(fd, &b, 1) > 0) {
      result ^= b;
  }


  ## Ασκήσεις Εξάσκησης σε Αρχεία Κειμένου (Τύπου Παλιών Θεμάτων)

> **Σημαντικό για την πρόοδο:** Επειδή ο έλεγχος γίνεται **αποκλειστικά με βάση την έξοδο (black-box testing)** και edge cases, δώστε βάση σε **κενά αρχεία**, **λάθος πλήθος ορισμάτων (`argc`)**, **ανύπαρκτα αρχεία**, **τιμές εκτός ορίων (`n`)** και **ακριβή μορφή εκτύπωσης**. Για αρχεία κειμένου, η `stdio.h` (`fopen`, `fscanf`, `fgets`, `fgetc`, `rewind`, `fprintf`) είναι πιο γρήγορη και ασφαλής από τις χαμηλού επιπέδου κλήσεις POSIX.

---

### Άσκηση Α (Τύπου 2022) — Λέξη-Στόχος & Συχνότητα Εμφάνισης
**Κλήση:** `./a.out <input.txt> <output.txt>`

* **α)** Να διαβάζει την **5η λέξη** του `<input.txt>` και να τη γράφει στο `<output.txt>`.
* **β)** Να επιστρέφει στην αρχή του αρχείου (`rewind(fp)`), να μετράει **πόσες φορές εμφανίζεται** ακριβώς αυτή η λέξη σε όλο το `<input.txt>` (με `strcmp`) και να τυπώνει το πλήθος στην οθόνη (`stdout`).

**Edge cases για έλεγχο:**
* Το αρχείο έχει λιγότερες από 5 λέξεις.
* Κενό αρχείο.
* Λείπει το `argv[2]`.

---

### Άσκηση Β (Τύπου 2023) — Αντικατάσταση Χαρακτήρα & Στατιστικά Αρχείου
**Κλήση:** `./a.out <input.txt> <output.txt> <old_char> <new_char>`

* **α)** Να διαβάζει το `<input.txt>` χαρακτήρα-προς-χαρακτήρα με `fgetc()` και να γράφει το αποτέλεσμα στο `<output.txt>`, αντικαθιστώντας κάθε εμφάνιση του `argv[3][0]` με το `argv[4][0]`.
* **β)** Να τυπώνει στην οθόνη (`stdout`) το συνολικό πλήθος των αντικαταστάσεων που έγιναν και το συνολικό πλήθος χαρακτήρων του αρχείου.

**Tip:** Αποθηκεύετε πάντα την επιστροφή της `fgetc()` σε **`int`** (π.χ. `int c = fgetc(fpr);`) και όχι σε `char`, ώστε να αναγνωρίζεται σωστά το `EOF`.

**Edge cases για έλεγχο:**
* Ο `<old_char>` δεν εμφανίζεται πουθενά (0 αντικαταστάσεις).
* Κενό αρχείο.
* Το `<input.txt>` δεν υπάρχει.

---

### Άσκηση Γ (Τύπου 2024) — Μέγιστος, Ελάχιστος & $n$-οστός Αριθμός
**Κλήση:** `./a.out <numbers.txt> <n>` *(όπου το `numbers.txt` περιέχει ακεραίους χωρισμένους με κενά ή αλλαγές γραμμής)*

* **α)** Να βρίσκει και να τυπώνει τον **μέγιστο** και τον **ελάχιστο** ακέραιο του αρχείου.
* **β)** Να βρίσκει και να τυπώνει τον **$n$-οστό ακέραιο** (με αρίθμηση από το 1) του αρχείου.

**Tip:** Αρχικοποιήστε τα `max` και `min` με τον **πρώτο αριθμό που διαβάζετε από το αρχείο** και **όχι με `0`**, αλλιώς το πρόγραμμα θα βγάλει λάθος αποτέλεσμα αν όλοι οι αριθμοί είναι αρνητικοί.

**Edge cases για έλεγχο:**
* Όλοι οι αριθμοί είναι αρνητικοί (π.χ. `-50 -12 -3`).
* `n <= 0` ή `n` μεγαλύτερο από το πλήθος των αριθμών.
* Κενό αρχείο.

---

### Άσκηση Δ (Τύπου 2025) — Πρώτες 2 Γραμμές & Αναζήτηση Λέξης-Κλειδιού
**Κλήση:** `./a.out <input.txt> <keyword>`

* **α)** Να διαβάζει και να τυπώνει τις **2 πρώτες γραμμές** του `<input.txt>` με χρήση `fgets()`.
* **β)** Να επιστρέφει στην αρχή του αρχείου (`rewind(fp)`), να μετράει πόσες γραμμές σε **ολόκληρο το αρχείο** περιέχουν το `<keyword>` (με χρήση `strstr()`) και να τυπώνει το πλήθος στην οθόνη (`stdout`).

**Edge cases για έλεγχο:**
* Το αρχείο έχει μόνο 1 γραμμή ή είναι κενό.
* Το `<keyword>` υπάρχει στην 1η γραμμή (ελέγχει αν έγινε σωστά το `rewind(fp)`).
* Το `<keyword>` δεν εμφανίζεται καμία φορά (πρέπει να τυπώσει `0`).

---

### Checklist πριν την Παράδοση (Black-Box Έλεγχος)
* **Compile με flags:** Πάντα `gcc -Wall -Wextra file.c` για να πιάνετε τυχόν λάθη τύπων ή αδήλωτες συναρτήσεις.
* **Έλεγχος `argc`:** Πάντα πριν ακουμπήσετε τα `argv[1]`, `argv[2]` κ.λπ.
* **Επαναφορά δείκτη:** `rewind(fp)` (για `FILE *`) ή `lseek(fd, 0, SEEK_SET)` (για file descriptors) πριν από κάθε νέο πέρασμα του αρχείου.
* **Κλείσιμο αρχείων:** `fclose(fp)` / `close(fd)` σε κάθε διαδρομή εξόδου.