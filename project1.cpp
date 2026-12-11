
#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>
#include <cctype>

using namespace std;

// =====================================================
// ABSTRACT BASE CLASS: PERSON
// =====================================================
class Person {
protected:
    int id;
    string name;
    int age;

public:
    Person(int id, const string& name, int age)
        : id(id), name(name), age(age) {}

    virtual void displayDetails() const = 0;

    int getId() const {
        return id;
    }

    string getName() const {
        return name;
    }

    int getAge() const {
        return age;
    }

    virtual ~Person() = default;
};

// =====================================================
// DOCTOR CLASS
// =====================================================
class Doctor : public Person {
private:
    string specialization;
    int assignedPatients;
    static const int MAX_PATIENTS = 10;

public:
    Doctor(int id, const string& name, int age,
           const string& specialization)
        : Person(id, name, age),
          specialization(specialization),
          assignedPatients(0) {}

    string getSpecialization() const {
        return specialization;
    }

    bool hasCapacity() const {
        return assignedPatients < MAX_PATIENTS;
    }

    void assignPatient() {
        if (hasCapacity()) {
            assignedPatients++;
        }
    }

    void releasePatient() {
        if (assignedPatients > 0) {
            assignedPatients--;
        }
    }

    void displayDetails() const override {
        cout << left
             << setw(8) << id
             << setw(20) << name
             << setw(18) << specialization
             << assignedPatients << "/" << MAX_PATIENTS
             << '\n';
    }
};

// =====================================================
// BED CLASS
// =====================================================
class Bed {
private:
    string bedNumber;
    string wardName;
    bool occupied;
    int patientId;
    string patientName;

public:
    Bed(const string& number, const string& ward)
        : bedNumber(number),
          wardName(ward),
          occupied(false),
          patientId(-1),
          patientName("") {}

    string getBedNumber() const {
        return bedNumber;
    }

    string getWardName() const {
        return wardName;
    }

    bool isOccupied() const {
        return occupied;
    }

    bool allocate(int id, const string& name) {
        if (occupied) {
            return false;
        }

        occupied = true;
        patientId = id;
        patientName = name;

        return true;
    }

    void release() {
        occupied = false;
        patientId = -1;
        patientName = "";
    }

    void displayBed() const {
        cout << left
             << setw(12) << wardName
             << setw(12) << bedNumber
             << setw(15)
             << (occupied ? "OCCUPIED" : "AVAILABLE");

        if (occupied) {
            cout << "Patient: " << patientName
                 << " (ID: " << patientId << ")";
        }

        cout << '\n';
    }
};

// =====================================================
// PATIENT CLASS
// =====================================================
class Patient : public Person {
private:
    string disease;
    Doctor* assignedDoctor;
    Bed* assignedBed;

public:
    Patient(int id, const string& name, int age,
            const string& disease)
        : Person(id, name, age),
          disease(disease),
          assignedDoctor(nullptr),
          assignedBed(nullptr) {}

    string getDisease() const {
        return disease;
    }

    Doctor* getDoctor() const {
        return assignedDoctor;
    }

    Bed* getBed() const {
        return assignedBed;
    }

    bool isAdmitted() const {
        return assignedBed != nullptr;
    }

    void setDoctor(Doctor* doctor) {
        assignedDoctor = doctor;
    }

    void admit(Bed* bed) {
        assignedBed = bed;
    }

    void discharge() {
        assignedBed = nullptr;
    }

    void displayDetails() const override {
        cout << "\n------------------------------------\n";
        cout << "Patient ID: " << id << '\n';
        cout << "Name: " << name << '\n';
        cout << "Age: " << age << '\n';
        cout << "Disease: " << disease << '\n';

        cout << "Assigned Doctor: ";
        if (assignedDoctor != nullptr) {
            cout << assignedDoctor->getName();
        } else {
            cout << "Not assigned";
        }

        cout << "\nWard and Bed: ";
        if (assignedBed != nullptr) {
            cout << assignedBed->getWardName()
                 << " / "
                 << assignedBed->getBedNumber();
        } else {
            cout << "Not admitted";
        }

        cout << "\n------------------------------------\n";
    }
};

// =====================================================
// HOSTEL / BED MANAGEMENT CLASS
// =====================================================
class Hostel {
private:
    vector<Bed> beds;

public:
    Hostel() {
        // Three wards with three beds each.
        for (int ward = 1; ward <= 3; ward++) {
            for (int number = 1; number <= 3; number++) {
                beds.emplace_back(
                    "W" + to_string(ward) +
                    "-B" + to_string(number),
                    "Ward " + to_string(ward)
                );
            }
        }
    }

    Bed* allocateBed(int patientId, const string& patientName) {
        for (Bed& bed : beds) {
            if (!bed.isOccupied() &&
                bed.allocate(patientId, patientName)) {
                return &bed;
            }
        }

        return nullptr;
    }

    void releaseBed(Bed* bed) {
        if (bed != nullptr) {
            bed->release();
        }
    }

    void displayBeds() const {
        int occupied = 0;

        cout << "\n============== BED STATUS ==============\n";

        cout << left
             << setw(12) << "Ward"
             << setw(12) << "Bed Number"
             << setw(15) << "Status"
             << "Patient Details\n";

        cout << string(65, '-') << '\n';

        for (const Bed& bed : beds) {
            bed.displayBed();

            if (bed.isOccupied()) {
                occupied++;
            }
        }

        cout << string(65, '-') << '\n';
        cout << "Total Beds: " << beds.size() << '\n';
        cout << "Occupied Beds: " << occupied << '\n';
        cout << "Available Beds: "
             << beds.size() - occupied << '\n';
    }
};

// =====================================================
// BILLING ABSTRACTION
// =====================================================
class Billable {
public:
    virtual double calculateBill() const = 0;

    virtual ~Billable() = default;
};

class Bill : public Billable {
private:
    double consultationFee;
    double medicineFee;
    double bedFee;

public:
    Bill(double consultation, double medicine, double bed)
        : consultationFee(consultation),
          medicineFee(medicine),
          bedFee(bed) {}

    double calculateBill() const override {
        return consultationFee + medicineFee + bedFee;
    }

    void printBill(const Patient& patient) const {
        cout << fixed << setprecision(2);

        cout << "\n========== HOSPITAL BILL ==========\n";
        cout << "Patient Name: " << patient.getName() << '\n';
        cout << "Patient ID: " << patient.getId() << '\n';

        cout << "Consultation Fee: Rs. "
             << consultationFee << '\n';

        cout << "Medicine Fee: Rs. "
             << medicineFee << '\n';

        cout << "Bed Charges: Rs. "
             << bedFee << '\n';

        cout << "-----------------------------------\n";
        cout << "TOTAL BILL: Rs. "
             << calculateBill() << '\n';

        cout << "===================================\n";
    }
};

// =====================================================
// MAIN HOSPITAL MANAGEMENT SYSTEM
// =====================================================
class HospitalManagementSystem {
private:
    vector<Patient> patients;
    vector<Doctor> doctors;
    Hostel hostel;

    int nextPatientId;

    // Convert text to lowercase for matching.
    string lowerCase(string text) const {
        transform(
            text.begin(),
            text.end(),
            text.begin(),
            [](unsigned char c) {
                return static_cast<char>(tolower(c));
            }
        );

        return text;
    }

    // Find a patient using their ID.
    Patient* findPatient(int patientId) {
        for (Patient& patient : patients) {
            if (patient.getId() == patientId) {
                return &patient;
            }
        }

        return nullptr;
    }

    // Assign a suitable doctor using simple keywords.
    Doctor* assignDoctor(const string& disease) {
        string d = lowerCase(disease);
        string requiredSpecialization;

        if (d.find("heart") != string::npos ||
            d.find("cardiac") != string::npos) {
            requiredSpecialization = "cardiology";
        }
        else if (d.find("brain") != string::npos ||
                 d.find("nerve") != string::npos ||
                 d.find("migraine") != string::npos) {
            requiredSpecialization = "neurology";
        }
        else if (d.find("bone") != string::npos ||
                 d.find("joint") != string::npos ||
                 d.find("fracture") != string::npos) {
            requiredSpecialization = "orthopedics";
        }
        else {
            requiredSpecialization = "general";
        }

        // First preference: matching specialist.
        for (Doctor& doctor : doctors) {
            if (lowerCase(doctor.getSpecialization())
                    == requiredSpecialization &&
                doctor.hasCapacity()) {

                doctor.assignPatient();
                return &doctor;
            }
        }

        // Fallback: any doctor with available capacity.
        for (Doctor& doctor : doctors) {
            if (doctor.hasCapacity()) {
                doctor.assignPatient();
                return &doctor;
            }
        }

        return nullptr;
    }

    bool readInt(int& value) {
        if (cin >> value) {
            return true;
        }

        cin.clear();
        cin.ignore(10000, '\n');

        cout << "Invalid input. Please enter a number.\n";
        return false;
    }

    bool readFee(double& value) {
        if (cin >> value && value >= 0) {
            return true;
        }

        cin.clear();
        cin.ignore(10000, '\n');

        cout << "Enter a valid non-negative amount.\n";
        return false;
    }

public:
    // Constructor initializes doctors and patient IDs.
    HospitalManagementSystem() : nextPatientId(101) {
        doctors.emplace_back(
            201, "Amit Sharma", 40, "Cardiology"
        );

        doctors.emplace_back(
            202, "Neha Verma", 35, "Neurology"
        );

        doctors.emplace_back(
            203, "Rohit Singh", 38, "Orthopedics"
        );

        doctors.emplace_back(
            204, "Priya Gupta", 42, "General"
        );
    }

    // Register a patient and assign a doctor.
    void registerPatient() {
        string name, disease;
        int age;

        cout << "\n========== PATIENT REGISTRATION ==========\n";

        cout << "Enter patient name: ";
        getline(cin >> ws, name);

        if (name.empty()) {
            cout << "Name cannot be empty.\n";
            return;
        }

        cout << "Enter age: ";
        if (!readInt(age)) {
            return;
        }

        if (age <= 0 || age > 120) {
            cout << "Please enter an age between 1 and 120.\n";
            return;
        }

        cout << "Enter disease: ";
        getline(cin >> ws, disease);

        if (disease.empty()) {
            cout << "Disease cannot be empty.\n";
            return;
        }

        Doctor* doctor = assignDoctor(disease);

        if (doctor == nullptr) {
            cout << "No doctor currently has available capacity.\n";
            return;
        }

        patients.emplace_back(
            nextPatientId++, name, age, disease
        );

        Patient& patient = patients.back();
        patient.setDoctor(doctor);

        cout << "\nPatient registered successfully!\n";
        cout << "Patient ID: " << patient.getId() << '\n';
        cout << "Assigned Doctor: " << doctor->getName() << '\n';
        cout << "Specialization: "
             << doctor->getSpecialization() << '\n';
    }

    // Display all patients.
    void viewPatients() const {
        if (patients.empty()) {
            cout << "\nNo patients registered.\n";
            return;
        }

        cout << "\n========== PATIENT RECORDS ==========\n";

        for (const Patient& patient : patients) {
            patient.displayDetails();
        }
    }

    // Display all doctors.
    void viewDoctors() const {
        cout << "\n================ DOCTORS ================\n";

        cout << left
             << setw(8) << "ID"
             << setw(20) << "Name"
             << setw(18) << "Specialization"
             << "Patient Load\n";

        cout << string(60, '-') << '\n';

        for (const Doctor& doctor : doctors) {
            doctor.displayDetails();
        }
    }

    // Admit a patient and allocate a bed.
    void admitPatient() {
        int id;

        cout << "\nEnter Patient ID: ";
        if (!readInt(id)) {
            return;
        }

        Patient* patient = findPatient(id);

        if (patient == nullptr) {
            cout << "Patient not found.\n";
            return;
        }

        if (patient->isAdmitted()) {
            cout << "Patient is already admitted.\n";
            return;
        }

        Bed* bed = hostel.allocateBed(
            patient->getId(),
            patient->getName()
        );

        if (bed == nullptr) {
            cout << "No beds are currently available.\n";
            return;
        }

        patient->admit(bed);

        cout << "\nPatient admitted successfully!\n";
        cout << "Patient: " << patient->getName() << '\n';
        cout << "Ward: " << bed->getWardName() << '\n';
        cout << "Bed Number: " << bed->getBedNumber() << '\n';
    }

    // Discharge a patient and free their bed.
    void dischargePatient() {
        int id;

        cout << "\nEnter Patient ID: ";
        if (!readInt(id)) {
            return;
        }

        Patient* patient = findPatient(id);

        if (patient == nullptr) {
            cout << "Patient not found.\n";
            return;
        }

        if (!patient->isAdmitted()) {
            cout << "Patient is not currently admitted.\n";
            return;
        }

        Bed* bed = patient->getBed();

        hostel.releaseBed(bed);
        patient->discharge();

        cout << "\nPatient discharged successfully!\n";
        cout << "Released Bed: " << bed->getBedNumber() << '\n';
        cout << "The bed is now available.\n";
    }

    // Display bed availability.
    void viewBeds() const {
        hostel.displayBeds();
    }

    // Generate a patient's bill.
    void generateBill() {
        int id;

        cout << "\nEnter Patient ID: ";
        if (!readInt(id)) {
            return;
        }

        Patient* patient = findPatient(id);

        if (patient == nullptr) {
            cout << "Patient not found.\n";
            return;
        }

        double consultation, medicine, bedFee;

        cout << "Consultation fee: Rs. ";
        if (!readFee(consultation)) {
            return;
        }

        cout << "Medicine fee: Rs. ";
        if (!readFee(medicine)) {
            return;
        }

        cout << "Bed charges: Rs. ";
        if (!readFee(bedFee)) {
            return;
        }

        Bill bill(consultation, medicine, bedFee);
        bill.printBill(*patient);
    }

    // Main menu.
    void run() {
        int choice = 0;

        do {
            cout << "\n";
            cout << "============================================\n";
            cout << "       HOSPITAL MANAGEMENT SYSTEM\n";
            cout << "============================================\n";

            cout << "1. Register Patient & Assign Doctor\n";
            cout << "2. View Patients\n";
            cout << "3. View Doctors\n";
            cout << "4. Admit Patient & Allocate Bed\n";
            cout << "5. Discharge Patient\n";
            cout << "6. View Hostel / Bed Status\n";
            cout << "7. Generate Bill\n";
            cout << "8. Exit\n";

            cout << "============================================\n";
            cout << "Enter choice: ";

            if (!readInt(choice)) {
                continue;
            }

            switch (choice) {
                case 1:
                    registerPatient();
                    break;

                case 2:
                    viewPatients();
                    break;

                case 3:
                    viewDoctors();
                    break;

                case 4:
                    admitPatient();
                    break;

                case 5:
                    dischargePatient();
                    break;

                case 6:
                    viewBeds();
                    break;

                case 7:
                    generateBill();
                    break;

                case 8:
                    cout << "\nHospital Management System closed.\n";
                    break;

                default:
                    cout << "Invalid choice. Please try again.\n";
            }

        } while (choice != 8);
    }
};

// =====================================================
// MAIN FUNCTION
// =====================================================
int main() {
    HospitalManagementSystem hospital;
    hospital.run();

    return 0;
}
