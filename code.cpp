#include <iostream>
#include <string>
#include <fstream>
#include <cctype>
#include <limits>

using namespace std;

const int MAX_STUDENTS = 50;
const int MAX_DAYS = 30;
int RollNumbers[MAX_STUDENTS];
string Names[MAX_STUDENTS];
int Marks[MAX_STUDENTS][3];
float Averages[MAX_STUDENTS];
char Grades[MAX_STUDENTS];
bool Attendance[MAX_STUDENTS][MAX_DAYS];
int TotalAttendanceDays = 0;

int StudentCount = 0;
float TotalMarks[MAX_STUDENTS];
bool AttendanceMarked[MAX_DAYS];
float AttendancePercentage[MAX_STUDENTS];

//////////////////////////////////////////////////FUNCTIONS THAT ARE GOING TO BE REPEATED THROUGHOUT AKA HELPER FUNCTIONS//////////////////////////////////////////////////

////////////////////to check if a text is numbers only or not////////////////////
bool isnumber(string text)
{
	for (char c : text) 
	{
		if (!(isdigit(c)))
		{
			cout << "\nEnter numbers only.\n";
			return false;
		}
	}
	return true;
}

////////////////////to check if a text is letters only or not with the exception of hypen and spaces////////////////////
bool isletter(string text)
{
	if (text.empty())
		return false;

	for (char c : text)
	{
		if (!isalpha(c) && c != ' ' && c != '-')
		{
			cout << "\nEnter letters, spaces, or hyphens only.\n";
			return false;
		}
	}
	return true;
}

////////////////////converting a string input to all upper case////////////////////
void changetouppercase(string& text)
{
	for (char& c : text)
		c = toupper((c));
}

////////////////////checking if there is any student data recorded in system or not////////////////////
bool anystudentadded(string outputtext)                                  
{
	if (StudentCount == 0)
	{
		cout << endl << outputtext << endl;
		return false;
	}
	return true;
}

////////////////////checking if attendance for any day is recorded or not////////////////////
bool anyattendancemarked()
{
	if (TotalAttendanceDays == 0)
	{
		cout << "\nNo attendance has been recorded yet.\n";
		return false;
	}
	return true;
}

////////////////////entering roll number while ensuring validation checks////////////////////
int enterrollnum(string outputtext)
{
	string tryagain, rollno;

	while (true)                                 
	{
		cout << endl << outputtext;
		cin >> rollno;

		if (!isnumber(rollno))
			continue;

		int rollnum = stoi(rollno);

		for (int i = 0; i < StudentCount; i++)
		{
			if (rollnum == RollNumbers[i])
				return i;
		}

		cout << "\nRoll Number not found.\n"
			 << "\nWould you like to enter a different Roll Number?: ";

		while (true)
		{
			cin >> tryagain;
			changetouppercase(tryagain);

			if (tryagain == "YES")
				break;

			else if (tryagain == "NO")
				return -1;

			else
			{
				cout << "\nPlease enter either yes or no: ";
				continue;
			}
		}
	}
}

////////////////////entering marks while ensuring validation checks////////////////////
void entermarks(int indexrow, int indexcol, int subjectnum)
{
	string marks;

	while (true) 
	{
		cout << "\nEnter marks of Subject " << subjectnum << ": ";
		cin >> marks;


		if (!isnumber(marks))                //if not nummber, taking input again
			continue;

		int subjectmarks = stoi(marks);

		if (subjectmarks >= 0 && subjectmarks <= 100)                       //validating range.
		{
			Marks[indexrow][indexcol] = subjectmarks;                    //storing marks.
			return;
		}
		cout << "\nEnter marks in range 0 to 100.\n";
	}
}

////////////////////celculating result through average////////////////////
void calculatingresult(int index)                                         //storing grade.
{
	float average, totalmarks = 0;

	for (int i = 0; i <= 2; i++)                                                //calculating total marks.
	{
		totalmarks += Marks[index][i];
	}
	TotalMarks[index] = totalmarks;

	average = TotalMarks[index] / 3;                                   //storing average.
	Averages[index] = average;

	if (average >= 85) {                                      
		Grades[index] = 'A';
	}
	else if (average >= 75) {
		Grades[index] = 'B';
	}
	else if (average >= 65) {
		Grades[index] = 'C';
	}
	else if (average >= 55) {
		Grades[index] = 'D';
	}
	else if (average >= 50) {
		Grades[index] = 'E';
	}
	else {
		Grades[index] = 'F';
	}
}

//////////////////////////////////////////////////ADDING A NEW STUDENT//////////////////////////////////////////////////
void addstudent()
{
	if (StudentCount >= 50)
	{
		cout << "\nNo more student entries possible.\n";
		return;
	}
	
	cout << "\n----------ADDING STUDENT NO." << StudentCount + 1 <<"----------\n";

	string name, rollno;
	float marks1, marks2, marks3;
	bool same = true;
	cin.ignore(numeric_limits<streamsize>::max(), '\n');

	while (true)
	{
		cout << "\nEnter Student Name: ";               //entering name
		getline(cin, Names[StudentCount]);
		changetouppercase(Names[StudentCount]);

		if (!isletter(Names[StudentCount]))
			continue;
		break;
	}

	while (same == true)                         //entering roll number
	{
		cout << "\nEnter Roll Number: ";
		cin >> rollno;

		if (!isnumber(rollno))
			continue;

		int rollnum = stoi(rollno);

		same = false;

		for (int i = 0; i < StudentCount; i++)                  //validating whether the roll no. input is unique or not.
		{
			if (rollnum == RollNumbers[i])
			{
				cout << "\nRoll Number already exists.\n";
				same = true;
				break;
			}
		}
		if (same == false)                                         //storing roll number.
			RollNumbers[StudentCount] = rollnum;
	}

	entermarks(StudentCount, 0, 1);                           //entering marks of subject 1
	entermarks(StudentCount, 1, 2);                           //entering marks of subject 2
	entermarks(StudentCount, 2, 3);                           //entering marks of subject 3

	calculatingresult(StudentCount);                   //calculating result

	StudentCount++;             //incrementing number of students added
}

//////////////////////////////////////////////////DISPLAYING STUDENT DATA//////////////////////////////////////////////////
void displaystudentdata()
{
	if (anystudentadded("No student data recorded to display."))
	{
		cout << "\n----------DISPLAYING STUDENT DATA----------\n";

		for (int i = 0; i < StudentCount; i++)
		{
			cout << "\n------Student " << i + 1 << "------\n";

			cout << "\n\nRoll Number: " << RollNumbers[i]
				<< "\n\nName: " << Names[i]
				<< "\n\nMarks in Subject 1: " << Marks[i][0]
				<< "\n\nMarks in Subject 2: " << Marks[i][1]
				<< "\n\nMarks in Subject 3: " << Marks[i][2]
				<< "\n\nTotal Marks: " << TotalMarks[i]
				<< "\n\nAverage Marks: " << Averages[i]
				<< "\n\nGrade: " << Grades[i]
				<< "\n\nAttendance %: " << AttendancePercentage[i] << endl;
		}
	}
}

//////////////////////////////////////////////////SEARCH A STUDENT'S DATA BY ROLL NUMBER//////////////////////////////////////////////////
void searchstudent()
{
	if (anystudentadded("No student entry recorded in system to display."))
	{
		int index = enterrollnum("Enter roll number of student whose data you wish to acquire: ");

		if (index == -1)
		{
			cout << "\nStudent not found.\n";
			return;
		}

		cout << "\n----------DISPLAYING DATA OF ROLL NUMBER " << RollNumbers[index] << "----------\n";

		cout << "\n\nName: " << Names[index]
			<< "\n\nMarks in Subject 1: " << Marks[index][0]
			<< "\n\nMarks in Subject 2: " << Marks[index][1]
			<< "\n\nMarks in Subject 3: " << Marks[index][2]
			<< "\n\nTotal Marks: " << TotalMarks[index]
			<< "\n\nAverage Marks: " << Averages[index]
			<< "\n\nGrade: " << Grades[index]
			<< "\n\nAttendance %: " << AttendancePercentage[index] << endl;
	}
}

//////////////////////////////////////////////////UPDATING STUDENT MARKS//////////////////////////////////////////////////
void updatemarks()
{
	if (anystudentadded("No student marks in system to update."))
	{   
		cout << "\n----------UPDATING STUDENT MARKS----------\n";

		int index = enterrollnum("Enter roll number of student whose marks you want to update: ");

		if (index == -1)
		{
			cout << "\nNoted.\n";
			return;
		}
		

		entermarks(index, 0, 1);                           //entering marks of subject 1
		entermarks(index, 1, 2);                           //entering marks of subject 2
		entermarks(index, 2, 3);                           //entering marks of subject 3

		calculatingresult(index);
	}
}

//////////////////////////////////////////////////DELETING STUDENT RECORD//////////////////////////////////////////////////
void deletestudent()
{
	if (anystudentadded("No student entry recorded in system to display."))
	{
		int rollindex = enterrollnum("Enter roll number of student whose record you wish to delete: ");

		if (rollindex == -1)
		{
			cout << "\nNo record of student with this roll number found.\n";
			return;
		}

		cout << "\n----------DELETING STUDENT RECORD OF ROLL NUMBER " << RollNumbers[rollindex] << "----------\n";

		for (int i = rollindex; i < StudentCount - 1; i++)
		{
			RollNumbers[i] = RollNumbers[i + 1];

			Names[i] = Names[i + 1];

			for (int j = 0; j <= 2; j++)
				Marks[i][j] = Marks[i + 1][j];

			TotalMarks[i] = TotalMarks[i + 1];

			Averages[i] = Averages[i + 1];

			Grades[i] = Grades[i + 1];

			for (int k = 0; k < TotalAttendanceDays; k++)
				Attendance[i][k] = Attendance[i + 1][k];

			AttendancePercentage[i] = AttendancePercentage[i + 1];
		}

		StudentCount--;

		cout << "\nStudent record deleted.\n";

	}
}

//////////////////////////////////////////////////DISPLAYING TOP 3 STUDENTS//////////////////////////////////////////////////
void top3students()
{
	if (StudentCount < 3)
	{
		cout << "\nLess than 3 students. Cannot display Top 3.\n";
		return;
	}
	
	int TempIndex[MAX_STUDENTS];

	for (int i = 0; i < StudentCount; i++)
		TempIndex[i] = i;

	for (int i = 0; i < StudentCount - 1; i++)
	{
		for (int j = 0; j < StudentCount - i - 1; j++)
		{
			if (Averages[j] < Averages[j + 1])
			{
				int temp = TempIndex[j];
				TempIndex[j] = TempIndex[j + 1];
				TempIndex[j + 1] = temp;
			}
		}
	}

	cout << "\n----------DISPLAYING TOP 3 STUDENTS----------\n";

	for (int k = 0; k < 3; k++)
	{
		cout << "------Student at Position " << (k + 1) << "------\n";
		int index = TempIndex[k];

		cout << "\nName: " << Names[index] << endl;
		cout << "\nRoll Number: " << RollNumbers[index] << endl;
		cout << "\nTotal Marks: " << TotalMarks[index] << endl;
		cout << "\nAverage: " << Averages[index] << endl;
		cout << "\nGrade: " << Grades[index] << endl;
	}
}

///////////////////////////////////////////////////DISPLAYING GRADE SUMMARY//////////////////////////////////////////////////
void gradecount()
{
	int CountGradeA = 0, CountGradeB = 0, CountGradeC = 0, CountGradeD = 0, CountGradeE = 0, CountGradeF = 0;

	if (anystudentadded("No grades recorded in system to count."))
	{
		cout << "\n----------GRADE SUMMARY----------\n";

		for (int i = 0; i < StudentCount; i++)
		{
			if (Grades[i] == 'A')
				CountGradeA++;
			else if (Grades[i] == 'B')
				CountGradeB++;
			else if (Grades[i] == 'C')
				CountGradeC++;
			else if (Grades[i] == 'D')
				CountGradeD++;
			else if (Grades[i] == 'E')
				CountGradeE++;
			else
				CountGradeF++;
		}

		cout << endl << CountGradeA << " students recieved A Grade.\n" << endl;
		cout << CountGradeB << " students recieved B Grade.\n" << endl;
		cout << CountGradeC << " students recieved C Grade.\n" << endl;
		cout << CountGradeD << " students recieved D Grade.\n" << endl;
		cout << CountGradeE << " students recieved E Grade.\n" << endl;
		cout << CountGradeF << " students recieved F Grade.\n" << endl;

		while (true)
		{
			string choice;
			cout << "Do you want the names of the students who failed?: ";
			cin >> choice;
			changetouppercase(choice);
			cout << endl;

			if (choice == "YES")
			{
				if (CountGradeF == 0)
				{
					cout << "No students failed.\n";
					break;
				}
				else
				{
					cout << "Names of students who recieved F grade and hence failed are: \n\n";
					for (int i = 0; i < StudentCount; i++)
					{
						if (Grades[i] == 'F')
							cout << Names[i] << endl << endl;;
					}
					break;
				}
		    }
			else if (choice == "NO")
			{
				cout << "Noted.\n";
				break;
			}

			else
				cout << "\nPlease enter either uppercase or lowercase yes or no.\n";
	    }
	}
}

//////////////////////////////////////////////////MARKING DAILY ATTENDANCE//////////////////////////////////////////////////
void markdailyattendance()
{
	if (TotalAttendanceDays >= MAX_DAYS)
	{
		cout << "\nAttendance for all 30 days has already been recorded.\n";
		return;
	}

	 if (anystudentadded("No student entries recorded to mark attendance."))
	 {
		cout << "\n----------Marking Attendance for Day " << (TotalAttendanceDays + 1) << "----------\n";

		for (int i = 0; i < StudentCount; i++)
		{
			cout << "\n Please enter P for present or A for absent.\n";

			string input;

			while (true)
			{
				cout << "\nAttendance of Roll Number " << RollNumbers[i] << " (" << Names[i] << ") for day " << TotalAttendanceDays + 1 << " is: ";

				cin >> input;

				if (input.length() != 1)
				{
					cout << "\nEnter ONE character only\n";
					continue;;
				}

				char attendance = toupper(input[0]);

				if (attendance == 'P')
				{
					Attendance[i][TotalAttendanceDays] = true;
					AttendanceMarked[TotalAttendanceDays] = true;
					break;
				}

				else if (attendance == 'A')
				{
					Attendance[i][TotalAttendanceDays] = false;
					AttendanceMarked[TotalAttendanceDays] = true;
					break;
				}

				else
					cout << "\nPlease enter valid characters only.\n";
			}
		}

		TotalAttendanceDays++;
		cout << "\nAttendance for day " << TotalAttendanceDays << " marked successfully.\n";	
	}	
}

//////////////////////////////////////////////////DISPLAYING ATTENDANCE OF STUDENT//////////////////////////////////////////////////
void displaystudentattendance()
{
	if (anyattendancemarked())
	{
		int index = enterrollnum("Enter roll number of student whose attendance you want to check: ");

		if (index == -1)
		{
			cout << "\nNoted.\n";
			return;
		}
		
		cout << "\n----------DISPLAYING STUDENT ATTENDANCE----------\n";

		cout << "\nAttendance for Roll Number " << RollNumbers[index] << " (" << Names[index] << "):\n";

		for (int i = 0; i < TotalAttendanceDays; i++)
		{
			cout << "\nAttendance for day " << (i + 1) << " is: ";

			if (Attendance[index][i])
				cout << "Present.\n";

			else
				cout << "Absent.\n";
		}
	}
}

//////////////////////////////////////////////////CREATING AN ATTENDANCE REPORT//////////////////////////////////////////////////
void attendancepercentagereport()
{
	if (anyattendancemarked())
	{
		cout << "\n----------Attendance Percentage Report----------\n";

		for (int i = 0; i < StudentCount; i++)
		{
			float PresentCount = 0.0;

			for (int j = 0; j < TotalAttendanceDays; j++)
			{
				if (Attendance[i][j])
					PresentCount++;
			}

			float attendancepercentage = (PresentCount / TotalAttendanceDays ) * 100.0;
			AttendancePercentage[i] = attendancepercentage;

			cout << "\nAttendance percentage of " << RollNumbers[i] << " (" << Names[i] << ") is: " 
				 << attendancepercentage << "%.\n";

			if (attendancepercentage < 75)
				cout << "LOW ATTENDANCE. \n";

			cout << endl;
		}
	}
}

//////////////////////////////////////////////////CHECKING ATTENDANCE OF A PARTICULAR DAY//////////////////////////////////////////////////
void checkattendanceforday()
{
	if (anyattendancemarked())
	{
		string day;

		while (true)
		{
			cout << "\nEnter day number to check from 1 to 30: ";
			cin >> day;

			if (!isnumber(day))                //if not nummber, taking input again
				continue;

			if (stoi(day) < 1 || stoi(day) > 30)
			{
				cout << "Invalid day number!\n";
				return;
			}

			cout << "\n----------CHECKING ATTENDANCE FOR DAY " << day << "----------\n";

			if (AttendanceMarked[stoi(day) - 1])
				cout << "\nAttendance for day " << day << "has been marked.\n\n";


			else
				cout << "\nAttendance for " << day << " has not been marked yet.\n\n";

			break;

		}
	}
}

//////////////////////////////////////////////////UPDATING ATTENDANCE OF A PARTICULAR DAY//////////////////////////////////////////////////
void updateattendanceofstudent()
{
	if (!anyattendancemarked())
		return;

	int index = enterrollnum("Enter roll number of student whose attendance you want to update: ");
	if (index == -1)
	{
		cout << "\nNoted.\n";
		return;
	}

	string day;

	while (true)
	{

		string input;

		cout << "\nEnter day number to update attendance (1 to " << TotalAttendanceDays << "): ";
		cin >> day;

		if (!isnumber(day))
			continue;

		int daynum = stoi(day);

		if (daynum < 1 || daynum > TotalAttendanceDays)
		{
			cout << "\nInvalid day number!\n";
			continue;
		}

		cout << "\nUpdated Attendance of Roll Number " << RollNumbers[index] << " (" << Names[index] << ") for day " << daynum << " is: ";

		cin >> input;

		if (input.length() != 1)
		{
			cout << "\nEnter ONE character only\n";
			continue;;
		}

		char newattendance = toupper(input[0]);

		if (newattendance == 'P')
		{
			Attendance[index][daynum - 1] = true;
			AttendanceMarked[TotalAttendanceDays] = true;
			break;
		}

		else if (newattendance == 'A')
		{
			Attendance[index][daynum - 1] = false;
			AttendanceMarked[daynum - 1] = true;
			break;
		}

		else
			cout << "\nPlease enter valid characters only.\n";
	}
}



//////////////////////////////////////////////////EXPORTING ATTENDANCE AND RESULT SUMMARY TO A TEXT FILE//////////////////////////////////////////////////
void exportattendanceandresult()
{
	if (anystudentadded("No entries recorded to export in file.\n"))
	{
		ofstream file("Student_Report.txt");
		if (!file)
		{
			cout << "File could not be created!\n";
			return;
		}

		file << "\n----------STUDENT ATTENDANCE AND RESULT SUMMARY----------\n";

		for (int i = 0; i < StudentCount; i++)
		{
			file << "Name: " << Names[i] << endl;
			file << "Roll No: " << RollNumbers[i] << endl;
			file << "Marks in Subject 1: " << Marks[i][0] << endl;
			file << "Marks in Subject 2: " << Marks[i][1] << endl;
			file << "Marks in Subject 3: " << Marks[i][2] << endl;
			file << "Total: " << TotalMarks[i] << endl;
			file << "Average: " << Averages[i] << endl;
			file << "Grade: " << Grades[i] << endl;
			file << "Attendance Percentage: " << AttendancePercentage[i] << "%\n";
			file << "---------------------------------------------\n\n";
		}

		file.close();

		cout << "\nStudent Report exported successfully to Student_Report.txt\n";
	}
}

//////////////////////////////////////////////////UPDATE STUDENT NAME//////////////////////////////////////////////////
void updatename()
{
	if (anystudentadded("No student names in system to update."))
	{
		cout << "\n----------UPDATING STUDENT NAMES----------\n";

		int index = enterrollnum("Enter roll number of student whose name you want to update: ");
		if (index == -1)
			cout << "\nNoted.\n";

		else
		{
			std::cin.ignore(numeric_limits<streamsize>::max(), '\n');
			while (true)
			{
				cout << "\nEnter updated Student Name: ";
				getline(std::cin, Names[index]);

				if (!isletter(Names[index]))
					continue;
				break;
			}
		}
	}
}

//////////////////////////////////////////////////UPDATE STUDENT ROLL NUMBER//////////////////////////////////////////////////
void updaterollnumber()
{
	if (anystudentadded("No student entries in system to update roll number."))
	{
		cout << "\n----------UPDATING STUDENT ROLL----------\n";

		int index = enterrollnum("Enter current roll number of student whose roll you want to update: ");
		if (index == -1)
			cout << "\nNoted.\n";

		else
		{
			bool same = true;
			string rollno;

			while (same == true)                         //entering roll number
			{
				cout << "\nEnter new Roll Number: ";
				cin >> rollno;

				if (!isnumber(rollno))
					continue;

				same = false;

				for (int i = 0; i < StudentCount; i++)                  //validating whether the roll no. input is unique or not.
				{
					if (stoi(rollno) == RollNumbers[i])
					{
						cout << "\nRoll Number already exists.\n";
						same = true;
						break;
					}
				}
				if (same == false)                                         //storing roll number.
					RollNumbers[index] = stoi(rollno);
			}
		}
	}
}

//////////////////////////////////////////////////TAKING INPUT FROM USER TO CALL FUNCTIONS//////////////////////////////////////////////////
void menu()
{
	string choice;

	while (true)
	{
		cout << "\n==========================================\n";
		cout << "      STUDENT MANAGEMENT SYSTEM\n";
		cout << "==========================================\n";
		cout << "1. Add New Student\n";
		cout << "2. Display All Students\n";
		cout << "3. Search Student by Roll Number\n";
		cout << "4. Update Marks of a Student\n";
		cout << "5. Update Name of a Student\n";
		cout << "6. Update Roll Number of a Student\n";
		cout << "7. Delete Student Record\n";
		cout << "8. Show Top 3 Students\n";
		cout << "9. Pass/Fail Summary\n";
		cout << "10. Mark Daily Attendance\n";
		cout << "11. Check Attendance for a Particular Day\n";
		cout << "12. Update Attendance of a Student\n";
		cout << "13. Display Attendance of a Student\n";
		cout << "14. Attendance Percentage Report\n";
		cout << "15. Export Attendance & Result Summary to File\n";
		cout << "16. Exit\n";
		cout << "-----------------------------------------------------\n";
		cout << "\nEnter your choice: ";

		cin >> choice;
		if (!isnumber(choice))
		{
			cout << "\nInvalid input! Please enter a number from 1 to 16.\n";
			continue;
		}

		cout << endl;

		switch (stoi(choice))
		{
		case 1:
			addstudent();
			break;

		case 2:
			displaystudentdata();
			break;

		case 3:
			searchstudent();
			break;

		case 4:
			updatemarks();
			break;

		case 5:
			updatename();
			break;

		case 6:
			updaterollnumber();
			break;

		case 7:
			deletestudent();
			break;

		case 8:
			top3students();
			break;

		case 9:
			gradecount();
			break;

		case 10:
			markdailyattendance();
			break;

		case 11:
			checkattendanceforday();
			break;

		case 12:
			updateattendanceofstudent();
			break;

		case 13:
			displaystudentattendance();
			break;

		case 14:
			attendancepercentagereport();
			break;

		case 15:
			exportattendanceandresult();
			break;

		case 16:
			cout << "Exiting program.\n";
			return;

		default:
			cout << "Invalid choice! Please select choice from 1 to 16.\n";
		}
	}
}


void main()
{
	menu();
}

