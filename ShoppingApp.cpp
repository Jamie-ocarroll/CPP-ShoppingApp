#include <iostream>
#include <string>
#include <iomanip>
#include <fstream> //Jamie O'Carroll (file io)
// <limits> gives us numeric_limits, which we use to clear bad input.
// It lets us say "ignore as many characters as possible" in cin.ignore() //Nokutendaishe Vhenya
#include <limits> 
#include "CItem.h"

using namespace std;
//CItem itemList[5]; //before modifying array || Done by Daniel Allen
//int numItems = 0;

const int MAX_ITEMS = 25; // maximum number of items the list can hold (Part B) //Nokutendaishe Vhenya
CItem itemList[25]; // modified array for Part B || Done by Jamie O'Carroll
int numItems = 0; // how many items are actually in the list right now

//////////////////////////////////////
//// Callback Function Prototypes ////
/////  Done by Jamie O'Carroll///////
////////////////////////////////////



void DoInitializePriceList(void);        // Creates and initializes the item list
void DoDisplayFullPriceList(void);      // Displays all items currently in the list
void DoAddItemToList(void);            // Adds a new item to the list
void DoSetItemPrice(void);            // Sets the price of an item in the list
void DoSetItemDiscountRate(void);    // Sets the discount rate of an item in the list
void DoDisplayItem(void);           // Displays a specific item from the list
void DoOrderCost(void);            // Calculates the cost of an order
void DoTotalInvoice(void);        // Calculates the total invoice amount
void DoRemoveItemFromList(void); // Removes an item from the list
void DoQuit(void);              // Quits the application 
int ShowMenu(void);            // Lists the menu content || **Added by Daniel**
void Displayheader(void);     // Displays the header for the item list  || **Added by daniel**
bool SaveItemsToFile(void);  // Saves the item list to a file || **Added by daniel**)

///////////////////////
// Helper prototypes///
//Nokutendaishe Vhenya/
///////////////////////

int FindItemIndex(int code);                                        // finds an item by its code
int ReadInt(const string& prompt);                                 // reads a whole number safely
double ReadDouble(const string& prompt, double min, double max);  // reads a decimal in a range
bool AskYesNo(const string& prompt);                             // asks a y/n question
int ReadNewCode(void);                                          // reads a code that isn't used yet


int main()
{
	//////////////////////////////////
	// Part C - Password Protection //
	/// Done by Jamie O'Carroll //////
	//////////////////////////////////
	string password;
	int attempts = 0;

	cout << "|-------------------- Welcome to Shopping App!--------------------|\n\n" << endl;

	while (attempts < 3)
	{
		cout << "Enter Password: ";
		cin >> password;

		if (password == "GrandeAmericano!")
		{
			cout << "Password Correct!" << endl;
			break;
		}

		attempts++;
		cout << "Incorrect Password! " << (3 - attempts) << " attempts remaining." << endl;
	}

	if (attempts == 3)
	{
		cout << "Too many failed login attempts. Try Again Later." << endl;
		return 0;
	}

	int option;
	do
	{
		option = ShowMenu(); // Show menu and get user option

		if (option == 1)
		{
			DoInitializePriceList(); // Calls the function to initialize the price list
		}
		else if (option == 2)
		{
			DoDisplayFullPriceList(); // Calls the function to display the full price list
		}

		//////////////////////////////////
		////Done by Abimbola Odemuyiwa////
		/////////////////////////////////

		else if (option == 3)
		{
			DoAddItemToList();
		}
		else if (option == 4)
		{
			DoSetItemPrice();
		}
		else if (option == 5)
		{
			DoSetItemDiscountRate();
		}
		else if (option == 6)
		{
			DoDisplayItem();
		}
		// Option 7 - Calculate order cost
		else if (option == 7)
		{
			DoOrderCost();
		}
		// Option 8 - Calculate total invoice
		else if (option == 8)
		{
			DoTotalInvoice();
		}
		// Option 9 - Remove item from list
		else if (option == 9)
		{
			DoRemoveItemFromList();
		}
		else if (option == 0)
		{
			DoQuit(); // Calls the function to quit the application
		}
		else// Invalid option handling || By Daniel Allen
		{
			cout << "Invalid option. Please select a valid option from the menu.\n" << endl;
		}

	} while (option != 0);

	return 0;
}


//Daniel Allen
int ShowMenu(void) // Displays the menu and returns the user's choice
{
	int option;

	cout << "\t 1. Initialize Price List\n";
	cout << "\t 2. Display Full Price List\n";
	cout << "\t 3. Add Item to List\n";
	cout << "\t 4. Set Item Price\n";
	cout << "\t 5. Set Item Discount Rate\n";
	cout << "\t 6. Display Item\n";
	cout << "\t 7. Order Cost\n";
	cout << "\t 8. Total Invoice\n";
	cout << "\t 9. Remove Item from List\n";
	cout << "\t 0. Quit\n";
	cout << "\t\t Select an Option:\n";
	cin >> option;

	return option;
}

void DoInitializePriceList(void)
{
	///////////////////
   //Jamie O'Carroll// //Used Geeks for Geeks to help with file reading and writing
  ///////////////////	
	fstream file;
	file.open("items.txt", ios::in); // Open the file for reading

	if (!file) // Check if the file was opened successfully
	{
		cout << "Could not open items.txt." << endl; // Display an error message if the file could not be opened
		return;
	}

	file >> numItems; // Read the number of items from the file
	for (int i = 0; i < numItems; i++)
	{
		int code;
		double price;
		double discountRate;
		string description;
		file >> code >> description >> price >> discountRate; // Read the item details from the file
		itemList[i] = CItem(code, description, price, discountRate); // Create a new CItem object and add it to the itemList array
	}

	file.close();
	cout << "Price list loaded." << endl;
	SaveItemsToFile(); // Save the items to the file after loading them
}

void DoDisplayFullPriceList(void) //Dan Allen 
{
	if (numItems == 0) // Check if there are any items in the list
	{
		cout << "The item list is empty" << endl;
	}
	else
	{
		Displayheader(); // Display the header for the item list
		for (int i = 0; i < numItems; i++)
		{
			itemList[i].display();
		}
	}
}

// Option 3: adds one new item to the end of the list //Nokutendaishe Vhenya
void DoAddItemToList(void)
{
	// can't add anything if the array is already full
	if (numItems >= MAX_ITEMS)
	{
		cout << "The list is full (maximum " << MAX_ITEMS << " items)." << endl;
		return;
	}

	int code = ReadNewCode(); // valid, unique code

	string description;
	cout << "Enter description: ";
	getline(cin, description);

	// construct the item with just a code and description (the 'new item' constructor)
	CItem newItem(code, description);

	// the user enters zeros if the price or discount isn't known yet
	newItem.SetPrice(ReadDouble("Enter price (0 if not available): ", 0, 1000000));
	newItem.SetDiscountRate(ReadDouble("Enter discount rate (0 to 1, 0 if not available): ", 0, 1));

	// insert the new item at the next free space in the array
	itemList[numItems] = newItem;
	numItems++;
	cout << "Item added." << endl;
	SaveItemsToFile(); // Save the items to the file after adding a new item
}

// Option 4: changes the price of an item that is already in the list //Nokutendaishe Vhenya
void DoSetItemPrice(void)
{
	int code = ReadInt("Enter item code: ");
	int index = FindItemIndex(code); // position of the item, or -1 if not found

	// tell the user if there is no item with that code
	if (index == -1)
	{
		cout << "No item found with code " << code << "." << endl;
		return;
	}

	// update the price of the item we found
	itemList[index].SetPrice(ReadDouble("Enter new price: ", 0, 1000000));
	cout << "Price updated." << endl;
	SaveItemsToFile(); // Save the items to the file after updating the price
}

//////////////////////////////////
//// Done by Jamie O'Carroll /////
//////////////////////////////////

void DoSetItemDiscountRate(void)
{

	int code = ReadInt("Enter item code: "); // Ask the user for the item code
	int index = FindItemIndex(code); // Find the item's position in the array

	if (index == -1) // Check if the item exists
	{
		cout << "No item found with code " << code << "." << endl;
		return;
	}

	itemList[index].SetDiscountRate( // Prompt user for a new discount rate and update the item
		ReadDouble("Enter new discount rate (0 to 1): ", 0, 1)
	);

	cout << "Discount rate updated." << endl; // Confirm that the discount rate was updated
	SaveItemsToFile(); // Save the items to the file after updating the discount rate

}


void DoDisplayItem(void) //Dan Allen
{
	int code;
	cout << "Please enter item code: " << endl;
	cin >> code;
	for (int i = 0; i < numItems; i++)
	{
		if (itemList[i].HasCode(code))
		{
			Displayheader();
			itemList[i].display();
		}
	}

}

//Done by Abimbola//
// 
// Claculates the cost of an order.
// The user enters an item code and quantity.
// The function finds the item in the price list
// Applies any discount and displays the final cost

void DoOrderCost(void)
{
	int code;
	int quantity;

	//Ask the user which item they want to order
	cout << "Enter item code: ";
	cin >> code;

	//Find the position of the item in the array
	int index = FindItemIndex(code);

	//Check whether the item exists
	if (index == -1)
	{
		cout << "Item not found." << endl;
		return;
	}

	//Ask for quantity required
	cout << "Enter quantity: ";
	cin >> quantity;

	//Calculate total cost using discounted price
	double orderCost = itemList[index].GetDiscountedPrice() * quantity;

	//Display final cost
	cout << fixed << setprecision(2);
	cout << "Order Cost: " << orderCost << endl;
}

//////////////
//Calculates the total invoice amount.
//The user can enter multiple items and quantities.
// The cost of each item is added together to produce
// the final invoice total.
///////////////////////////////////

void DoTotalInvoice(void)
{
	// Stores running total of all purchases
	double totalInvoice = 0;

	// Allows user to keep adding products
	char choice = 'y';

	while (choice == 'y' || choice == 'Y')
	{
		int code;
		int quantity;

		// Ask user for item code
		cout << "Enter item code: ";
		cin >> code;

		// Search for item in array
		int index = FindItemIndex(code);

		// Verify item exists
		if (index == -1)
		{
			cout << "Item not found." << endl;
		}
		else
		{
			// Get quantity required
			cout << "Enter quantity: ";
			cin >> quantity;

			// Add item cost to invoice total
			totalInvoice += itemList[index].GetDiscountedPrice() * quantity;
		}

		// Ask whether another item should be added
		cout << "Add another item? (y/n):";
		cin >> choice;
	}

	// Display final invoice amount
	cout << fixed << setprecision(2);
	cout << "\nTotal Invoice Amount: " << totalInvoice << endl;
}

// Done by Abimbola Odemuyiwa - K00325224
//
// Removes an item from the price list.
// The user enters an item code and the item
// is deleted from the array if it exists.

void DoRemoveItemFromList(void)
{
	int code;

	// Ask user which item to remove
	cout << "Enter item code to remove: ";
	cin >> code;

	// Locate item in the array
	int index = FindItemIndex(code);

	// Check whether item exists
	if (index == -1)
	{
		cout << "Item not found." << endl;
		return;
	}

	// Shift remaining items left by one position
	for (int i = index; i < numItems - 1; i++)
	{
		itemList[i] = itemList[i + 1];
	}

	// Reduce number of items stored
	numItems--;

	// Inform user operation was successful
	cout << "Item removed successfully." << endl;
	SaveItemsToFile(); // Save the updated item list to the file
}

/////////////////////
// Done by Daniel ///
/////////////////////

// displays the header for the item list 
void Displayheader(void)
{
	cout << left << setw(8) << "Code" << setw(25) << "Description"
		<< right << setw(10) << "Price" << setw(13) << "Discount" << endl;
}

// Searches the list for an item with the given code.
// Returns its position in the array, or -1 if it isn't there. //Nokutendaishe Vhenya
int FindItemIndex(int code)
{
	// only check up to numItems, the rest of the array is empty
	for (int i = 0; i < numItems; i++) // Updated to use numItems
	{
		// HasCode is the CItem function that compares the codes
		if (itemList[i].HasCode(code))
		{
			return i; // found it, so stop and return the position
		}
	}
	return -1; // went through the whole list without finding it
}

// Asks the user for a whole number and keeps asking until they enter one.
// This stops the program going into an infinite loop if they type letters. //Nokutendaishe Vhenya
int ReadInt(const string& prompt)
{
	int value;
	cout << prompt;

	// cin >> value fails if the user types something that isn't a number
	while (!(cin >> value))
	{
		cin.clear(); // resets cin so it will accept input again after the error
		// throws away everything left on the line. numeric_limits<streamsize>::max()
		// (from <limits>) means "as many characters as possible" up to the newline
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
		cout << "Invalid input. " << prompt;
	}
	// remove the leftover newline so a later getline doesn't read an empty line
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	return value;
}

// Asks for a decimal number and keeps asking until it is between min and max.
// Used for prices and discount rates. //Nokutendaishe Vhenya
double ReadDouble(const string& prompt, double min, double max)
{
	double value;
	cout << prompt;

	// loop again if it isn't a number OR it's outside the allowed range
	while (!(cin >> value) || value < min || value > max)
	{
		cin.clear();                                          // reset cin after bad input
		cin.ignore(numeric_limits<streamsize>::max(), '\n');  // clear the rest of the line
		cout << "Invalid input (must be " << min << " to " << max << "). " << prompt;
	}
	cin.ignore(numeric_limits<streamsize>::max(), '\n');      // clear the leftover newline
	return value;
}

// Asks a yes/no question and keeps asking until the user enters y or n.
// Returns true for yes and false for no. //Nokutendaishe Vhenya
bool AskYesNo(const string& prompt)
{
	string answer;
	cout << prompt << " (y/n): ";
	getline(cin, answer);

	// accept upper or lower case, reject anything else
	while (answer != "y" && answer != "Y" && answer != "n" && answer != "N")
	{
		cout << "Please enter y or n: ";
		getline(cin, answer);
	}
	return answer == "y" || answer == "Y";
}

// Asks for an item code and makes sure it is positive and not already used.
// Every item needs a unique code so the search functions work properly. //Nokutendaishe Vhenya
int ReadNewCode(void)
{
	int code = ReadInt("Enter item code: ");

	// keep asking while the code is invalid or already in the list
	while (code <= 0 || FindItemIndex(code) != -1)
	{
		if (code <= 0)
		{
			cout << "Code must be a positive number." << endl;
		}
		else
		{
			cout << "That code already exists." << endl;
		}
		code = ReadInt("Enter item code: ");
	}
	return code;
}

void DoQuit(void)
{

	//**COMMENT FROM JAMIE**//
//My original save code inside DoQuit got replaced when Daniel moved the saving logic into its
//own SaveItemsToFile function. My code was just opening items.txt and writing over it directly,
//whereas his writes to a temp file first and then swaps it over to replace the original. Because his
//version keeps DoQuit cleaner and stops the main file from getting wiped if the program crashes
//halfway through saving, my original block wasn't needed anymore.


//fstream file; //Jamie O'Carroll
//file.open("items.txt", ios::out); // Open the file for writing

//if (!file) // Check if the file was opened successfully
//{
//	cout << "Could not save items.txt." << endl; // Display an error message if the file could not be opened
//	return;
//}

//file << numItems << endl; // Write the number of items to the file
//for (int i = 0; i < numItems; i++) // Write the item details to the file
//{
//	file << itemList[i].GetCode() << ' '
//		<< itemList[i].GetDescription() << ' ' 
//		<< itemList[i].GetPrice() << ' '
//		<< itemList[i].GetDiscountRate() << endl;
//}

//file.close(); // Close the file
	SaveItemsToFile(); // Call the function to save items to file
	cout << "Goodbye!" << endl;
}

//done by Daniel Allen to implement automatic saving of items to file when the application is closed.
// This function saves the current item list to a file named "items.txt".
// It first writes to a temporary file to avoid data loss in case of a crash, and then replaces the original file with the temporary one.
bool SaveItemsToFile(void)
{
	//Write to a temporary file first so a crash doesn't destroy the original file
	ofstream tempFile("temp_items.txt");
	if (!tempFile)
	{
		cout << "Could not create temporary file." << endl;
		return false;
	}

	tempFile << numItems << endl;
	for (int i = 0; i < numItems; i++)
	{
		tempFile << itemList[i].GetCode() << ' '
			<< itemList[i].GetDescription() << ' '
			<< itemList[i].GetPrice() << ' '
			<< itemList[i].GetDiscountRate() << endl;
	}

	tempFile.close();

	// Replace the original file with the temporary file
	if (remove("items.txt") != 0)
	{
		cout << "Could not remove original file." << endl;
		return false;
	}

	if (rename("temp_items.txt", "items.txt") != 0)
	{
		cout << "Could not rename temporary file." << endl;
		return false;
	}

	return true;
}