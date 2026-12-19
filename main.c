#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_EVENTS 10
#define MAX_REGISTRATIONS 100
#define MAX_NAME 80
#define MAX_EVENT_NAME 80

typedef struct Event Event;
typedef struct Registration Registration;
typedef void (*EventCallback)(Event *, Registration *);

struct Registration {
    int registrationID;
    int eventID;
    char participantName[MAX_NAME];
    int isVIP;
    int welcomeDrink;
    int frontRowSeat;
};

struct Event {
    int id;
    char name[MAX_EVENT_NAME];
    int participants;
    int capacity;
    int normalRegistrations;
    int vipRegistrations;
    int isActive;
    EventCallback onRegister;
};

static Event events[MAX_EVENTS];
static Registration registrations[MAX_REGISTRATIONS];
static int eventCount = 0;
static int registrationCount = 0;
static int nextRegistrationID = 1001;

static void trimNewline(char *text) {
    text[strcspn(text, "\r\n")] = '\0';
}

static void readLine(const char *prompt, char *destination, size_t size) {
    for (;;) {
        printf("%s", prompt);
        if (fgets(destination, (int)size, stdin) == NULL) {
            printf("\nInput ended. Exiting.\n");
            exit(EXIT_SUCCESS);
        }
        trimNewline(destination);
        if (strchr(destination, '\n') == NULL && strlen(destination) == size - 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) { }
        }
        if (destination[0] != '\0') return;
        printf("Input cannot be empty. Please try again.\n");
    }
}

static int readInt(const char *prompt) {
    char buffer[128];
    char *end;
    long value;
    for (;;) {
        printf("%s", prompt);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            printf("\nInput ended. Exiting.\n");
            exit(EXIT_SUCCESS);
        }
        trimNewline(buffer);
        value = strtol(buffer, &end, 10);
        while (isspace((unsigned char)*end)) end++;
        if (buffer[0] != '\0' && *end == '\0' && end != buffer && value >= -2147483647L - 1 && value <= 2147483647L) {
            return (int)value;
        }
        printf("Invalid input. Please enter a whole number.\n");
    }
}

static Event *findEvent(int id) {
    int i;
    for (i = 0; i < eventCount; i++) {
        if (events[i].id == id) return &events[i];
    }
    return NULL;
}

static void eventCreated(Event *event, Registration *registration) {
    (void)registration;
    event->isActive = 1;
    printf("\n[CALLBACK] Event created successfully!\n");
    printf("Event Name: %s\n", event->name);
    printf("Event Status: Active\n");
}

static void registerNormal(Event *event, Registration *registration) {
    registration->isVIP = 0;
    registration->welcomeDrink = 0;
    registration->frontRowSeat = 0;
    event->participants++;
    event->normalRegistrations++;
    printf("\n[CALLBACK] Standard Registration Successful!\n");
    printf("Registration ID: %d\n", registration->registrationID);
    printf("Participant: %s\n", registration->participantName);
    printf("Event Name: %s\n", event->name);
    printf("Category: Standard\n");
    printf("Total Participants: %d\n", event->participants);
}

static void registerVIP(Event *event, Registration *registration) {
    registration->isVIP = 1;
    registration->welcomeDrink = 1;
    registration->frontRowSeat = 1;
    event->participants++;
    event->vipRegistrations++;
    printf("\n[CALLBACK] VIP Registration Successful!\n");
    printf("Registration ID: %d\n", registration->registrationID);
    printf("Participant: %s\n", registration->participantName);
    printf("Event Name: %s\n", event->name);
    printf("Category: VIP\n");
    printf("Welcome Drink: Allocated\n");
    printf("Front Row Seat: Reserved\n");
    printf("Total Participants: %d\n", event->participants);
}

static void eventInfo(Event *event, Registration *registration) {
    (void)registration;
    printf("\n========== EVENT DETAILS ==========\n");
    printf("Event ID             : %d\n", event->id);
    printf("Event Name           : %s\n", event->name);
    printf("Event Status         : %s\n", event->isActive ? "Active" : "Inactive");
    printf("Maximum Capacity     : %d\n", event->capacity);
    printf("Total Participants   : %d\n", event->participants);
    printf("Standard Registrations: %d\n", event->normalRegistrations);
    printf("VIP Registrations    : %d\n", event->vipRegistrations);
    printf("Available Seats      : %d\n", event->capacity - event->participants);
    printf("===================================\n");
}

static void triggerCallback(Event *event, Registration *registration, EventCallback callback) {
    if (callback != NULL) callback(event, registration);
}

static void createEvent(void) {
    Event *event;
    int id, type, capacity;
    if (eventCount >= MAX_EVENTS) {
        printf("\nMaximum event limit reached (%d).\n", MAX_EVENTS);
        return;
    }

    id = readInt("Enter Event ID: ");
    if (findEvent(id) != NULL) {
        printf("\nEvent ID already exists. Please use a unique ID.\n");
        return;
    }

    event = &events[eventCount];
    event->id = id;
    readLine("Enter Event Name: ", event->name, sizeof(event->name));
    capacity = readInt("Enter Maximum Capacity: ");
    if (capacity <= 0) {
        printf("Capacity must be greater than zero. Event was not created.\n");
        return;
    }
    event->capacity = capacity;
    event->participants = 0;
    event->normalRegistrations = 0;
    event->vipRegistrations = 0;
    event->isActive = 0;

    do {
        type = readInt("Event Registration Type (1 = Standard, 2 = VIP): ");
        if (type != 1 && type != 2) printf("Please choose 1 or 2.\n");
    } while (type != 1 && type != 2);

    /* Runtime callback selection: store the chosen function address. */
    event->onRegister = (type == 2) ? registerVIP : registerNormal;
    triggerCallback(event, NULL, eventCreated);
    eventCount++;
}

static void registerParticipant(void) {
    int id;
    Event *event;
    Registration *registration;

    if (registrationCount >= MAX_REGISTRATIONS) {
        printf("\nRegistration storage is full.\n");
        return;
    }

    id = readInt("Enter Event ID: ");
    event = findEvent(id);
    if (event == NULL) {
        printf("\nEvent not found. Please check the Event ID.\n");
        return;
    }
    if (!event->isActive) {
        printf("\nThis event is inactive. Registration is unavailable.\n");
        return;
    }
    if (event->participants >= event->capacity) {
        printf("\nEvent is full. Registration unavailable.\n");
        return;
    }

    registration = &registrations[registrationCount];
    registration->registrationID = nextRegistrationID;
    registration->eventID = event->id;
    readLine("Enter Participant Name: ", registration->participantName, sizeof(registration->participantName));

    triggerCallback(event, registration, event->onRegister);
    nextRegistrationID++;
    registrationCount++;
}

static void displayAllEvents(void) {
    int i;
    if (eventCount == 0) {
        printf("\nNo events available. Create an event first.\n");
        return;
    }
    for (i = 0; i < eventCount; i++) triggerCallback(&events[i], NULL, eventInfo);
}

static void displayRegistrationHistory(void) {
    int i;
    if (registrationCount == 0) {
        printf("\nNo registrations available.\n");
        return;
    }
    printf("\n========== REGISTRATION HISTORY ==========\n");
    for (i = 0; i < registrationCount; i++) {
        Registration *r = &registrations[i];
        printf("\nRegistration ID : %d\n", r->registrationID);
        printf("Participant     : %s\n", r->participantName);
        printf("Event ID        : %d\n", r->eventID);
        printf("Category        : %s\n", r->isVIP ? "VIP" : "Standard");
        if (r->isVIP) {
            printf("Welcome Drink   : %s\n", r->welcomeDrink ? "Yes" : "No");
            printf("Front Row Seat  : %s\n", r->frontRowSeat ? "Yes" : "No");
        }
    }
    printf("\n===========================================\n");
}

static void showMenu(void) {
    printf("\n===========================================\n");
    printf("          EVENT MANAGEMENT SYSTEM          \n");
    printf("       Function Pointers & Callbacks       \n");
    printf("===========================================\n");
    printf("1. Create Event\n");
    printf("2. Register Participant\n");
    printf("3. Display Event Details\n");
    printf("4. Display Registration History\n");
    printf("5. Exit\n");
}

int main(void) {
    int choice;
    printf("\nWelcome to the Event Management System!\n");
    for (;;) {
        showMenu();
        choice = readInt("\nEnter your choice: ");
        switch (choice) {
            case 1: createEvent(); break;
            case 2: registerParticipant(); break;
            case 3: displayAllEvents(); break;
            case 4: displayRegistrationHistory(); break;
            case 5:
                printf("\nThank you for using Event Management System!\n");
                return 0;
            default:
                printf("\nInvalid choice. Please select 1 to 5.\n");
        }
    }
}
