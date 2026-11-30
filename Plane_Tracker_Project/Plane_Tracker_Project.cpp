//Preston Tranchida
//11-15-26
//Week 5 Assigment

#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>
using namespace std;
// Week 6 - Aircraft observation category
enum TrafficLevel { LIGHT, MODERATE, HEAVY };
// Week 7 - Aircraft observation structure
struct AircraftObservation
{
	int planes;
	int helicopters;
	string location;
	double timeOutside;
};


//Color Function
//If color green set changes text to green else, back to default.
void setConsoleColor(string color)
{
	if (color == "green") {
		cout << "\033[1;32m";
	}
	else {
		cout << "\033[0m";
	}
}

//banner Function
//Displays project title, and welcome message to user after they enter their name.
//Headers lines are green, title is white.
string banner()
{
	//Declare Local Variable
	string name;

	//Call Color Function to set color to green.
	setConsoleColor("green");
	//Title Header
	//For loop(runs twice)
	//Prints top lines.
	for (int i = 0; i < 2; i++) {
		cout << "*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*" << endl;
	}
	//Call Color Function to reset color to default.
	setConsoleColor("reset");

	//Prints project title
	cout << "\n		PLANE TRACKER PROJECT\n" << endl;

	//Call Color Function to set color to green.
	setConsoleColor("green");
	//Prints bottom lines.
	for (int i = 0; i < 2; i++) {
		cout << "*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*" << endl;
	}
	//Call Color Function to reset color to default.
	setConsoleColor("reset");

	//Welcome Message
	cout << "\nPlease enter you first name:" << endl;
	cin >> name;
	cout << "Hello " << name << ", welcome to my plane tracker project." << endl;
	return name;
}

//menu Function
//Asks user to choose an option on what to do. 1: Fill out new report. 2: Instructions. 3: Exit
int menu()
{
	//Declare Local Variable
	int option;
	//Asks user to choose one of the options of what to do below.
	cout << "Please choose an option below. " << endl;
	cout << "1. Create new report. 2. Instructions 3. Exit." << endl;
	cin >> option;

	//While loop
	//Checks that user entered a valid option
	while (option < 1 || option > 3) {
		cout << "Please enter a valid option: 1, 2, or 3" << endl;
		//Input Validation
		cin.clear();
		cin.ignore(200, '\n');

		cin >> option;
	}
	return option;
}

// Week 7 - Function 1 using the struct
// Collect information and store it in the structure
void userInput(AircraftObservation& aircraft)
{
	cout << "\nToday while you were outside, "
		<< "how many planes and helicopters did you see?"
		<< endl;

	cout << "Enter planes and helicopters "
		<< "(separated by a space): ";

	cin >> aircraft.planes >> aircraft.helicopters;

	while (cin.fail() ||
		aircraft.planes < 0 ||
		aircraft.helicopters < 0)
	{
		cin.clear();
		cin.ignore(200, '\n');

		cout << "Please enter two valid "
			<< "nonnegative numbers: ";

		cin >> aircraft.planes >> aircraft.helicopters;
	}

	cin.ignore(200, '\n');

	cout << "\nPlease enter your location: ";
	getline(cin, aircraft.location);

	cout << "How long were you outside "
		<< "(in hours, example 1.30)? ";

	cin >> aircraft.timeOutside;

	while (cin.fail() || aircraft.timeOutside < 0)
	{
		cin.clear();
		cin.ignore(200, '\n');

		cout << "Please enter a valid time: ";
		cin >> aircraft.timeOutside;
	}

	cin.ignore(200, '\n');
}

// Calculate total planes and helicopters
int calculation(AircraftObservation aircraft) {
	
	int total;

	total = aircraft.planes + aircraft.helicopters;

	return total;
}
// Week 6 - Store aircraft observations in an array
void collectObservations(int observations[], int size)
{
	for (int i = 0; i < size; i++)
	{
		cout << "Enter aircraft count for observation "
			<< i + 1 << ": ";
		cin >> observations[i];

		// Validate each entry
		while (cin.fail() || observations[i] < 0)
		{
			cin.clear();
			cin.ignore(200, '\n');

			cout << "Please enter 0 or a positive number: ";
			cin >> observations[i];
		}
	}
}

// Week 6 - Calculate the total from the array
int calculateObservationTotal(int observations[], int size)
{
	int sum = 0;

	for (int i = 0; i < size; i++)
	{
		sum = sum + observations[i];
	}

	return sum;
}

// Week 7 - Function 2 using the struct
// Display report and save it to a text file
void report(string name,
	AircraftObservation aircraft,
	int total,
	int observationTotal)
{
	cout << "\nWow " << name << "! You saw "
		<< aircraft.helicopters << " helicopters and "
		<< aircraft.planes << " planes in "
		<< aircraft.location << "." << endl;

	cout << "In total, you saw "
		<< total << " aircraft!" << endl;

	cout << fixed << setprecision(2);

	// Display report
	cout << "\n*-*-*-*- AIRCRAFT REPORT -*-*-*-*" << endl;

	cout << "User: " << name << endl;
	cout << "Location: " << aircraft.location << endl;
	cout << "Plane Count: " << aircraft.planes << endl;
	cout << "Helicopter Count: "
		<< aircraft.helicopters << endl;
	cout << "Total Aircraft Count: " << total << endl;
	cout << "Observation Total: "
		<< observationTotal << endl;
	cout << "Time Outside: "
		<< aircraft.timeOutside << " hours" << endl;

	cout << "*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*" << endl;

	// Save the report
	ofstream outData("report.txt", ios::app);

	if (outData)
	{
		outData << fixed << setprecision(2);

		outData << "\n*-*-*- AIRCRAFT REPORT -*-*-*"
			<< endl;

		outData << "User: " << name << endl;
		outData << "Location: " << aircraft.location << endl;
		outData << "Plane Count: "
			<< aircraft.planes << endl;
		outData << "Helicopter Count: "
			<< aircraft.helicopters << endl;
		outData << "Total Aircraft Count: "
			<< total << endl;
		outData << "Observation Total: "
			<< observationTotal << endl;
		outData << "Time Outside: "
			<< aircraft.timeOutside << " hours"
			<< endl;

		outData << "*-*-*-*-*-*-*-*-*-*-*-*-*" << endl;

		outData.close();

		cout << "\nReport saved to report.txt" << endl;
	}
	else
	{
		cout << "Unable to save report." << endl;
	}
}


//main Function
int main()
{
	//Declare Local Variables
	string location, name;
	int helicopters, planes, total, option;
	double time;

	// Week 7 - Local variable of the struct type
	AircraftObservation aircraft;


	// Week 6 - Store three aircraft observations
	int observations[3] = { 0, 0, 0 };

	//Call Banner Function
	name = banner();

	//Do..while loop
	//While exit(3) is not selected the program will ask for input/will run.
	do {
		//Call Menu function
		option = menu();

		//Uses each case depending on the users input.
		switch (option)
		{
		case 1: {// Week 7 - Collect data using struct
			userInput(aircraft);

			// Calculate total aircraft
			total = calculation(aircraft);


			// Week 6 - Fill the aircraft observations array
			collectObservations(observations, 3);

			// Week 6 - Calculate and display the array total
			int observationTotal = calculateObservationTotal(observations, 3);

			cout << "Total aircraft across all 3 observations: "
				<< observationTotal << endl;


			// Week 7 - Report uses struct
			report(name, aircraft, total, observationTotal);

			// Original compound conditional
			if (aircraft.timeOutside >= 1.30 &&
				total >= 15)
			{
				cout << "Wow! You were outside for "
					<< aircraft.timeOutside
					<< " hours and saw "
					<< total
					<< " planes and helicopters."
					<< endl;
			}
			else
			{
				cout << "Nice! You saw a few planes "
					<< "and helicopters during your "
					<< "observation."
					<< endl;
			}

			//If there are less helicopters than planes or more than 15 total aircraft output heavy traffic message else output light message.
			// Week 6 - Use enum to determine aircraft traffic
			TrafficLevel traffic;

			if (total >= 15)
				traffic = HEAVY;
			else if (total >= 5)
				traffic = MODERATE;
			else
				traffic = LIGHT;

			switch (traffic)
			{
			case LIGHT:
				cout << "Nice! Traffic seemed light today." << endl;
				break;

			case MODERATE:
				cout << "You saw moderate aircraft traffic today." << endl;
				break;

			case HEAVY:
				cout << "You saw heavy aircraft traffic today!" << endl;
				break;
			}
			break;
		}
		case 2: // Instructions
			cout << "Instructions:" << endl;
			cout << "Enter the count of planes and helicopters that you observed. Make sure to enter planes first and then helicopters after with a SPACE inbetween the two numbers. " << endl;
			cout << "Then enter your current city/location(With no spaces), followed by how long you were outside for. In hours(e.g. 1.30)" << endl;
			cout << "Thats all the info that you need to input your report will generate after that!!" << endl;
			// Week 6 - Observation instructions
			cout << "\nAdditional Observations:" << endl;
			cout << "Enter the number of aircraft seen during three "
				<< "separate observation periods." << endl;
			cout << "These counts are added together and shown separately "
				<< "from your original plane and helicopter total." << endl;
			break;
		case 3: // Exit
			cout << "Goodbye, " << name << "!" << endl;
			break;
		}
	} while (option != 3); //While option 3 is NOT chosen run program.
	return 0; //Exits program.
}