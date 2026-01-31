#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

const int MAX_LENGTH = 100;
const int MAX_QUESTIONS = 10;
const int MAX_OPTIONS = 4;
const int MAX_INTERVIEW_QUESTIONS = 7;
const int MAX_CADETS = 100;

struct Biodata {
    char name[MAX_LENGTH];
    int age;
    char address[MAX_LENGTH];
    char phoneNumber[MAX_LENGTH];
    char familyBackground[MAX_LENGTH];
};

struct MCQTest {
    char questions[MAX_QUESTIONS][MAX_LENGTH];
    char options[MAX_QUESTIONS][MAX_OPTIONS][MAX_LENGTH];
    int correctAnswers[MAX_QUESTIONS];
    int userAnswers[MAX_QUESTIONS];
    int questionCount;
};

struct PhysicalTest {
    int runningTime;
    int pushUps;
    int sitUps;
};

struct MedicalTest {
    char eyesight[MAX_LENGTH];
    int bloodPressure;
    char bloodGroup[MAX_LENGTH];
};

struct Interview {
    char questions[MAX_INTERVIEW_QUESTIONS][MAX_LENGTH];
    char responses[MAX_INTERVIEW_QUESTIONS][MAX_LENGTH];
    int questionCount;
};

struct CadetRecord {
    Biodata biodata;
    MCQTest mcqTest;
    PhysicalTest physicalTest;
    MedicalTest medicalTest;
    Interview interview;
};

void fillBiodata(Biodata &biodata) {
    cout << "Enter your name: ";
    cin.getline(biodata.name, MAX_LENGTH);
    cout << "Enter your age: ";
    cin >> biodata.age;
    cin.ignore();
    cout << "Enter your address: ";
    cin.getline(biodata.address, MAX_LENGTH);
    cout << "Enter your phone number: ";
    cin.getline(biodata.phoneNumber, MAX_LENGTH);
    cout << "Enter your family background: ";
    cin.getline(biodata.familyBackground, MAX_LENGTH);
}

void displayBiodata(const Biodata &biodata) {
    cout << "Name: " << biodata.name << endl;
    cout << "Age: " << biodata.age << endl;
    cout << "Address: " << biodata.address << endl;
    cout << "Phone Number: " << biodata.phoneNumber << endl;
    cout << "Family Background: " << biodata.familyBackground << endl;
}

void addQuestion(MCQTest &mcqTest, const char* question, const char opts[MAX_OPTIONS][MAX_LENGTH], int correctAnswer) {
    strcpy(mcqTest.questions[mcqTest.questionCount], question);
    for (int i = 0; i < MAX_OPTIONS; i++) {
        strcpy(mcqTest.options[mcqTest.questionCount][i], opts[i]);
    }
    mcqTest.correctAnswers[mcqTest.questionCount] = correctAnswer;
    mcqTest.questionCount++;
}

void takeTest(MCQTest &mcqTest) {
    for (int i = 0; i < mcqTest.questionCount; i++) {
        cout << "Q" << i + 1 << ": " << mcqTest.questions[i] << endl;
        for (int j = 0; j < MAX_OPTIONS; j++) {
            cout << j + 1 << ": " << mcqTest.options[i][j] << endl;
        }
        cout << "Your Answer: ";
        cin >> mcqTest.userAnswers[i];
    }
}

int getScore(const MCQTest &mcqTest) {
    int correctCount = 0;
    for (int i = 0; i < mcqTest.questionCount; i++) {
        if (mcqTest.userAnswers[i] == mcqTest.correctAnswers[i]) {
            correctCount++;
        }
    }
    return correctCount;
}

void displayResults(const MCQTest &mcqTest) {
    int correctCount = getScore(mcqTest);
    cout << "MCQ Test Result: " << correctCount << "/" << mcqTest.questionCount << " correct" << endl;
}

int isRecommendedMCQ(const MCQTest &mcqTest) {
    int correctCount = getScore(mcqTest);
    return (correctCount >= (mcqTest.questionCount / 2.0));
}

void takePhysicalTest(PhysicalTest &physicalTest) {
    cout << "Enter running time (in minutes): ";
    cin >> physicalTest.runningTime;
    cout << "Enter number of push-ups: ";
    cin >> physicalTest.pushUps;
    cout << "Enter number of sit-ups: ";
    cin >> physicalTest.sitUps;
}

void displayPhysicalTest(const PhysicalTest &physicalTest) {
    cout << "Running Time: " << physicalTest.runningTime << " minutes" << endl;
    cout << "Push-Ups: " << physicalTest.pushUps << endl;
    cout << "Sit-Ups: " << physicalTest.sitUps << endl;
}

int isRecommendedPhysical(const PhysicalTest &physicalTest) {
    return (physicalTest.runningTime >=8 );
}

void takeMedicalTest(MedicalTest &medicalTest) {
    cout << "Enter eyesight (e.g. 6/6): ";
    cin.ignore();
    cin.getline(medicalTest.eyesight, MAX_LENGTH);
    cout << "Enter blood pressure: ";
    cin >> medicalTest.bloodPressure;
    cin.ignore();
    cout << "Enter blood group: ";
    cin.getline(medicalTest.bloodGroup, MAX_LENGTH);
}

void displayMedicalTest(const MedicalTest &medicalTest) {
    cout << "Eyesight: " << medicalTest.eyesight << endl;
    cout << "Blood Pressure: " << medicalTest.bloodPressure << endl;
    cout << "Blood Group: " << medicalTest.bloodGroup << endl;
}

int isRecommendedMedical(const MedicalTest &medicalTest) {
    return (strcmp(medicalTest.eyesight, "6/6") == 0 || strcmp(medicalTest.eyesight, "6/5") == 0);
}

void addInterviewQuestion(Interview &interview, const char* question) {
    strcpy(interview.questions[interview.questionCount], question);
    interview.questionCount++;
}

void conductInterview(Interview &interview) {
    for (int i = 0; i < interview.questionCount; i++) {
        cout << "Q" << i + 1 << ": " << interview.questions[i] << endl;
        cout << "Your Response: ";
        cin.ignore();
        cin.getline(interview.responses[i], MAX_LENGTH);
    }
}

void displayInterview(const Interview &interview) {
    for (int i = 0; i < interview.questionCount; i++) {
        cout << "Q" << i + 1 << ": " << interview.questions[i] << endl;
        cout << "Response: " << interview.responses[i] << endl;
    }
}

void saveToFile(const CadetRecord &cadetRecord) {
    ofstream outFile("results.txt", ios::app);  

    outFile << "Biodata Details:\n";
    outFile << "Name: " << cadetRecord.biodata.name << endl;
    outFile << "Age: " << cadetRecord.biodata.age << endl;
    outFile << "Address: " << cadetRecord.biodata.address << endl;
    outFile << "Phone Number: " << cadetRecord.biodata.phoneNumber << endl;
    outFile << "Family Background: " << cadetRecord.biodata.familyBackground << endl;

    outFile << "\nMCQ Test Results:\n";
    int correctCount = getScore(cadetRecord.mcqTest);
    outFile << "Result: " << correctCount << "/" << cadetRecord.mcqTest.questionCount << " correct" << endl;

    outFile << "\nPhysical Test Details:\n";
    outFile << "Running Time: " << cadetRecord.physicalTest.runningTime << " minutes" << endl;
    outFile << "Push-Ups: " << cadetRecord.physicalTest.pushUps << endl;
    outFile << "Sit-Ups: " << cadetRecord.physicalTest.sitUps << endl;

    outFile << "\nMedical Test Details:\n";
    outFile << "Eyesight: " << cadetRecord.medicalTest.eyesight << endl;
    outFile << "Blood Pressure: " << cadetRecord.medicalTest.bloodPressure << endl;
    outFile << "Blood Group: " << cadetRecord.medicalTest.bloodGroup << endl;

    outFile << "\nInterview Questions and Responses:\n";
    for (int i = 0; i < cadetRecord.interview.questionCount; i++) {
        outFile << "Q" << i + 1 << ": " << cadetRecord.interview.questions[i] << endl;
        outFile << "Response: " << cadetRecord.interview.responses[i] << endl;
    }

    if (isRecommendedMCQ(cadetRecord.mcqTest) && isRecommendedPhysical(cadetRecord.physicalTest) && isRecommendedMedical(cadetRecord.medicalTest)) {
        outFile << "\nResult: Cadet is recommended." << endl;
    } else {
        outFile << "\nResult: Cadet is not recommended." << endl;
    }

    outFile << "\n----------------------\n";
    outFile.close();
}

void showPreviousRecords() {
    ifstream inFile("results.txt");
    if (!inFile) {
        cout << "No previous records found." << endl;
        return;
    }

    string line;
    while (getline(inFile, line)) {
        cout << line << endl;
    }
    inFile.close();
}

void showMenu() {
    cout << "Cadet Assessment System Menu" << endl;
    cout << "1. Fill Biodata" << endl;
    cout << "2. Take MCQ Test" << endl;
    cout << "3. Take Physical Test" << endl;
    cout << "4. Take Medical Test" << endl;
    cout << "5. Conduct Interview" << endl;
    cout << "6. Display Results" << endl;
    cout << "7. Save Results to File" << endl;
    cout << "8. Show Previous Records" << endl;
    cout << "9. Exit" << endl;
    cout << "Enter your choice: ";
}

int main() {
	
	
	cout<<"***************************************************************************************************************"<<endl;
	cout<<"                                     Army Initial Test Managment System"<<endl;
	cout<<"***************************************************************************************************************"<<endl;
	cout<<"                                               Team Members Name"<<endl;
	cout<<"***************************************************************************************************************"<<endl;
	cout<<"                    AALIYAN ALI             Farooq Ul Hassan      Jaffer Raza"<<endl;
	cout<<"                    24-ARID-725             24-ARID-745           24-ARID-766       "<<endl;
	cout<<"**************************************************************************************************************"<<endl;                                                               
	
	
	
	
	
	
	
    CadetRecord cadetRecord;
    int choice;
    int biodataFilled = 0;
    int mcqTestTaken = 0;
    int physicalTestTaken = 0;
    int medicalTestTaken = 0;
    int interviewConducted = 0;

    do {
        showMenu();
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1:
                cout << "Filling Biodata Form:" << endl;
                fillBiodata(cadetRecord.biodata);
                biodataFilled = 1;
                break;
            case 2:
                if (biodataFilled) {
                    cadetRecord.mcqTest.questionCount = 0;
                    {
                        char options1[MAX_OPTIONS][MAX_LENGTH] = {"Muhammad Ali Jinnah", "Liaquat Ali Khan", "Ayub Khan", "Zia-ul-Haq"};
                        addQuestion(cadetRecord.mcqTest, "Who was the first Governor-General of Pakistan?", options1, 1);

                        char options2[MAX_OPTIONS][MAX_LENGTH] = {"1947", "1956", "1962", "1973"};
                        addQuestion(cadetRecord.mcqTest, "When did Pakistan become a republic?", options2, 2);

                        char options3[MAX_OPTIONS][MAX_LENGTH] = {"299,792 km/s", "150,000 km/s", "300,000 km/s", "200,000 km/s"};
                        addQuestion(cadetRecord.mcqTest, "What is the speed of light?", options3, 3);

                        char options4[MAX_OPTIONS][MAX_LENGTH] = {"Volt", "Ohm", "Ampere", "Watt"};
                        addQuestion(cadetRecord.mcqTest, "What is the unit of electric current?", options4, 3);

                        char options5[MAX_OPTIONS][MAX_LENGTH] = {"3.14", "3.14159", "22/7", "Both A and B"};
                        addQuestion(cadetRecord.mcqTest, "What is the value of pi?", options5, 2);

                        char options6[MAX_OPTIONS][MAX_LENGTH] = {"x", "2x", "x^2", "1/x"};
                        addQuestion(cadetRecord.mcqTest, "What is the derivative of x^2?", options6, 2);

                        char options7[MAX_OPTIONS][MAX_LENGTH] = {"Berlin", "Paris", "Rome", "Madrid"};
                        addQuestion(cadetRecord.mcqTest, "What is the capital of France?", options7, 2);

                        char options8[MAX_OPTIONS][MAX_LENGTH] = {"Mark Twain", "Charles Dickens", "Harper Lee", "Jane Austen"};
                        addQuestion(cadetRecord.mcqTest, "Who wrote 'To Kill a Mockingbird'?", options8, 3);

                        char options9[MAX_OPTIONS][MAX_LENGTH] = {"1940", "1950", "1945", "1970"};
                        addQuestion(cadetRecord.mcqTest, "When did World War II end?", options9, 3);

                        char options10[MAX_OPTIONS][MAX_LENGTH] = {"11", "12", "14", "18"};
                        addQuestion(cadetRecord.mcqTest, "How many players are there in a football team?", options10, 1);
                    }

                    cout << "\nStarting MCQ Test:" << endl;
                    takeTest(cadetRecord.mcqTest);
                    mcqTestTaken = 1;
                } else {
                    cout << "Please fill the biodata first." << endl;
                }
                break;
            case 3:
                if (biodataFilled) {
                    cout << "\nStarting Physical Test:" << endl;
                    takePhysicalTest(cadetRecord.physicalTest);
                    physicalTestTaken = 1;
                } else {
                    cout << "Please fill the biodata first." << endl;
                }
                break;
            case 4:
                if (biodataFilled) {
                    cout << "\nStarting Medical Test:" << endl;
                    takeMedicalTest(cadetRecord.medicalTest);
                    medicalTestTaken = 1;
                } else {
                    cout << "Please fill the biodata first." << endl;
                }
                break;
            case 5:
                if (biodataFilled) {
                    cadetRecord.interview.questionCount = 0;
                    addInterviewQuestion(cadetRecord.interview, "Tell us about yourself.");
                    addInterviewQuestion(cadetRecord.interview, "Why do you want to join the army?");
                    addInterviewQuestion(cadetRecord.interview, "What are your strengths and weaknesses?");
                    addInterviewQuestion(cadetRecord.interview, "Describe a challenging situation you faced and how you handled it.");
                    addInterviewQuestion(cadetRecord.interview, "How do you handle stress and pressure?");
                    addInterviewQuestion(cadetRecord.interview, "Where do you see yourself in five years?");
                    addInterviewQuestion(cadetRecord.interview, "Do you have any questions for us?");

                    cout << "\nConducting Interview:" << endl;
                    conductInterview(cadetRecord.interview);
                    interviewConducted = 1;
                } else {
                    cout << "Please fill the biodata first." << endl;
                }
                break;
            case 6:
                if (biodataFilled) {
                    cout << "\n--- Test Results ---\n" << endl;

                    cout << "Biodata Details:" << endl;
                    displayBiodata(cadetRecord.biodata);
                    cout << endl;

                    if (mcqTestTaken) {
                        displayResults(cadetRecord.mcqTest);
                        cout << endl;
                    } else {
                        cout << "MCQ Test not taken yet." << endl;
                    }

                    if (physicalTestTaken) {
                        cout << "Physical Test Details:" << endl;
                        displayPhysicalTest(cadetRecord.physicalTest);
                        cout << endl;
                    } else {
                        cout << "Physical Test not taken yet." << endl;
                    }

                    if (medicalTestTaken) {
                        cout << "Medical Test Details:" << endl;
                        displayMedicalTest(cadetRecord.medicalTest);
                        cout << endl;
                    } else {
                        cout << "Medical Test not taken yet." << endl;
                    }

                    if (interviewConducted) {
                        cout << "Interview Questions and Responses:" << endl;
                        displayInterview(cadetRecord.interview);
                        cout << endl;
                    } else {
                        cout << "Interview not conducted yet." << endl;
                    }

                    if (mcqTestTaken && physicalTestTaken && medicalTestTaken && interviewConducted) {
                        if (isRecommendedMCQ(cadetRecord.mcqTest) && isRecommendedPhysical(cadetRecord.physicalTest) && isRecommendedMedical(cadetRecord.medicalTest)) {
                            cout << "Result: Cadet is recommended." << endl;
                        } else {
                            cout << "Result: Cadet is not recommended." << endl;
                        }
                    }

                } else {
                    cout << "Please fill the biodata first." << endl;
                }
                break;
            case 7:
                if (biodataFilled && mcqTestTaken && physicalTestTaken && medicalTestTaken && interviewConducted) {
                    saveToFile(cadetRecord);
                    cout << "Results saved to file." << endl;
                } else {
                    cout << "All tests and interview must be completed before saving results." << endl;
                }
                break;
            case 8:
                showPreviousRecords();
                break;
            case 9:
                cout << "Exiting program." << endl;
                break;
            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    } while (choice != 9);

    return 0;
}


