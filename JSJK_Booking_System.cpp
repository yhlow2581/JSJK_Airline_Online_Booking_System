//Instructions
//A. The group will need to use this template to work on the Assignment 2 (A2) with Struct
//B. Not allowed to change the overall structure of the template including remove any existing struct or 
//   remove any existing functions (each function represent each module); 
//   adding new funtions are allowed only if it is for decorations or input validation purposes;
//C. Need to fill in the codes including the parts indicated with numbers and its descriptions
//D. Extra decorations can be included without interfering the provided structure;
//E. You will need to define and use the parameters accordingly (including its datatype) as described below:
//   P1 = struct array B as describe in (B) below
//   P2 = number of registered user
//   P3 = struct array C as describe in (C) below
//   P4 = number of passenger(s)
//   P5 = struct E as describe in (E) below
//F. Assume that each user account can hold only one booking at a time with one or more passengers.
//G. Please rename the parameters properly instead of using A, B, C, ...., P1, P2, P3......
//   Else, marks will be deducted.
//H. The programme is designed with three sections and each section can be executed separately without affected 
//   by other sections except payment and invoice modules which require some information from booking module. 
//   The global struct "C flight" with default values (store the booking information) can be used in 
//   the payment module during program development.
//I. Comment out other sections if it is not related while working individually.
//J. At the end, COMPULSORY to combine all the sections together as a complete executable program before submission.
//K. TIPS: Make use of getline() and also cin.ignore/infile.ignore() 

//Only these libraries (or mentioned in the lecture slides or practical) are allowed to be defined and used
//Libraries such as #include <array>, #include <vector>, function enum, pointer (*) or others are not allowed
//Please refer to the A2.doc for further descriptions
//EXCEPTION: However, libraries for decoration purposes (e.g., #include <ctime>) are allowed.
#include <iostream>
#include <string>
#include <fstream>
#include <cctype>
#include <thread> //for decoration purpose
#include <chrono> //for decoration purpose

using std::cout;
using std::cin;
using std::string;
using std::getline;
using namespace std;

//Struct is required to store the value; 
//NOTE: 1) Rename each of the struct accordingly and, 2) list out the required members (as suggested) in the struct
//There are five structs:
//(A) To store: 
//    1) first name (string)
//    2) last name (string)
struct name
{
	string firstname;
	string lastname;
};

//(B) To store the details of the registration:
//    1) full name of the registered user (struct A)
//    2) mobile number (string)
//    3) email (string)
//    4) username (string)
//    5) password (string)
//**Full name can be struct-in-struct from struct A
struct registrate //registration
{
	name userfullname;
	string mobilenumber;
	string email;
	string username;
	string password;
};

//(C) To store the booking details of the passenger:
//    1) full name of the passenger (struct A)
//    2) depart flight from and to (int)
//    3) date of departure (string)
//    4) time of departure (int)
//    5) return flight from and to (int)
//    6) date of return (string)
//    7) time of return (int)
//**Full name can be struct-in-struct from struct A
struct bookingdetails
{
	name passengerfullname;
	int departflight;
	string datedeparture;
	int timedeparture;
	int returnflight;
	string datereturn;
	int timereturn;
};

//(D) To store the details of check-in passenger:
//    1) full name of the check-in passenger (struct A)
//    2) passport number (string)
//    3) full name of the contact person (struct A)
//    4) mobile number of the contact person (string)
//**Full name can be struct-in-struct from struct A
struct passengerdetails
{
	name checkinfullname;
	string passportnumber;
	name contactpersonname;
	string contactpersonno;
};

//(E) To store the payment and check-in details of the passenger:
//    1) total amount of all the flight tickets (double)
//    2) status of payment; show indication "paid" or "not pay" (string)
//    3) it is an struct array (assume size is 10); store all the necessary info of the passenger (struct D[10])
//    4) status of check-in; show indication "checked" or "not check" (string)
//**member no. 3 is check-in details from (D); 
struct paymentdetails
{
	double ticketsamount;
	string statusofpayment;
	passengerdetails checkinpassnger[10];
	string statusofcheckin;
};

//global definition to determine the size of the array in A2
#define SIZE 100 
//global definition with default value to store the current username
string currentUser = "lily";
//global struct with default value to store the flight details (it is useful for the payment and checkIn modules)
bookingdetails flight = { {"Lily Lee Li", "Ling"}, 7, "12/08/2025", 1, 8, "14/08/2025", 3 };
//global definition with default value to store the total number of tickets for the payment, readPaymentCheckIn, checkIn and printInvoice modules 
int noTickets = 3;

//1. Define the FUNCTION PROTOTYPE for all the listed functions
//NOTE: Remember to change B, C, E to their respective given name
void menu();
void FlightSchedule();
void registration();
void readUser(registrate[], int&);
int login(registrate[], int);
void performBooking(int&);
void readBooking(bookingdetails[], int&);
void editBooking(bookingdetails[], int);
void payment(bookingdetails[]);
void readPaymentCheckIn(paymentdetails&);
void checkIn(paymentdetails&);
void printInvoice(bookingdetails[], paymentdetails);
void printWelcomeArt();
void typeWelcome(const string&, int);
void printThankYou();
void typeThankYou(const string&, int);

int main()
{
	int registereduser;
	registrate registered;
	registrate user[SIZE];
	string username;
	int choice;
	int contRL = 0;

	//2. Define and initialise all the necessary variables
	//--------------------- Start of Section 1 --------------------------------
	//3. User Module to handle new registration and login

	int passengernumber = 0;
	bookingdetails booking;
	bookingdetails book[SIZE];
	paymentdetails paymentd;

	int select = 0;
	int cont = 1;

	printWelcomeArt();
	string welcomeText = " ~ Journey Safely, Just Know JSJK AirLine ~ ";
	typeWelcome(welcomeText, 100);
	cout << "          Press 'Enter' to continue         ";
	cin.get();
	system("cls");


	do {
		//To ask whether user want to register or login
		cout << " ~ Welcome to JSJK AirLine! We are ready to serve you. ~ " << endl;
		cout << "Please enter your selection: " << endl;
		cout << "****************************" << endl;
		cout << "* 1. Register New User     *" << endl;
		cout << "* 2. Login                 *" << endl;
		cout << "* 3. Quit                  *" << endl;
		cout << "****************************" << endl;
		cout << "-------------------------------------------------------------------------------------------------------------------" << endl;
		cout << "Choice: ";
		cin >> choice;
		cout << endl;
		cin.ignore();

		if (choice == 1)
		{
			//Function call registration to register new user
			registration();
			cout << "Do you want to continue register/login? (1-yes, 2-no): ";
			cin >> contRL;
			if (contRL == 2)
				return 0;
			system("pause");
		}
		else if (choice == 2)
		{
			//Function call readUserDetails to read the users' details from "user.txt"
			readUser(user, registereduser);

			//Function call login to return a value for the if...else statement to handle possible conditions:
			//1. if username and password are correct
			//2. if username is correct but password is not correct
			//3. if username is not correct but password is correct
			//4. if username and password are not correct
			//Prompt back to the login menu again if meet with condition 2, 3 and 4
			contRL = login(user, registereduser);
			username = currentUser;

			if (contRL == 1)
			{
				cout << "Do you want to continue register/login? (1-yes, 2-no): ";
				cin >> contRL;

				if (contRL == 2)
					return 0;
			}
			else if (contRL == 2)
				return 0;
		}
		else
		{
			printThankYou();
			cout << "Thank you for selecting JSJK AirLine! " << endl;
			cout << "-------------------------------------------------------------------------------------------------------------------" << endl;
			return 0;
		}

		//"cls" stand for clear screen which refreshes the screen, placing the cursor on original place.
		//For more information, refer to https://www.quora.com/What-is-system-CLS-for-in-c++
		system("cls");
	} while (contRL == 1);

	//--------------------- End of Section 1 --------------------------------
	//--------------------- Start of Section 2 or Section 3 --------------------------------
	FlightSchedule();

	do {//do...while iteration is implemented to repeat the selection menu as below
		//"cls" stand for clear screen which refreshes the screen, placing the cursor on original place
		//For more information, refer to https://www.quora.com/What-is-system-CLS-for-in-c++
		system("cls");

		//4. Indicate username if user able to login
		cout << "Username: " << username << endl;

		menu();
		//5. Function call readBooking with the required parameters; you may need to take note on the number of passengers
		//   everytime readBooking is called
		readBooking(book, passengernumber);

		//6. Assign the number of passengers to noTickets (global variable) as 
		//   assume that number of passengers is equal to the number of flight tickets in a booking
		//   This assignment is necessary if booking is able to read

		//7. call readPaymentCheckIn to obtain the details of the payment and also check-in
		readPaymentCheckIn(paymentd);

		//User will key in and select one of the modules available
		//However, current input is accepting random value from the user without evaluation 
		//An evaluation should be carried out to ensure user only able to select 1 or 2 or 3 or 4 or 5
		//Marks for input validation will be awarded to those who are able to check on the input other than numbers 
		//such as "abc" or "1abc"
		//Tips: isdigit and stoi can be used. If you are using stoi with dev c++, you may face c++ 11 problem 
		//and please refer to https://stackoverflow.com/questions/13613295/how-can-i-compile-c11-code-with-orwell-dev-c
		cout << "Please select to proceed the function: ";
		cin >> select;

		//"cls" stand for clear screen which refreshes the screen, placing the cursor on original place
		//For more information, refer to https://www.quora.com/What-is-system-CLS-for-in-c++
		system("cls");

		//cin.ignore() is to ignore or clear one or more characters from the input buffer
		//For more information, refer to https://www.tutorialspoint.com/what-is-the-use-of-cin-ignore-in-cplusplus
		cin.ignore();

		//8. if...else is implemented to select the function according to the user input
		if (select == 1)
		{
			//Function call performBooking to perform booking for flight ticket(s)
			performBooking(passengernumber);
		}
		else if (select == 2)
		{
			//Function call editBooking to change the schedule for flight ticket(s)
			//If user select "2" without any booking is done before, a message e.g. "No booking is available!" should be displayed to user 
			ifstream checkFile;
			checkFile.open(currentUser + "_Booking.txt");
			if (!checkFile.is_open())
			{
				cout << "No booking available, please book your flight ticket(s)!" << endl;
				system("pause");
			}
			else
			{
				checkFile.close();
				editBooking(book, passengernumber);
			}
		}
		else if (select == 3)
		{
			ifstream checkFile;
			checkFile.open(currentUser + "_Booking.txt");
			if (!checkFile.is_open())
			{
				cout << "No booking available, please book your flight ticket(s)!" << endl;
				system("pause");
			}
			else
			{
				checkFile.close();
				payment(book);
			}
		}
		//Function call payment to make the payment for flight ticket(s)
		//1. Similar to selection 2, if no booking is made, display a message such as "No booking is available!" to the user, 
		//   as payment is unable to proceed without any booking.
		//2. If the payment has already been completed and the user attempts to select again, display a message such as "Payment already completed."
		//3. SUGGESTION: Extract and save the details from one of the passengers (through readBooking module) such as depart flight from and to, date of departure, time of departure, 
		//   return flight from and to, date of return and, time of return, into the global struct flight.
		//   These details might be useful in the payment() function.
		//4. However, point(3) can be disregarded, and the default value of the global struct flight can be used in the following cases:
		//   (A) The details cannot be extracted by the group member working on readBooking after combine
		//   (B) Working individually before combine the whole program (assume the default values are the extracted value and save into global struct flight)
		else if (select == 4) {
			//Function call checkIn to check-in the passenger
			ifstream checkFile;
			checkFile.open(currentUser + "_Booking.txt");
			ifstream checkagainFile;
			checkagainFile.open(currentUser + "_paymentCheckIn.txt");
			if (!checkFile.is_open())
			{
				cout << "No booking available, please book your flight ticket(s)!" << endl;
				system("pause");
			}
			else if (paymentd.statusofpayment == "Not Paid")
			{
				cout << "Payment Status: " << paymentd.statusofpayment << endl;
				cout << "No payment for the flight ticket(s) yet, please proceed to 3. Perform to Transaction before check in. Thank you!" << endl;
				system("pause");
			}
			else
			{
				checkFile.close();
				checkIn(paymentd);
			}
		}
		//NOTE: If no booking is made, display a message such as "No booking is available!" to the user, 
		//   as check-in is unable to proceed without a booking.
		else if (select == 5) {
			//Function call printInvoice to print the details of the flight
			ifstream checkFile;
			checkFile.open(currentUser + "_Booking.txt");
			ifstream checkagainFile;
			checkagainFile.open(currentUser + "_paymentCheckIn.txt");
			readPaymentCheckIn(paymentd);
			if (!checkFile.is_open())
			{
				cout << "No booking available, please book your flight ticket(s)!" << endl;
				system("pause");
			}
			else if (paymentd.statusofpayment == "Not Paid" || paymentd.statusofcheckin == "Not Check")
			{
				cout << "Please proceed to 3. Perform to Transaction and 4. Check In Flight before receive an invoice." << endl;
				system("pause");
			}
			else
			{
				checkFile.close();
				printInvoice(book, paymentd);
			}
			//NOTE: If no booking is made, display a message such as "No booking is available!" to the user, 
			//   as invoice is unable to print without a booking.

		}
		else if (select == 6)
		{	//Break the loop
			cout << "--------------------------------------------------------------------------------------" << endl;
			string thankyou = "Thank you for selecting JSJK AirLine! Hope you enjoy the flight!";
			printThankYou();
			cout << "            ";
			typeThankYou(thankyou, 100);
			cout << endl;
			cout << "--------------------------------------------------------------------------------------" << endl;
			return 0;
		}
		else
			cout << "Not available" << endl;

		//9. SUGGESTION: Empty XX_paymentCheckIn.txt and XX_invoice.txt can be created here when 1 or 2 is selected 
		//   IMPORTANT NOTE: User need to go through payment and check-in again if user re-book the ticket(s) 
		//                   or edit the booking information including changing name
		//    XX is the username
		if (select == 1 || select == 2)
		{
			ofstream outFile(currentUser + "_paymentCheckIn.txt");
			ofstream outFile1(currentUser + "_invoice.txt");
			//NULL details for paymentCheckIn and invoice
			//Sample file "lily_paymentCheckIn_empty.txt" illustrates how NULL details looks like when there is no check-in
			//.......

			outFile << 0 << endl;
			outFile << "Not Paid" << endl;
			for (int i = 0; i < (noTickets * 6);i++)
				outFile << "NULL" << endl;
			outFile << "Not Check";
			outFile.close();
			outFile1.close();
		}

	} while (cont == 1);
	//--------------------- End of Section 2 or Section 3 --------------------------------
	return 0;
}

void typeWelcome(const string& hi, int delay)
{
	delay = 100;
	for (char Hi : hi)
	{
		cout << Hi << flush;
		this_thread::sleep_for(chrono::milliseconds(delay));
	}
	cout << endl;
}
void typeThankYou(const string& bye, int delay)
{
	delay = 100;
	for (char Bye : bye)
	{
		cout << Bye << flush;
		this_thread::sleep_for(chrono::milliseconds(delay));
	}
	cout << endl;
}
void printWelcomeArt() {
	cout << R"(

__        __   _                          
\ \      / /__| | ___ ___  _ __ ___   ___  
 \ \ /\ / / _ \ |/ __/ _ \| '_ ` _ \ / _ \ 
  \ V  V /  __/ | (_| (_) | | | | | |  __/ 
   \_/\_/ \___|_|\___\___/|_| |_| |_|\___|    

    )" << endl;
}
void printThankYou() {
	cout << R"(

   .-------. .-.   .-. .-------. .-.   .-. .-.  .-.   .-.    .-. .------. .-.   .-.
   .__   __. | |   | | | .___. | | : \ | | | | / /    \  \  /  / | .--. | | |   | |
      | |    | .---. | | |...| | | |\ \| | | |/ /      \  \/  /  | |  | | | |   | |
      | |    | .___. | |  ...  | | | \ : | |  \ \       \.  ./   | |  | | | |   | |
      | |    | |   | | | |   | | | |  \  | | | \ \       :  :    | :__: | | :___: |
      |_|    ._.   ._. ._.   ._. ._.   \_| ._.  \_\      :..:    .______. ._______.


    )" << endl;
}

//Function menu --> To display the selection for the system
//Don't change the selection except decoration purpose
void menu()
{
	cout << "Welcome! Please select the function you want to proceed." << endl;
	cout << "     ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~" << endl;
	cout << "     *       1. Book Flight Ticket(s)        *" << endl;
	cout << "     *       2. Edit Booking                 *" << endl;
	cout << "     *       3. Perform Transaction          *" << endl;
	cout << "     *       4. Check In Flight              *" << endl;
	cout << "     *       5. Print Invoice                *" << endl;
	cout << "     *       6. Quit                         *" << endl;
	cout << "     ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~" << endl;
}

//Function FlightSchedule --> To display the selection for the flight and also time slots
//Don't change the selections except decoration purpose
void FlightSchedule()
{
	cout << "*.~.*.~.*.~.*.~.*.~.*.~.*.~.*.~.*.~.*.~.*.~.*.~.*.~.*" << endl;
	cout << ".                 Flight Available:                 ." << endl;
	cout << "*            1. KL - Penang    --> RM200            *" << endl;
	cout << ".            2. Penang - KL    --> RM200            ." << endl;
	cout << "*            3. KL - Johor     --> RM200            *" << endl;
	cout << ".            4. Johor - KL     --> RM200            ." << endl;
	cout << "*            5. KL - Singapore --> RM250            *" << endl;
	cout << ".            6. Singapore - KL --> RM250            ." << endl;
	cout << "*            7. KL - Bangkok   --> RM300            *" << endl;
	cout << ".            8. Bangkok - KL   --> RM300            ." << endl;
	cout << "*.~.*.~.*.~.*.~.*.~.*.~.*.~.*.~.*.~.*.~.*.~.*.~.*.~.*" << endl;
	cout << endl;
	cout << "*.~.*.~.*.~.*.~.*.~.*.~.*.~.*.~.*.~.*.~.*.~.*.~.*.~.*" << endl;
	cout << ".       Available Departure/Return Time Slots:      ." << endl;
	cout << "*                   1. 08:00 A.M.                   *" << endl;
	cout << ".                   2. 13:00 P.M.                   ." << endl;
	cout << "*                   3. 18:00 P.M.                   *" << endl;
	cout << ".                   4. 23:00 P.M.                   ." << endl;
	cout << "*.~.*.~.*.~.*.~.*.~.*.~.*.~.*.~.*.~.*.~.*.~.*.~.*.~.*" << endl;
	cout << endl;
}

//10. Function registration --> To register new user and save into "user.txt"
//    Make sure the password must be at least 8 characters (1 symbol, 1 uppercase letter, 1 number)
void registration()
{
	char selection;
	fstream userFile;
	userFile.open("user.txt", ios::app);

	registrate Regist;
	cout << "Please key in details for registration: " << endl;
	cout << "First name: ";
	getline(cin, Regist.userfullname.firstname);
	cout << "Last name: ";
	getline(cin, Regist.userfullname.lastname);
	cout << "Mobile No: ";
	cin >> Regist.mobilenumber;
	cout << "Email: ";
	cin >> Regist.email;
	cout << "Username: ";
	cin >> Regist.username;
	cin.ignore();
	bool isValid;
	do {
		isValid = true;

		do {
			cout << "Password (At least 8 characters (1 symbol, 1 uppercase letter, 1 number)): ";
			getline(cin, Regist.password);

			if (Regist.password.length() < 8) {
				cout << "Too short\n";
			}
		} while (Regist.password.length() < 8);

		bool hasUpper = false;
		bool hasSymbol = false;
		bool hasNum = false;

		for (int i = 0; i < Regist.password.length(); i++) {

			if (isupper(Regist.password[i])) hasUpper = true;
			if (ispunct(Regist.password[i])) hasSymbol = true;
			if (isdigit(Regist.password[i])) hasNum = true;
		}

		if (!(hasUpper && hasSymbol && hasNum)) {

			isValid = false;
			cout << "Wrong password setting. Please re-enter.\n";
		}
	} while (!isValid);

	cout << "Confirm to register? (y-yes, n-no): ";
	cin >> selection;
	cout << "-------------------------------------------------------------------------------------------------------------------" << endl;
	if (selection == 'y' || selection == 'Y')
	{
		cout << "You have successfully registered as our new user! Please proceed to login if you want to book for flight ticket(s)!" << endl;
		userFile << Regist.userfullname.firstname << endl;;
		userFile << Regist.userfullname.lastname << endl;
		userFile << Regist.mobilenumber << endl;
		userFile << Regist.email << endl;
		userFile << Regist.username << endl;
		userFile << Regist.password << endl;
	}
	userFile.close();
}

//11. Function readUser --> Read (ifstream) all the registered users listed in "user.txt"
//                          and store the details into the respective parameters
//    P1 is struct array B & P2 is a reference parameter
void readUser(registrate user[], int& rno)
{
	ifstream readFile;
	readFile.open("user.txt");
	rno = 0;
	while (!readFile.eof())
	{
		getline(readFile, user[rno].userfullname.firstname);
		getline(readFile, user[rno].userfullname.lastname);
		getline(readFile, user[rno].mobilenumber);
		getline(readFile, user[rno].email);
		getline(readFile, user[rno].username);
		getline(readFile, user[rno].password);
		rno++;
	}
	readFile.close();
}

//12. Function login --> For user to login with the registered username and password
int login(registrate user[], int rno)
{
	int contrl = 0;
	string username;
	string password;
	//Declare variables with proper intialisation

	//Ask user to key in username and password
	cout << "Username: ";
	getline(cin, username);
	cout << "Password: ";
	getline(cin, password);
	for (int i = 0;i < rno;i++)
	{
		if (username == user[i].username && password == user[i].password)
		{
			cout << endl << "Login Successfully!" << endl;
			cout << "-------------------------------------------------------------------------------------------------------------------" << endl;
			contrl = 3;
			break;
		}
		else if (username == user[i].username && !(password == user[i].password))
			contrl = 1;
		else if (!(username == user[i].username) && (password == user[i].password))
			contrl = 1;
		else if (!(username == user[i].username) && !(password == user[i].password))
			contrl = 1;
	}
	cout << endl;
	if (contrl == 1)
	{
		cout << "Username or Password not correct!" << endl;
		cout << "If you have not registered, please register first!" << endl;
		cout << "-------------------------------------------------------------------------------------------------------------------" << endl;
	}

	system("pause");
	return contrl;
	//Use for loop to check whehter the username and password can be found in the 
	//respective struct array or not 
	//Assign a value to be return using if...else statement to handle possible conditions:
	//1. if username and password are correct
	//2. if username is correct but password is not correct
	//3. if username is not correct but password is correct
	//4. if username and password are not correct
	//NOTE: global variable currentUser is set to the username if the username and password are correct
}

//13. Function performBooking --> Book flight ticket(s) and store the booking information into "XX_Booking.txt"
//    XX is the username
void performBooking(int& passno)
{
	ofstream bookingFile;
	bookingFile.open(currentUser + "_Booking.txt");
	passno = 0;
	//Declare variables with proper intialisation
	bookingdetails booking;
	//Show the flight schedule for booking
	FlightSchedule();
	//Program need to ask for the total number of passenger(s)
	cout << "Please enter the number of passenger(s): " << endl;
	cin >> passno;
	cin.ignore();
	cout << "-------------------------------------------------------------------------------------------------------------------" << endl;
	cout << "Please provide the details as below: " << endl << endl;
	//User needs to provide the booking details for each passenger
	//Details such as first name, last name, depart flight from and to, date of departure, time of departure, 
	//   return flight from and to, date of return and, time of return need to be obtained
	//ASSUMPTION: the booking details for all the passengers are the same except first name and last name 
	for (int i = 0; i < passno; i++)
	{
		cout << "Passenger " << i + 1 << endl;
		cout << "First name: ";
		getline(cin, booking.passengerfullname.firstname);
		bookingFile << booking.passengerfullname.firstname << endl;
		cout << "Last name: ";
		getline(cin, booking.passengerfullname.lastname);
		bookingFile << booking.passengerfullname.lastname << endl;
		cout << "Departure Flight: ";
		cin >> booking.departflight;
		bookingFile << booking.departflight << endl;
		cout << "Date of Departure (DD/MM/YYYY): ";
		cin.ignore();
		getline(std::cin, booking.datedeparture);
		bookingFile << booking.datedeparture << endl;
		cout << "Slot of Departure: ";
		cin >> booking.timedeparture;
		bookingFile << booking.timedeparture << endl;
		cout << "Return Flight: ";
		cin >> booking.returnflight;
		bookingFile << booking.returnflight << endl;
		cout << "Date of Return (DD/MM/YYYY): ";
		cin.ignore();
		getline(cin, booking.datereturn);
		bookingFile << booking.datereturn << endl;
		cout << "Slot of Return: ";
		cin >> booking.timereturn;
		bookingFile << booking.timereturn;
		cin.ignore();
		if (i < passno - 1)
			bookingFile << endl;
	}
	bookingFile.close();
	cout << endl << "-------------------------------------------------------------------------------------------------------------------" << endl;
	cout << "You have successfully booking for flight ticket(s)! If there is any mistakes for booking, please select 2. Edit Booking to edit you flight details! " << endl << endl;
	system("pause");
	//Confirmation of booking; if yes, store the details into the text file
}

//14. Function readBooking --> read (ifstream) all the items listed in "XX_Booking.txt" 
//    and store the data into the respective parameters
//    XX is the username
//    Hint:
//    1) P3 should be struct array C and P4 is a reference parameter in this function
//    2) If the text file exists, read the records. E.g., "lily_Booking.txt" is available and 
//       the details are read and load into the respective parameters
//    3) A global variable named "currentUser" is defined before function prototype
//       "currentUser" stores the username that successfully login
void readBooking(bookingdetails booking[], int& passno)
{
	ifstream bookFile;
	bookFile.open(currentUser + "_Booking.txt");
	passno = 0;
	if (!bookFile.is_open())
		return;
	while (bookFile && !bookFile.eof())
	{
		getline(bookFile, booking[passno].passengerfullname.firstname);
		getline(bookFile, booking[passno].passengerfullname.lastname);
		bookFile >> booking[passno].departflight;
		bookFile.ignore();
		getline(bookFile, booking[passno].datedeparture);
		bookFile >> booking[passno].timedeparture;
		bookFile >> booking[passno].returnflight;
		bookFile.ignore();
		getline(bookFile, booking[passno].datereturn);
		bookFile >> booking[passno].timereturn;
		bookFile.ignore();
		passno++;
	}
	bookFile.close();
}

//15. Function editBooking --> Enable the user to edit any of the details of the passenger(s) 
//    In this function, assumptions are made:
//    1. If any of the following details change—departure flight(fromand to), date or time of departure, return flight(from and to), 
//    date or time of return—they will be updated for all passengers, as it is assumed they are traveling as a group.
//    2. If a name change is requested, only the name of the specific passenger will be updated, as each name is unique to the individual.
//    Hint: P3 should be struct array C
void editBooking(bookingdetails booking[], int passno)
{
	//Declare variables with proper intialisation
	ofstream edFile;
	edFile.open(currentUser + "_Booking.txt");
	int select;
	char choice;
	int passenger;
	char choose;
	char pick;

	{	//Show the flight schedule for booking		
		FlightSchedule();
		//Program need to ask which details to change

		cout << "-------------------------------------------------------------------------------------------------------------------" << endl;
		cout << "1. Change passenger name? (y-yes, n-no): ";
		cin >> choice;
		cin.ignore();
		if (choice == 'y' || choice == 'Y')
		{
			do
			{
				cout << "Which passenger you want to change the name?: ";
				cin >> passenger;
				cin.ignore();
				cout << "Passenger " << passenger << ": " << endl;
				cout << "Old First Name: ";
				cout << booking[passenger - 1].passengerfullname.firstname << endl;
				cout << "Old Last Name: ";
				cout << booking[passenger - 1].passengerfullname.lastname << endl;
				cout << "New First Name: ";
				getline(cin, booking[passenger - 1].passengerfullname.firstname);
				cout << "New Last Name: ";
				getline(cin, booking[passenger - 1].passengerfullname.lastname);
				cout << "Confirm Adment? (y-yes, n-no):";
				cin >> pick;
				if (pick == 'y' || pick == 'Y')
				{
					cout << "You have successfully save the changes." << endl;
					for (int i = 0; i < passno; i++)
					{
						edFile << booking[i].passengerfullname.firstname << endl;
						edFile << booking[i].passengerfullname.lastname << endl;
						edFile << booking[i].departflight << endl;
						edFile << booking[i].datedeparture << endl;
						edFile << booking[i].timedeparture << endl;
						edFile << booking[i].returnflight << endl;
						edFile << booking[i].datereturn << endl;
						edFile << booking[i].timereturn << endl;
					}
					edFile.close();
				}
				else
				{
					for (int i = 0; i < passno; i++)
					{
						edFile << booking[i].passengerfullname.firstname << endl;
						edFile << booking[i].passengerfullname.lastname << endl;
						edFile << booking[i].departflight << endl;
						edFile << booking[i].datedeparture << endl;
						edFile << booking[i].timedeparture << endl;
						edFile << booking[i].returnflight << endl;
						edFile << booking[i].datereturn << endl;
						edFile << booking[i].timereturn << endl;
					}
					edFile.close();
				}
				cout << "Do you want to change another passenger name? (y-yes, n-no):";
				cin >> choose;
			} while (choose == 'y' || choose == 'Y');
		}
		else
		{
			for (int i = 0; i < passno; i++)
			{
				edFile << booking[i].passengerfullname.firstname << endl;
				edFile << booking[i].passengerfullname.lastname << endl;
				edFile << booking[i].departflight << endl;
				edFile << booking[i].datedeparture << endl;
				edFile << booking[i].timedeparture << endl;
				edFile << booking[i].returnflight << endl;
				edFile << booking[i].datereturn << endl;
				edFile << booking[i].timereturn << endl;
			}
			edFile.close();
		}
		cout << "-------------------------------------------------------------------------------------------------------------------" << endl << endl;

		edFile.open(currentUser + "_Booking.txt");
		cout << "******************************************" << endl;
		cout << "*    Please select the item to amend:    *" << endl;
		cout << "*    1. Departure Flight                 *" << endl;
		cout << "*    2. Departure Date                   *" << endl;
		cout << "*    3. Departure Slot                   *" << endl;
		cout << "*    4. Return Flight                    *" << endl;
		cout << "*    5. Return Date                      *" << endl;
		cout << "*    6. Return Slot                      *" << endl;
		cout << "******************************************" << endl << endl;

		cout << "When you edit for 1st passenger details, the details will automatically update for other passenger(s)." << endl;
		cout << "2.  Please select the item to amend: ";
		cin >> select;
		cin.ignore();

		cout << "Follow the details of the 1st Passenger ";
		cout << booking[0].passengerfullname.firstname << " " << booking[0].passengerfullname.lastname;
		cout << endl;

		if (select == 1)
		{
			cout << "Old departure flight: ";
			cout << booking[0].departflight << endl;
			cout << "New departure flight: ";
			cin >> booking[0].departflight;
		}
		else if (select == 2)
		{
			cout << "Old departure date: ";
			cout << booking[0].datedeparture << endl;
			cout << "New departure date: ";
			getline(cin, booking[0].datedeparture);
		}
		else if (select == 3)
		{
			cout << "Old departure slot: ";
			cout << booking[0].timedeparture << endl;
			cout << "New departure slot: ";
			cin >> booking[0].timedeparture;
		}
		else if (select == 4)
		{
			cout << "Old return flight: ";
			cout << booking[0].returnflight << endl;
			cout << "New return flight: ";
			cin >> booking[0].returnflight;
		}
		else if (select == 5)
		{
			cout << "Old return date: ";
			cout << booking[0].datereturn << endl;
			cout << "New return date: ";
			std::getline(cin, booking[0].datereturn);
		}
		else if (select == 6)
		{
			cout << "Old return slot: ";
			cout << booking[0].timereturn << endl;
			cout << "New return slot: ";
			cin >> booking[0].timereturn;
		}

		cout << "Confirm Amendment? (y-yes, n-no): ";
		cin >> choice;
		if (choice == 'y' || choice == 'Y')
		{
			for (int i = 1; i < passno; i++)
			{
				booking[i].departflight = booking[0].departflight;
				booking[i].datedeparture = booking[0].datedeparture;
				booking[i].timedeparture = booking[0].timedeparture;
				booking[i].returnflight = booking[0].returnflight;
				booking[i].datereturn = booking[0].datereturn;
				booking[i].timereturn = booking[0].timereturn;
			}
			cout << "You have save your present edit." << endl;
			for (int i = 0; i < passno; i++)
			{
				edFile << booking[i].passengerfullname.firstname << endl;
				edFile << booking[i].passengerfullname.lastname << endl;
				edFile << booking[i].departflight << endl;
				edFile << booking[i].datedeparture << endl;
				edFile << booking[i].timedeparture << endl;
				edFile << booking[i].returnflight << endl;
				edFile << booking[i].datereturn << endl;
				edFile << booking[i].timereturn;
				if (i < passno - 1)
					edFile << endl;
			}
			edFile.close();
			cout << "Success!" << endl;
		}
		else
		{
			for (int i = 0; i < passno; i++)
			{
				edFile << booking[i].passengerfullname.firstname << endl;
				edFile << booking[i].passengerfullname.lastname << endl;
				edFile << booking[i].departflight << endl;
				edFile << booking[i].datedeparture << endl;
				edFile << booking[i].timedeparture << endl;
				edFile << booking[i].returnflight << endl;
				edFile << booking[i].datereturn << endl;
				edFile << booking[i].timereturn;
				if (i < passno - 1)
					edFile << endl;
			}
			edFile.close();
			cout << "You doesn't save your edit." << endl;
		}
	}
	cout << "-------------------------------------------------------------------------------------------------------------------" << endl << endl;
	system("pause");
}
//Confirmation of change; if yes, store the details into the relevant text file

//16. Function payment() --> Pay the flight tickets
//    NOTE: Details such as below (obtain from booking) are needed to display during payment:
//      1) number of tickets
//      2) depart flight from and to
//      3) date of departure
//      4) time of departure
//      5) return flight from and to
//      6) date of return 
//      7) time of return
//    These information should be stored in global struct flight before payment as described in main function 
//    (please refer to the main function selection == 3)
void payment(bookingdetails book[])
{	//Declare variables with proper intialisation
	//Hint: Put Price ticket, destination from and to, and time slot in an array; these details are not changing
	ifstream bookFile;
	bookFile.open(currentUser + "_Booking.txt");


	getline(bookFile, book[0].passengerfullname.firstname);
	getline(bookFile, book[0].passengerfullname.lastname);
	bookFile >> book[0].departflight;
	bookFile >> book[0].datedeparture;
	bookFile >> book[0].timedeparture;
	bookFile >> book[0].returnflight;
	bookFile >> book[0].datereturn;
	bookFile >> book[0].timereturn;
	bookFile.close();


	int price1 = 0, price2 = 0;
	char select = 'n';
	int choice;
	int cardnumber;
	string validdate;
	int securitycode;
	char confirm = 'n';
	int accountnumber;

	cout << "Total Flight Ticket(s): " << noTickets << endl << endl;
	cout << "******************************************************" << endl;
	cout << "Departure Flight: ";
	cout << flight.datedeparture << ", ";
	switch (flight.departflight)
	{
	case 1:
		cout << "KL - Penang, ";
		break;
	case 2:
		cout << "Penang - KL, ";
		break;
	case 3:
		cout << "KL - Johor, ";
		break;
	case 4:
		cout << "Johor - KL, ";
		break;
	case 5:
		cout << "KL - Singapore, ";
		break;
	case 6:
		cout << "Singapore - KL, ";
		break;
	case 7:
		cout << "KL - Bangkok, ";
		break;
	case 8:
		cout << "Bangkok - KL, ";
		break;
	}
	switch (flight.timedeparture)
	{
	case 1:
		cout << "08:00 A.M." << endl;
		break;
	case 2:
		cout << "13:00 P.M." << endl;
		break;
	case 3:
		cout << "18:00 P.M." << endl;
		break;
	case 4:
		cout << "23:00 P.M." << endl;
	}
	cout << "Return Flight   : ";
	cout << flight.datereturn << ", ";
	switch (flight.returnflight)
	{
	case 1:
		cout << "KL - Penang, ";
		break;
	case 2:
		cout << "Penang - KL, ";
		break;
	case 3:
		cout << "KL - Johor, ";
		break;
	case 4:
		cout << "Johor - KL, ";
		break;
	case 5:
		cout << "KL - Singapore, ";
		break;
	case 6:
		cout << "Singapore - KL, ";
		break;
	case 7:
		cout << "KL - Bangkok, ";
		break;
	case 8:
		cout << "Bangkok - KL, ";
		break;
	}
	switch (flight.timereturn)
	{
	case 1:
		cout << "08:00 A.M." << endl;
		break;
	case 2:
		cout << "13:00 P.M." << endl;
		break;
	case 3:
		cout << "18:00 P.M." << endl;
		break;
	case 4:
		cout << "23:00 P.M." << endl;
	}

	cout << "Total Payment   : ";
	switch (flight.departflight)
	{
	case 1:
		cout << "(RM 200 + ";
		price1 = 200;
		break;
	case 2:
		cout << "(RM 200 + ";
		price1 = 200;
		break;
	case 3:
		cout << "(RM 200 + ";
		price1 = 200;
		break;
	case 4:
		cout << "(RM 200 + ";
		price1 = 200;
		break;
	case 5:
		cout << "(RM 250 + ";
		price1 = 250;
		break;
	case 6:
		cout << "(RM 250 + ";
		price1 = 250;
		break;
	case 7:
		cout << "(RM 300 + ";
		price1 = 300;
		break;
	case 8:
		cout << "(RM 300 + ";
		price1 = 300;
		break;
	}
	switch (flight.returnflight)
	{
	case 1:
		cout << "RM 200) * " << noTickets << " = RM ";
		price2 = 200;
		break;
	case 2:
		cout << "RM 200) * " << noTickets << " = RM ";
		price2 = 200;
		break;
	case 3:
		cout << "RM 200) * " << noTickets << " = RM ";
		price2 = 200;
		break;
	case 4:
		cout << "RM 200) * " << noTickets << " = RM ";
		price2 = 200;
		break;
	case 5:
		cout << "RM 250) * " << noTickets << " = RM ";
		price2 = 250;
		break;
	case 6:
		cout << "RM 250) * " << noTickets << " = RM ";
		price2 = 250;
		break;
	case 7:
		cout << "RM 300) * " << noTickets << " = RM ";
		price2 = 300;
		break;
	case 8:
		cout << "RM 300) * " << noTickets << " = RM ";
		price2 = 300;
		break;
	}
	int sum = (price1 + price2) * noTickets;
	cout << sum << endl;
	cout << "******************************************************" << endl << endl;
	cout << "Continue for payment? (y-yes, n-no): ";
	cin >> select;
	cout << endl;
	if (select == 'y' || select == 'Y')
	{
		cout << "~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~" << endl;
		cout << "*   Please choose your payment method:  *" << endl;
		cout << "*   1. Credit Card/Debit Card           *" << endl;
		cout << "*   2. Bank Transfer                    *" << endl;
		cout << "~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~*~" << endl;
		cout << "Choice: ";
		cin >> choice;
		if (choice == 1)
		{
			cout << "Tansfer Amount: RM " << (price1 + price2) * noTickets << endl;
			cout << "Card Holder Name: " << flight.passengerfullname.firstname << " " << flight.passengerfullname.lastname << endl;
			cout << "Card Number: ";
			cin >> cardnumber;
			cout << "Card Valid Date (MM/YYYY): ";
			cin >> validdate;
			cout << "Security Code: ";
			cin >> securitycode;

		}
		else if (choice == 2)
		{
			cout << "Tansfer Amount: RM " << (price1 + price2) * noTickets << endl;
			cout << "Name: " << flight.passengerfullname.firstname << " " << flight.passengerfullname.lastname << endl;
			cout << "Account Number: ";
			cin >> accountnumber;
		}
		cout << "Confirm Transaction? (y-yes, n-no): ";
		cin >> confirm;
		cout << endl;
	}

	ofstream paymentFile;

	if (confirm == 'y' || confirm == 'Y')
	{
		paymentFile.open(currentUser + "_paymentCheckIn.txt");
		cout << "You have successfully finish your payment! You can proceed to 4. Check In Flight before your start your Flight!" << endl;
		paymentFile << (price1 + price2) * noTickets << endl;
		paymentFile << "Paid" << endl;
		for (int i = 0; i < (noTickets * 6);i++)
			paymentFile << "NULL" << endl;
		paymentFile << "Not Check";
		paymentFile.close();
	}
	else
	{
		cout << "You doesn't finish you payment. Please finish your payment before proceed to check in your flight." << endl;
		paymentFile.open(currentUser + "_paymentCheckIn.txt");
		paymentFile << 0 << endl;
		paymentFile << "Not Paid" << endl;
		for (int i = 0; i < (noTickets * 6);i++)
			paymentFile << "NULL" << endl;
		paymentFile << "Not Check";
		paymentFile.close();
	}

	cout << "-------------------------------------------------------------------------------------------------------------------" << endl << endl;
	//Indicate the details of the flight as mentioned above; the details are obtained from the booking which stores in global struct flight
	//Number of tickets, depart flight from and to and return flight from and to are required to calculate the total price of the flights

	//User will need to choose the type of payment (either credit card/debit card or bank transfer)

	//Confirmation of transaction; if yes, store the payment details into the "XX_paymentCheckIn.txt"
	//the check-in details can be set as "NULL" during payment as passenger(s) can only check in after payment
	system("pause");
}

//17. Function readPaymentCheckIn --> read (ifstream) all the items listed in "XX_paymentCheckIn.txt" 
//    and store the data into the respective parameters
//    XX is the username
//    Hint:
//    1) P5 is a struct reference in this function
//    2) If the text file exists, read the records. E.g., "lily_paymentCheckIn.txt" is available and 
//       the details are read and load into the respective parameters
//    3) A global variable named "currentUser" is defined before function prototype
//       "currentUser" stores the username that successfully login
void readPaymentCheckIn(paymentdetails& pay)
{
	ifstream bookFile;
	bookFile.open(currentUser + "_paymentCheckIn.txt");

	if (!bookFile.is_open())
		return;

	while (!bookFile.eof())
	{
		bookFile >> pay.ticketsamount;
		bookFile.ignore();
		getline(bookFile, pay.statusofpayment);
		for (int i = 0;i < noTickets;i++)
		{
			getline(bookFile, pay.checkinpassnger[i].checkinfullname.firstname);
			getline(bookFile, pay.checkinpassnger[i].checkinfullname.lastname);
			bookFile >> pay.checkinpassnger[i].passportnumber;
			bookFile.ignore();
			getline(bookFile, pay.checkinpassnger[i].contactpersonname.firstname);
			getline(bookFile, pay.checkinpassnger[i].contactpersonname.lastname);
			bookFile >> pay.checkinpassnger[i].contactpersonno;
			bookFile.ignore();
		}
		getline(bookFile, pay.statusofcheckin);
	}
	bookFile.close();
}

//18. Function checkIn --> User check-in by key in the passenger(s) details
//    ** P5 is a struct reference in this function
void checkIn(paymentdetails& pay)
{
	char confirm = 'n';
	char select = 'n';
	int person;
	int price1, price2;
	switch (flight.departflight)
	{
	case 1:
		price1 = 200;
		break;
	case 2:
		price1 = 200;
		break;
	case 3:
		price1 = 200;
		break;
	case 4:
		price1 = 200;
		break;
	case 5:
		price1 = 250;
		break;
	case 6:
		price1 = 250;
		break;
	case 7:
		price1 = 300;
		break;
	case 8:
		price1 = 300;
		break;
	}
	switch (flight.returnflight)
	{
	case 1:
		price2 = 200;
		break;
	case 2:
		price2 = 200;
		break;
	case 3:
		price2 = 200;
		break;
	case 4:
		price2 = 200;
		break;
	case 5:
		price2 = 250;
		break;
	case 6:
		price2 = 250;
		break;
	case 7:
		price2 = 300;
		break;
	case 8:
		price2 = 300;
		break;
	}

	if (pay.statusofpayment == "Not Paid")
	{
		cout << "Payment Status: " << pay.statusofpayment << endl;
		cout << "No payment for the flight ticket(s) yet, please proceed to make payment before check in. Thank you!" << endl;
	}
	else
	{
		ofstream bookFile;
		bookFile.open(currentUser + "_paymentCheckIn.txt");
		//Declare variables with proper intialisation
		//The status of payment needs to be displayed; either "Paid" or "Not Pay"

		cout << "Payment details: " << pay.statusofpayment << endl;;
		cout << " ~ Proceed to check in ~ " << endl << endl;
		for (int i = 0;i < noTickets;i++)
		{
			cout << "Passenger " << i + 1 << endl;
			cout << "First Name      : ";
			getline(cin, pay.checkinpassnger[i].checkinfullname.firstname);
			cout << "Last Name       : ";
			cin >> pay.checkinpassnger[i].checkinfullname.lastname;
			cout << "Passport Number : ";
			cin >> pay.checkinpassnger[i].passportnumber;
			cin.ignore();
			if (i == 0)
			{
				cout << "Contact Person First Name   : ";
				getline(cin, pay.checkinpassnger[i].contactpersonname.firstname);
				cout << "Contact Person Last Name    : ";
				cin >> pay.checkinpassnger[i].contactpersonname.lastname;
				cout << "Contact Person Phone Number : ";
				cin >> pay.checkinpassnger[i].contactpersonno;
				cin.ignore();
			}
			else
			{
				cout << "Same contact person as previous? (y-yes, n-no): ";
				cin >> select;
				if (select == 'y' || select == 'Y')
				{
					cout << "Which same contact person?  : ";
					cin >> person;
					pay.checkinpassnger[i].contactpersonname.firstname = pay.checkinpassnger[person - 1].contactpersonname.firstname;
					cout << "Contact Person First Name   : " << pay.checkinpassnger[i].contactpersonname.firstname << endl;
					pay.checkinpassnger[i].contactpersonname.lastname = pay.checkinpassnger[person - 1].contactpersonname.lastname;
					cout << "Contact Person Last Name    : " << pay.checkinpassnger[i].contactpersonname.lastname << endl;
					pay.checkinpassnger[i].contactpersonno = pay.checkinpassnger[person - 1].contactpersonno;
					cout << "Contact Person Phone Number : " << pay.checkinpassnger[i].contactpersonno << endl;
					cin.ignore();
				}
				else
				{
					cin.ignore();
					cout << "Contact Person First Name   : ";
					getline(cin, pay.checkinpassnger[i].contactpersonname.firstname);
					cout << "Contact Person Last Name    : ";
					cin >> pay.checkinpassnger[i].contactpersonname.lastname;
					cout << "Contact Person Phone Number : ";
					cin >> pay.checkinpassnger[i].contactpersonno;
					cin.ignore();
				}
			}
		}
		cout << endl;
		cout << "Confirm Check in? (y-yes, n-no): ";
		cin >> confirm;
		if (confirm == 'y' || confirm == 'Y')
		{
			cout << endl << "You have successfully check in. Enjoy your journey!" << endl;
			pay.statusofcheckin = "Checked";
			bookFile << pay.ticketsamount << endl;
			bookFile << pay.statusofpayment << endl;
			for (int i = 0;i < noTickets;i++)
			{
				bookFile << pay.checkinpassnger[i].checkinfullname.firstname << endl;
				bookFile << pay.checkinpassnger[i].checkinfullname.lastname << endl;
				bookFile << pay.checkinpassnger[i].passportnumber << endl;
				bookFile << pay.checkinpassnger[i].contactpersonname.firstname << endl;
				bookFile << pay.checkinpassnger[i].contactpersonname.lastname << endl;
				bookFile << pay.checkinpassnger[i].contactpersonno << endl;
			}
			bookFile << pay.statusofcheckin;
			bookFile.close();
		}
		else
		{
			cout << endl << "You are not successfully check in. Please check in before you start your flight!" << endl;
			bookFile << (price1 + price2) * noTickets << endl;
			bookFile << "Paid" << endl;
			for (int i = 0; i < (noTickets * 6);i++)
				bookFile << "NULL" << endl;
			bookFile << "Not Check";
			bookFile.close();
		}
	}
	cout << "-------------------------------------------------------------------------------------------------------------------" << endl << endl;

	//Conditions of check-in needs to be determined:
	//1. User able to check-in if payament is made and not check-in yet; 
	//   details of every passenger are collected and store into "XX_paymentCheckIn.txt"
	//2. Program will display relevant message when payment is made and check-in has already been done; this is to ensure no repeating action
	//3. Program will display relevant message when payment is not made as check-in is only allowed after payment

	system("pause");
}

//19. Function printInvoice --> Print invoice of the flight after payment and check in; save the invoice into "XX_invoice.txt"
//    XX is the username
void printInvoice(bookingdetails book[], paymentdetails pay)
{
	string departflight, returnflight;
	string timedeparture, timereturn;
	switch (flight.departflight)
	{
	case 1:
		departflight = "KL - Penang";
		break;
	case 2:
		departflight = "Penang - KL";
		break;
	case 3:
		departflight = "KL - Johor";
		break;
	case 4:
		departflight = "Johor - KL";
		break;
	case 5:
		departflight = "KL - Singapore";
		break;
	case 6:
		departflight = "Singapore - KL";
		break;
	case 7:
		departflight = "KL - Bangkok";
		break;
	case 8:
		departflight = "Bangkok - KL";
		break;
	}
	switch (flight.returnflight)
	{
	case 1:
		returnflight = "KL - Penang";
		break;
	case 2:
		returnflight = "Penang - KL";
		break;
	case 3:
		returnflight = "KL - Johor";
		break;
	case 4:
		returnflight = "Johor - KL";
		break;
	case 5:
		returnflight = "KL - Singapore";
		break;
	case 6:
		returnflight = "Singapore - KL";
		break;
	case 7:
		returnflight = "KL - Bangkok";
		break;
	case 8:
		returnflight = "Bangkok - KL";
		break;
	}
	switch (flight.timedeparture)
	{
	case 1:
		timedeparture = "08:00 A.M.";
		break;
	case 2:
		timedeparture = "13:00 P.M.";
		break;
	case 3:
		timedeparture = "18:00 P.M.";
		break;
	case 4:
		timedeparture = "23:00 P.M.";
		break;
	}
	switch (flight.timereturn)
	{
	case 1:
		timereturn = "08:00 A.M.";
		break;
	case 2:
		timereturn = "13:00 P.M.";
		break;
	case 3:
		timereturn = "18:00 P.M.";
		break;
	case 4:
		timereturn = "23:00 P.M.";
		break;
	}

	//Declare variables with proper intialisation
	//Hint: Put Price ticket, destination from and to, and time slot in an array; these details are not changing
	cout << "~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~" << endl;
	cout << "            ~ Welcome to JSJK Airline Company ~" << endl;
	cout << "             Departure Flight: " << departflight << endl;
	cout << "             Departure Date  : " << flight.datedeparture << endl;
	cout << "             Departure Flight: " << returnflight << endl;
	cout << "             Return Date     : " << flight.datereturn << endl;
	cout << "             Return Time     : " << timedeparture << endl;
	cout << "             Return Time     : " << timereturn << endl;
	cout << "~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~" << endl;
	cout << endl;
	for (int i = 0;i < noTickets;i++)
	{
		cout << ".*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*." << endl;
		cout << "Passenger " << i + 1 << endl;
		cout << "Name            : " << pay.checkinpassnger[i].checkinfullname.firstname << " " << pay.checkinpassnger[i].checkinfullname.lastname << endl;
		cout << "Passpord Number : " << pay.checkinpassnger[i].passportnumber << endl;
		cout << "Contact Person  : " << pay.checkinpassnger[i].contactpersonname.firstname << " " << pay.checkinpassnger[i].contactpersonname.lastname << endl;
		cout << ".*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*." << endl;
		cout << endl;
	}
	cout << "Thank you for using JSJK AirLine. Enjoy your journey!" << endl;
	cout << "To protect the environment, we will not send a physical invoice, but an electronic invoice to your e-mail." << endl;
	cout << "-------------------------------------------------------------------------------------------------------------------" << endl << endl;
	ofstream invoice;
	invoice.open(currentUser + "_invoice.txt");
	invoice << "~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~" << endl;
	invoice << "            ~ Welcome to JSJK Airline Company ~" << endl;
	invoice << "             Departure Flight : " << departflight << endl;
	invoice << "             Departure Date   : " << flight.datedeparture << endl;
	invoice << "             Departure Flight : " << returnflight << endl;
	invoice << "             Return Date      : " << flight.datereturn << endl;
	invoice << "             Return Time      : " << timedeparture << endl;
	invoice << "             Return Time      : " << timereturn << endl;
	invoice << "~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~ * ~" << endl;
	invoice << endl;
	for (int i = 0;i < noTickets;i++)
	{
		invoice << ".*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*." << endl;
		invoice << "Passenger " << i + 1 << endl;
		invoice << "Name            : " << pay.checkinpassnger[i].checkinfullname.firstname << " " << pay.checkinpassnger[i].checkinfullname.lastname << endl;
		invoice << "Passpord Number : " << pay.checkinpassnger[i].passportnumber << endl;
		invoice << "Contact Person  : " << pay.checkinpassnger[i].contactpersonname.firstname << " " << pay.checkinpassnger[i].contactpersonname.lastname << endl;
		invoice << ".*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*.*." << endl;
		invoice << endl;
	}
	system("pause");
}
