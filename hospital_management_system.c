#include <stdio.h>
#include <limits.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>


/* ===================== INPUT HELPERS ===================== */
/* Every read takes one whole line, so a wrong entry cannot leave text behind for the next prompt.
   A line longer than the field is refused and asked for again, never cut short and saved.
   Windows line endings (\r\n) are accepted. At the end of input (Ctrl+D, or a closed pipe)
   the program exits instead of looping. */

static void read_line(char *buf, size_t size) {
    for (;;) {
        if (!fgets(buf, (int)size, stdin)) {
            printf("\n");
            exit(EXIT_SUCCESS);
        }
        size_t len = strcspn(buf, "\n");
        int too_long = 0;
        if (buf[len] == '\n') {
            buf[len] = '\0';
        } else {
            /* The buffer filled up: the line fits only if its end comes next. */
            int c = getchar();
            if (c == '\r') {
                c = getchar();
            }
            if (c != '\n' && c != EOF) {
                too_long = 1;
                while ((c = getchar()) != '\n' && c != EOF) {
                }
            }
        }
        len = strlen(buf);
        if (len > 0 && buf[len - 1] == '\r') {
            buf[len - 1] = '\0';
        }
        if (!too_long) {
            return;
        }
        printf("Too long (at most %lu characters). Try again: ", (unsigned long)(size - 1));
    }
}

static void read_int(int *out) {
    char buf[64];
    for (;;) {
        char *end;
        read_line(buf, sizeof(buf));
        errno = 0;
        long v = strtol(buf, &end, 10);
        while (*end == ' ' || *end == '\t') end++;
        if (end != buf && *end == '\0' && errno == 0 && v >= INT_MIN && v <= INT_MAX) {
            *out = (int)v;
            return;
        }
        printf("Please enter a whole number: ");
    }
}

static void read_float(float *out) {
    char buf[64];
    for (;;) {
        char *end;
        read_line(buf, sizeof(buf));
        errno = 0;
        float v = strtof(buf, &end);
        while (*end == ' ' || *end == '\t') end++;
        if (end != buf && *end == '\0' && errno == 0) {
            *out = v;
            return;
        }
        printf("Please enter a number: ");
    }
}

/* =========================================================
   NATIONAL HOSPITAL & MEDICAL OPERATIONS MANAGEMENT SYSTEM
   ========================================================= */

/* ===================== STRUCTURES ===================== */

typedef struct {
    int id;
    char username[30];
    unsigned long password_hash;
} User;

typedef struct {
    int id;
    char name[50];
    int age;
    char gender[10];
    char disease[100];
} Patient;

typedef struct {
    int id;
    char name[50];
    char specialization[50];
    float consultation_fee;
} Doctor;

typedef struct {
    int id;
    int patient_id;
    int doctor_id;
    char date[20];
} Appointment;

typedef struct {
    int id;
    char medicine_name[50];
    int quantity;
    float price;
    int reorder_level;
} Medicine;

typedef struct {
    int id;
    int patient_id;
    float treatment_cost;
    float medicine_cost;
    float total_bill;
    char timestamp[30];
} Bill;

/* ===================== UTILITIES ===================== */

unsigned long hashPassword(const char *str) {
    unsigned long hash = 5381;
    int c;
    while ((c = *str++))
        hash = ((hash << 5) + hash) + c;
    return hash;
}

void logActivity(const char *msg) {
    FILE *fp = fopen("hospital_logs.txt", "a");
    if (!fp) return;
    time_t now = time(NULL);
    fprintf(fp, "%s - %s\n", ctime(&now), msg);
    fprintf(fp, "----------------------------------\n");
    fclose(fp);
}

/* ===================== AUTH ===================== */

void initializeAdmin(void) {
    FILE *fp = fopen("hospital_users.dat", "rb");
    if (fp) { fclose(fp); return; }

    fp = fopen("hospital_users.dat", "wb");

    if (!fp) {

        perror("Cannot create hospital_users.dat");

        exit(EXIT_FAILURE);

    }
    User admin = {1, "admin", hashPassword("admin123")};
    fwrite(&admin, sizeof(User), 1, fp);
    fclose(fp);
}

int login(void) {
    char username[30], password[30];
    unsigned long hash;
    User u;

    printf("Username: ");
    read_line(username, sizeof(username));
    printf("Password: ");
    read_line(password, sizeof(password));

    hash = hashPassword(password);

    FILE *fp = fopen("hospital_users.dat", "rb");
    if (!fp) return 0;

    while (fread(&u, sizeof(User), 1, fp)) {
        if (strcmp(u.username, username) == 0 && u.password_hash == hash) {
            fclose(fp);
            logActivity("Admin login successful.");
            return 1;
        }
    }

    fclose(fp);
    printf("Invalid credentials.\n");
    return 0;
}

/* ===================== PATIENT ===================== */

void addPatient(void) {
    FILE *fp = fopen("patients.dat", "ab");
    if (!fp) return;

    Patient p;
    printf("Patient ID: "); read_int(&p.id);
    printf("Name: "); read_line(p.name, sizeof(p.name));
    printf("Age: "); read_int(&p.age);
    printf("Gender: "); read_line(p.gender, sizeof(p.gender));
    printf("Disease: "); read_line(p.disease, sizeof(p.disease));

    fwrite(&p, sizeof(Patient), 1, fp);
    fclose(fp);
    logActivity("Patient added.");
}

void viewPatients(void) {
    FILE *fp = fopen("patients.dat", "rb");
    if (!fp) return;

    Patient p;
    printf("\n--- Patient Records ---\n");
    while (fread(&p, sizeof(Patient), 1, fp)) {
        printf("ID:%d | %s | Age:%d | %s | Disease:%s\n",
               p.id, p.name, p.age, p.gender, p.disease);
    }
    fclose(fp);
}

/* ===================== DOCTOR ===================== */

void addDoctor(void) {
    FILE *fp = fopen("doctors.dat", "ab");
    if (!fp) return;

    Doctor d;
    printf("Doctor ID: "); read_int(&d.id);
    printf("Name: "); read_line(d.name, sizeof(d.name));
    printf("Specialization: "); read_line(d.specialization, sizeof(d.specialization));
    printf("Consultation Fee: "); read_float(&d.consultation_fee);

    fwrite(&d, sizeof(Doctor), 1, fp);
    fclose(fp);
    logActivity("Doctor added.");
}

void viewDoctors(void) {
    FILE *fp = fopen("doctors.dat", "rb");
    if (!fp) return;

    Doctor d;
    printf("\n--- Doctor Records ---\n");
    while (fread(&d, sizeof(Doctor), 1, fp)) {
        printf("ID:%d | %s | %s | Fee:%.2f\n",
               d.id, d.name, d.specialization, d.consultation_fee);
    }
    fclose(fp);
}

/* ===================== APPOINTMENT ===================== */

void createAppointment(void) {
    FILE *fp = fopen("appointments.dat", "ab");
    if (!fp) return;

    Appointment a;
    printf("Appointment ID: "); read_int(&a.id);
    printf("Patient ID: "); read_int(&a.patient_id);
    printf("Doctor ID: "); read_int(&a.doctor_id);
    printf("Date (DD/MM/YYYY): "); read_line(a.date, sizeof(a.date));

    fwrite(&a, sizeof(Appointment), 1, fp);
    fclose(fp);
    logActivity("Appointment created.");
}

/* ===================== PHARMACY ===================== */

void addMedicine(void) {
    FILE *fp = fopen("medicines.dat", "ab");
    if (!fp) return;

    Medicine m;
    printf("Medicine ID: "); read_int(&m.id);
    printf("Medicine Name: "); read_line(m.medicine_name, sizeof(m.medicine_name));
    printf("Quantity: "); read_int(&m.quantity);
    printf("Price: "); read_float(&m.price);
    printf("Reorder Level: "); read_int(&m.reorder_level);

    fwrite(&m, sizeof(Medicine), 1, fp);
    fclose(fp);
    logActivity("Medicine added.");
}

void viewMedicines(void) {
    FILE *fp = fopen("medicines.dat", "rb");
    if (!fp) return;

    Medicine m;
    printf("\n--- Medicine Inventory ---\n");
    while (fread(&m, sizeof(Medicine), 1, fp)) {
        printf("ID:%d | %s | Qty:%d | Price:%.2f",
               m.id, m.medicine_name, m.quantity, m.price);
        if (m.quantity <= m.reorder_level)
            printf("  **LOW STOCK**");
        printf("\n");
    }
    fclose(fp);
}

/* ===================== BILLING ===================== */

void generateBill(void) {
    FILE *fp = fopen("bills.dat", "ab");
    if (!fp) return;

    Bill b;
    printf("Bill ID: "); read_int(&b.id);
    printf("Patient ID: "); read_int(&b.patient_id);
    printf("Treatment Cost: "); read_float(&b.treatment_cost);
    printf("Medicine Cost: "); read_float(&b.medicine_cost);

    b.total_bill = b.treatment_cost + b.medicine_cost;

    time_t now = time(NULL);
    snprintf(b.timestamp, sizeof(b.timestamp), "%s", ctime(&now));

    fwrite(&b, sizeof(Bill), 1, fp);
    fclose(fp);

    printf("Total Bill: %.2f\n", b.total_bill);
    logActivity("Bill generated.");
}

/* ===================== ANALYTICS ===================== */

void revenueAnalytics(void) {
    FILE *fp = fopen("bills.dat", "rb");
    if (!fp) return;

    Bill b;
    float arr[500];
    int n = 0;

    while (fread(&b, sizeof(Bill), 1, fp) && n < 500) {
        arr[n++] = b.total_bill;
    }
    fclose(fp);

    if (n == 0) {
        printf("No billing data.\n");
        return;
    }

    float sum = 0;
    for (int i = 0; i < n; i++) sum += arr[i];
    float mean = sum / n;

    float variance = 0;
    for (int i = 0; i < n; i++)
        variance += pow(arr[i] - mean, 2);
    variance /= n;

    float std = sqrt(variance);

    printf("\n--- Revenue Analytics ---\n");
    printf("Total Bills: %d\n", n);
    printf("Average Bill: %.2f\n", mean);
    printf("Variance: %.2f\n", variance);
    printf("Standard Deviation: %.2f\n", std);

    logActivity("Revenue analytics generated.");
}

/* ===================== MAIN ===================== */

int main(void) {
    initializeAdmin();

    printf("=== NATIONAL HOSPITAL MANAGEMENT SYSTEM ===\n");

    if (!login()) return 0;

    int choice;

    while (1) {
        printf("\n1.Add Patient\n");
        printf("2.View Patients\n");
        printf("3.Add Doctor\n");
        printf("4.View Doctors\n");
        printf("5.Create Appointment\n");
        printf("6.Add Medicine\n");
        printf("7.View Medicines\n");
        printf("8.Generate Bill\n");
        printf("9.Revenue Analytics\n");
        printf("10.Exit\n");
        printf("Choice: ");
        read_int(&choice);

        switch (choice) {
            case 1: addPatient(); break;
            case 2: viewPatients(); break;
            case 3: addDoctor(); break;
            case 4: viewDoctors(); break;
            case 5: createAppointment(); break;
            case 6: addMedicine(); break;
            case 7: viewMedicines(); break;
            case 8: generateBill(); break;
            case 9: revenueAnalytics(); break;
            case 10:
                logActivity("System exited.");
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}
