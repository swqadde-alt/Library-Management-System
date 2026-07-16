#include<stdio.h>
#include<string.h> // Required for strcpy

#define MAX 5

	// CALCULATE DAYS (Moved up so readingEstimator can access it)
	int calculateDays(int dailyPages, int pages, int daysCount){
		if(pages < 1) return daysCount;
		return calculateDays(dailyPages, pages - dailyPages, daysCount + 1);
	}

	// MAIN MENU
	void displayMenu(){
		printf("=============================================\n");
		printf("===      WELCOME TO OKUMUS LIBRARY        ===\n");
		printf("=============================================\n");
		printf("  [1] Add Book\n");
		printf("  [2] List Library\n");
		printf("  [3] Borrow Book\n");
		printf("  [4] Return Book\n");
		printf("  [5] Statistics\n");
		printf("  [6] Reading Time Estimator\n");
		printf("  [0] Exit\n");
		printf("=============================================\n");
		printf("Your selection: ");
		return;
	}
	
	// HELPER FUNCTION TO NAVIGATE BACK TO MENU
	void backToMenu() {
		int back = 0;
		do {
			printf("\n--> Press [1] to return to the main menu: ");
			scanf("%d", &back);
		} while(back != 1);
	}
	
	// ADD BOOK
	int addBook(int bookCount, char bookTitles[][50], char bookAuthors[][50], int bookPages[]){
		if(bookCount == MAX){
			printf("\n[!] The library is full! Cannot add more books.\n");
			return 0;
		}
		printf("\n>>> ADD BOOK PANEL <<<\n");
		printf("Enter book title: ");
		scanf("%s", bookTitles[bookCount]);
		printf("Enter author name: ");
		scanf("%s", bookAuthors[bookCount]);
		printf("Enter total pages: ");
		scanf("%d", &bookPages[bookCount]);
		
		if(bookPages[bookCount] < 1){
			printf("\n[Error] Page count cannot be zero or negative!\n");
			strcpy(bookTitles[bookCount], " "); 
			strcpy(bookAuthors[bookCount], " ");  
			bookPages[bookCount] = 0;
			return 0;
		}
		printf("\n[+] Book has been successfully added to the library.\n");
		return 1;
	}
	
	// LIST LIBRARY
	void listBooks(int bookCount, char bookTitles[][50], char bookAuthors[][50], int bookPages[], int borrowedStatus[]){
		if(bookCount == 0){
			printf("\n[-] There are currently no books in the library.\n");
			return;
		}
		printf("\n>>> CURRENT BOOK INVENTORY <<<\n");
		for(int n = 0; n < bookCount; n++){
			printf("-----------------------------------\n");
			printf(" ID      : %d\n", n + 1);
			printf(" Title   : %s\n", bookTitles[n]);
			printf(" Author  : %s\n", bookAuthors[n]);
			printf(" Pages   : %d\n", bookPages[n]);
			if(borrowedStatus[n] == 1) printf(" Status  : [BORROWED] \n"); 
			else{
				printf(" Status  : [AVAILABLE] \n");
			}
		}
		printf("-----------------------------------\n");
	}

	// BORROW BOOK
	void borrowBook(int bookCount, int borrowedStatus[]){
		if(bookCount == 0){
			printf("\n[-] The library is empty. No books available to borrow.\n");
			return;
		}
		 int bookId;
		 printf("\nEnter the ID of the book you want to borrow: ");
		 scanf("%d", &bookId);
		 if(bookId < 1 || bookId > bookCount){ 
		 	printf("\n[!] Invalid selection! Book ID does not exist.\n");
		 	return;
		 }
		 if(borrowedStatus[bookId - 1] == 0){
		 	borrowedStatus[bookId - 1] = 1;
		 	printf("\n[+] Book ID %d has been successfully borrowed.\n", bookId);
		 }else{
		 	printf("\n[!] This book is already borrowed!!!\n");
		 }
	}

	// RETURN BOOK
	void returnBook(int bookCount, int borrowedStatus[]){
		if(bookCount == 0){
			printf("\n[-] The library is empty. Cannot perform a return process.\n");
			return;
		}
		 int bookId;
		 printf("\nEnter the ID of the book you want to return: ");
		 scanf("%d", &bookId);
		 if(bookId < 1 || bookId > bookCount){ 
		 	printf("\n[!] Invalid selection! Book ID does not exist.\n");
		 	return;
		 }
		 if(borrowedStatus[bookId - 1] == 1){
		 	borrowedStatus[bookId - 1] = 0;
		 	printf("\n[+] Book ID %d has been successfully returned.\n", bookId);
		 }else{
		 	printf("\n[!] This book is already on the shelf, cannot be returned!!!\n");
		 }
	}	
	
	// STATISTICS
	void viewStatistics(int bookCount, int borrowedStatus[], int bookPages[], char bookTitles[][50]){
		int borrowedCount = 0;
		int availableCount = 0;
		int totalPages = 0;
		int averagePages = 0;
		int maxPages = 0;
		int maxIndex = 0;
		
		if(bookCount == 0){
			printf("\n[-] The library is empty. Statistics cannot be generated.\n");
			return;
		}
		for(int n = 0; n < bookCount; n++){
			if(borrowedStatus[n] == 1){
				borrowedCount++;
			}
			else{
				availableCount++;
			}
			totalPages += bookPages[n];
			if(bookPages[n] > maxPages){
				maxPages = bookPages[n];
				maxIndex = n;
			}
		}
		averagePages = totalPages / bookCount;
		printf("\n=========== LIBRARY STATISTICS ===========\n");
		printf(" Total Books                  : %d\n", bookCount);
		printf(" Borrowed Books               : %d\n", borrowedCount);
		printf(" Available Books on Shelf     : %d\n", availableCount);
		printf(" Total Pages in Library       : %d\n", totalPages);
		printf(" Average Page Count           : %d\n", averagePages);
		printf(" Longest Book                 : %s (%d Pages)\n", bookTitles[maxIndex], maxPages);
		printf("==========================================\n");
	}
	
	// READING TIME ESTIMATOR
	void readingEstimator(int bookCount, int bookPages[]){
		int dailyPages = 0;
		if(bookCount == 0){
			printf("\n[-] The library is empty. Estimation cannot be calculated.\n");
			return;
		}
		printf("\n>>> READING TIME ESTIMATOR <<<\n");
		printf("How many pages can you read per day?: ");
		scanf("%d", &dailyPages);
		if(dailyPages <= 0){
			printf("\n[!] Invalid page count entered.\n");
			return;
		}
		printf("\n--- Estimated Time to Finish Each Book ---\n");
		for(int n = 0; n < bookCount; n++){
			printf(" -> Book %d (%d Pages): Will take %d day(s) to read.\n", n + 1, bookPages[n], calculateDays(dailyPages, bookPages[n], 0));
		}
	}
	
int main(){
	int bookCount = 0;
	char bookTitles[MAX][50];
	char bookAuthors[MAX][50];
	int  bookPages[MAX];
	int  borrowedStatus[MAX] = {0};
	int selection = 0;
	
	do{
		displayMenu();
		scanf("%d", &selection);
	
		switch(selection){
			case 1:
				if(addBook(bookCount, bookTitles, bookAuthors, bookPages) == 1) bookCount++;
				backToMenu();
				break;
			case 2:
				listBooks(bookCount, bookTitles, bookAuthors, bookPages, borrowedStatus);
				backToMenu();
				break;
			case 3:
				listBooks(bookCount, bookTitles, bookAuthors, bookPages, borrowedStatus);
				borrowBook(bookCount, borrowedStatus);
				backToMenu();
				break;
			case 4:
				listBooks(bookCount, bookTitles, bookAuthors, bookPages, borrowedStatus);
				returnBook(bookCount, borrowedStatus);
				backToMenu();
				break;
			case 5:
				viewStatistics(bookCount, borrowedStatus, bookPages, bookTitles);
				backToMenu();
				break;
			case 6:
				readingEstimator(bookCount, bookPages);
				backToMenu();
				break;
			case 0:
				printf("\n=============================================\n");
				printf("  Exiting system... Goodbye! \n");
				printf("=============================================\n");
				break;
					
			default:
				printf("\n[!] Invalid Selection! Please try again.\n");
		}
		
	}while(selection != 0);	
	return 0;
}
