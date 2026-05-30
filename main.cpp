#include <iostream>
#include <string>
#include <vector>
#include <limits>

class UserAccount {
protected:
    int id;
    std::string login;
    std::string passwordHash;
    bool isActive;

public:
    UserAccount(int u_id, std::string u_login, std::string u_password)
        : id(u_id), login(u_login), passwordHash(u_password), isActive(true) {}

    virtual ~UserAccount() = default;

    bool authenticate(std::string input_login, std::string input_password) {
        return login == input_login && passwordHash == input_password && isActive;
    }

    int getId() const { return id; }
    std::string getLogin() const { return login; }
};

class PatientAccount : public UserAccount {
public:
    PatientAccount(int id, std::string login, std::string password)
        : UserAccount(id, login, password) {}
};

class DoctorAccount : public UserAccount {
public:
    DoctorAccount(int id, std::string login, std::string password)
        : UserAccount(id, login, password) {}
};

class AdminAccount : public UserAccount {
public:
    AdminAccount(int id, std::string login, std::string password)
        : UserAccount(id, login, password) {}
};

class Patient {
private:
    int patientId;
    std::string fullName;
    std::string birthDate;
    std::string phone;
    std::string status;

public:
    Patient(int id, std::string name, std::string bdate, std::string ph)
        : patientId(id), fullName(name), birthDate(bdate), phone(ph), status("Active") {}

    int getId() const { return patientId; }
    std::string getName() const { return fullName; }
    std::string getBirthDate() const { return birthDate; }
    std::string getPhone() const { return phone; }
    std::string getStatus() const { return status; }
};

class Doctor {
private:
    int doctorId;
    std::string fullName;
    std::string speciality;

public:
    Doctor(int id, std::string name, std::string spec)
        : doctorId(id), fullName(name), speciality(spec) {}

    int getId() const { return doctorId; }
    std::string getName() const { return fullName; }
    std::string getSpeciality() const { return speciality; }
};

class TimeSlot {
private:
    int slotId;
    std::string startTime;
    bool isFree;

public:
    TimeSlot(int id, std::string time)
        : slotId(id), startTime(time), isFree(true) {}

    int getId() const { return slotId; }
    std::string getTime() const { return startTime; }
    bool getIsFree() const { return isFree; }

    bool reserve() {
        if (!isFree) return false;
        isFree = false;
        return true;
    }

    void release() {
        isFree = true;
    }
};

class Appointment {
private:
    int appointmentId;
    int patientId;
    int doctorId;
    int slotId;
    std::string status;

public:
    Appointment(int id, int p_id, int d_id, int s_id)
        : appointmentId(id), patientId(p_id), doctorId(d_id), slotId(s_id), status("planned") {}

    int getId() const { return appointmentId; }
    int getPatientId() const { return patientId; }
    int getDoctorId() const { return doctorId; }
    int getSlotId() const { return slotId; }
    std::string getStatus() const { return status; }

    void setStatus(std::string newStatus) {
        status = newStatus;
    }
};

class Visit {
private:
    int visitId;
    int patientId;
    int doctorId;
    std::string diagnosis;
    std::string notes;

public:
    Visit(int id, int pId, int dId, std::string diag, std::string visitNotes)
        : visitId(id), patientId(pId), doctorId(dId), diagnosis(diag), notes(visitNotes) {}

    int getId() const { return visitId; }
    int getPatientId() const { return patientId; }
    int getDoctorId() const { return doctorId; }
    std::string getDiagnosis() const { return diagnosis; }
    std::string getNotes() const { return notes; }
};

class MedicalRecord {
private:
    int recordId;
    int patientId;
    std::vector<Visit> visits;

public:
    MedicalRecord(int id, int pId)
        : recordId(id), patientId(pId) {}

    int getPatientId() const { return patientId; }

    void addVisit(const Visit& visit) {
        visits.push_back(visit);
    }

    void showRecord() const {
        std::cout << "\nMedical record ID: " << recordId
                  << " | Patient ID: " << patientId << "\n";

        if (visits.empty()) {
            std::cout << "No visits found.\n";
            return;
        }

        for (const auto& visit : visits) {
            std::cout << "Visit ID: " << visit.getId()
                      << " | Doctor ID: " << visit.getDoctorId()
                      << " | Diagnosis: " << visit.getDiagnosis()
                      << " | Notes: " << visit.getNotes()
                      << "\n";
        }
    }
};

class PrescriptionItem {
private:
    std::string medicineName;
    std::string dosage;
    int quantity;

public:
    PrescriptionItem(std::string name, std::string dose, int qty)
        : medicineName(name), dosage(dose), quantity(qty) {}

    std::string getMedicineName() const { return medicineName; }
    std::string getDosage() const { return dosage; }
    int getQuantity() const { return quantity; }
};

class Prescription {
private:
    int prescriptionId;
    int patientId;
    int doctorId;
    std::vector<PrescriptionItem> items;

public:
    Prescription(int id, int pId, int dId)
        : prescriptionId(id), patientId(pId), doctorId(dId) {}

    int getId() const { return prescriptionId; }
    int getPatientId() const { return patientId; }
    int getDoctorId() const { return doctorId; }

    void addItem(const PrescriptionItem& item) {
        items.push_back(item);
    }

    void showPrescription() const {
        std::cout << "\nPrescription ID: " << prescriptionId
                  << " | Patient ID: " << patientId
                  << " | Doctor ID: " << doctorId << "\n";

        if (items.empty()) {
            std::cout << "No medicines added.\n";
            return;
        }

        for (const auto& item : items) {
            std::cout << "Medicine: " << item.getMedicineName()
                      << " | Dosage: " << item.getDosage()
                      << " | Quantity: " << item.getQuantity()
                      << "\n";
        }
    }
};

class AppointmentController {
private:
    std::vector<Appointment> appointments;
    std::vector<TimeSlot> globalSlots;
    int nextAppointmentId;

public:
    AppointmentController() : nextAppointmentId(1) {
        globalSlots.push_back(TimeSlot(1, "09:00"));
        globalSlots.push_back(TimeSlot(2, "09:30"));
        globalSlots.push_back(TimeSlot(3, "10:00"));
        globalSlots.push_back(TimeSlot(4, "10:30"));
    }

    std::vector<TimeSlot> getFreeSlots() const {
        std::vector<TimeSlot> freeSlots;

        for (const auto& slot : globalSlots) {
            if (slot.getIsFree()) {
                freeSlots.push_back(slot);
            }
        }

        return freeSlots;
    }

    bool createAppointment(int patientId, int doctorId, int slotId) {
        for (auto& slot : globalSlots) {
            if (slot.getId() == slotId) {
                if (slot.reserve()) {
                    appointments.push_back(
                        Appointment(nextAppointmentId++, patientId, doctorId, slotId)
                    );
                    return true;
                }
                return false;
            }
        }
        return false;
    }

    bool cancelAppointment(int appointmentId) {
        for (auto& app : appointments) {
            if (app.getId() == appointmentId && app.getStatus() == "planned") {
                app.setStatus("canceled");

                for (auto& slot : globalSlots) {
                    if (slot.getId() == app.getSlotId()) {
                        slot.release();
                        return true;
                    }
                }
            }
        }
        return false;
    }

    void showAppointments() const {
        if (appointments.empty()) {
            std::cout << "No appointments found.\n";
            return;
        }

        std::cout << "\nAppointments:\n";
        for (const auto& app : appointments) {
            std::cout << "Appointment ID: " << app.getId()
                      << " | Patient ID: " << app.getPatientId()
                      << " | Doctor ID: " << app.getDoctorId()
                      << " | Slot ID: " << app.getSlotId()
                      << " | Status: " << app.getStatus()
                      << "\n";
        }
    }
};

class ClinicSystem {
private:
    std::vector<Patient> patients;
    std::vector<Doctor> doctors;
    std::vector<MedicalRecord> records;
    std::vector<Prescription> prescriptions;

    AppointmentController appointmentController;

    int nextPatientId;
    int nextVisitId;
    int nextPrescriptionId;

public:
    ClinicSystem()
        : nextPatientId(2), nextVisitId(1), nextPrescriptionId(1) {
        patients.push_back(Patient(1, "Pavlenko I.A.", "15.05.1998", "+380981234567"));
        doctors.push_back(Doctor(101, "Ivanenko A.A.", "Therapist"));
        doctors.push_back(Doctor(102, "Petrenko O.O.", "Cardiologist"));

        records.push_back(MedicalRecord(1, 1));
    }

    void showPatients() const {
        std::cout << "\nPatients:\n";

        for (const auto& patient : patients) {
            std::cout << "ID: " << patient.getId()
                      << " | Name: " << patient.getName()
                      << " | Birth date: " << patient.getBirthDate()
                      << " | Phone: " << patient.getPhone()
                      << " | Status: " << patient.getStatus()
                      << "\n";
        }
    }

    void addPatient(std::string name, std::string birthDate, std::string phone) {
        int id = nextPatientId++;
        patients.push_back(Patient(id, name, birthDate, phone));
        records.push_back(MedicalRecord(id, id));

        std::cout << "Patient successfully added. Patient ID: " << id << "\n";
    }

    void showDoctors() const {
        std::cout << "\nDoctors:\n";

        for (const auto& doctor : doctors) {
            std::cout << "ID: " << doctor.getId()
                      << " | Name: " << doctor.getName()
                      << " | Speciality: " << doctor.getSpeciality()
                      << "\n";
        }
    }

    void showFreeSlots() const {
        auto slots = appointmentController.getFreeSlots();

        std::cout << "\nFree time slots:\n";

        if (slots.empty()) {
            std::cout << "No free time slots available.\n";
            return;
        }

        for (const auto& slot : slots) {
            std::cout << "Slot ID: " << slot.getId()
                      << " | Time: " << slot.getTime()
                      << "\n";
        }
    }

    void createAppointment(int patientId, int doctorId, int slotId) {
        if (appointmentController.createAppointment(patientId, doctorId, slotId)) {
            std::cout << "Appointment successfully created.\n";
        } else {
            std::cout << "Failed to create appointment. Slot is busy or does not exist.\n";
        }
    }

    void cancelAppointment(int appointmentId) {
        if (appointmentController.cancelAppointment(appointmentId)) {
            std::cout << "Appointment successfully canceled.\n";
        } else {
            std::cout << "Failed to cancel appointment.\n";
        }
    }

    void showAppointments() const {
        appointmentController.showAppointments();
    }

    void conductVisit(int patientId, int doctorId, std::string diagnosis, std::string notes) {
        Visit visit(nextVisitId++, patientId, doctorId, diagnosis, notes);

        for (auto& record : records) {
            if (record.getPatientId() == patientId) {
                record.addVisit(visit);
                std::cout << "Visit successfully added to medical record.\n";
                return;
            }
        }

        std::cout << "Medical record not found.\n";
    }

    void showMedicalRecord(int patientId) const {
        for (const auto& record : records) {
            if (record.getPatientId() == patientId) {
                record.showRecord();
                return;
            }
        }

        std::cout << "Medical record not found.\n";
    }

    void createPrescription(int patientId, int doctorId, std::string medicine, std::string dosage, int quantity) {
        Prescription prescription(nextPrescriptionId++, patientId, doctorId);
        prescription.addItem(PrescriptionItem(medicine, dosage, quantity));
        prescriptions.push_back(prescription);

        std::cout << "Prescription successfully created.\n";
    }

    void showPrescriptions() const {
        if (prescriptions.empty()) {
            std::cout << "No prescriptions found.\n";
            return;
        }

        for (const auto& prescription : prescriptions) {
            prescription.showPrescription();
        }
    }
};

int readInteger(std::string prompt) {
    int value;

    while (true) {
        std::cout << prompt;

        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }

        std::cout << "Input error! Please enter a number.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

std::string readString(std::string prompt) {
    std::string value;
    std::cout << prompt;
    std::getline(std::cin, value);
    return value;
}

void showMainMenu() {
    std::cout << "\n=== AIS POLIKLINIKA ===\n";
    std::cout << "1. Show patients\n";
    std::cout << "2. Add patient\n";
    std::cout << "3. Show doctors\n";
    std::cout << "4. Show free time slots\n";
    std::cout << "5. Create appointment\n";
    std::cout << "6. Cancel appointment\n";
    std::cout << "7. Show appointments\n";
    std::cout << "8. Conduct visit\n";
    std::cout << "9. Show medical record\n";
    std::cout << "10. Create prescription\n";
    std::cout << "11. Show prescriptions\n";
    std::cout << "12. Exit\n";
}

int main() {
    ClinicSystem clinic;
    int choice = 0;

    while (choice != 12) {
        showMainMenu();

        choice = readInteger("Choose action: ");

        if (choice == 1) {
            clinic.showPatients();
        }
        else if (choice == 2) {
            std::string name = readString("Enter patient name: ");
            std::string birthDate = readString("Enter birth date: ");
            std::string phone = readString("Enter phone: ");

            clinic.addPatient(name, birthDate, phone);
        }
        else if (choice == 3) {
            clinic.showDoctors();
        }
        else if (choice == 4) {
            clinic.showFreeSlots();
        }
        else if (choice == 5) {
            int patientId = readInteger("Enter patient ID: ");
            int doctorId = readInteger("Enter doctor ID: ");
            int slotId = readInteger("Enter time slot ID: ");

            clinic.createAppointment(patientId, doctorId, slotId);
        }
        else if (choice == 6) {
            int appointmentId = readInteger("Enter appointment ID: ");
            clinic.cancelAppointment(appointmentId);
        }
        else if (choice == 7) {
            clinic.showAppointments();
        }
        else if (choice == 8) {
            int patientId = readInteger("Enter patient ID: ");
            int doctorId = readInteger("Enter doctor ID: ");
            std::string diagnosis = readString("Enter diagnosis: ");
            std::string notes = readString("Enter notes: ");

            clinic.conductVisit(patientId, doctorId, diagnosis, notes);
        }
        else if (choice == 9) {
            int patientId = readInteger("Enter patient ID: ");
            clinic.showMedicalRecord(patientId);
        }
        else if (choice == 10) {
            int patientId = readInteger("Enter patient ID: ");
            int doctorId = readInteger("Enter doctor ID: ");
            std::string medicine = readString("Enter medicine name: ");
            std::string dosage = readString("Enter dosage: ");
            int quantity = readInteger("Enter quantity: ");

            clinic.createPrescription(patientId, doctorId, medicine, dosage, quantity);
        }
        else if (choice == 11) {
            clinic.showPrescriptions();
        }
        else if (choice == 12) {
            std::cout << "Program finished.\n";
        }
        else {
            std::cout << "Invalid menu item.\n";
        }
    }

    return 0;
}