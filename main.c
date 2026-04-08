#include <stdio.h>
#include <stdbool.h>

// Das Programm soll die folgenden Ziele erreichen:
// 1. Es soll den Projektnamen und den Pfad zum Projekt, sowie eine Notiz speichern können
// 2. Es soll zum Projekt wechseln können
// 3. Es muss Persistent sein, also Die Daten in einem eigenen Format spichern
// 4. Das Format für die Speicherung sieht wie gefolgt aus:// <name>|<pfad> z. B. ebs-master|/home/user/<user>/ebs
// Die | Pipe ist das Trennzeichen
// 5. Es soll Projekte aus der Liste entnehmen können

typedef struct Project {
	char *name;
	char *pfad;
} Project;

bool add_project(const Project *p) {
	return false;
} 

void print_help() {
	printf("Keine Argumente angegeben\nBitte einer der folgenden Funktion auswählen");
	printf("- add\n- delete\n- ls");


}

int main(int argc, char *argv[]) {
	if(argc <= 1) {
		print_help();
		return 1;
	}
	return 0;
}


