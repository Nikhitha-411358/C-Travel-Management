#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h> //  for the toupper function to be used
#include <time.h>

#define MAX_USERNAME_LENGTH 50
#define MAX_PASSWORD_LENGTH 50

struct User {
    char username[MAX_USERNAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
};
struct info {
    char country[50];
    char cities[3][50];
    char transportation[50];
    char departureDate[20];
    char returnDate[20];
};
// Define a structure to store trip details
struct Trip {
    char destination[50];
    char transportation[50];
    char hotel[50];
};
// Function declarations
void createAccount();
int authenticateUser(char *username, char *password);

void option1_manual_selection();
void option2_suggestion();
void option3_random();
void chatbot();

int main() {
    char username[MAX_USERNAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
    int login = 0;  //For login
    int option;
    char choice; //For main page
    // Opening the file for reading
    FILE *file = fopen("user_accounts.txt", "r");
    // Checking if the file is empty
    if (file == NULL || fgetc(file) == EOF)
    {
        printf("No user accounts found. Please create an account.\n");
        createAccount();
        fclose(file);
        return 0;
    }
    fclose(file);
    do {
        // Asking user to enter username and password
        printf("Enter your username: ");
        scanf("%s", username);
        printf("Enter your password: ");
        scanf("%s", password);
        // Checking if user input is correct
        if (authenticateUser(username, password))
        {
            printf("Login successful!\n");
            login = 1;
        }
        else
        {
            printf("Invalid username or password. Login failed.\nTry again.\n\n");
        }
    }
    while (!login); //If login successful, execute above code
    //If login successful
    do {
        // Displaying main menu of application
        printf("\n================================= PPA Travel Agency Main Menu ===========================================\n");
        printf("Welcome to PPA Travel Agency, where we ensure your travel is as easy and stress-free as possible.\n");
        printf("\nHere are a list of options to start with\n");
        printf("1. Manually plan the trip       (Plain)\n");
        printf("2. Get a suggested trip         (Peaceful)\n");
        printf("3. Get a completely random surprise trip     (Adventurous)\n");
        printf("4. Ask PPABot\n");
        printf("0. Exit\n");
        printf("\nNote that we have partnered with Malloc Manor Hotels for stay. We only currently provide hotel stay at their hotel\n");
        printf("=======================================================================================================\n");
        // Asking option entered by user
        printf("Enter your choice: ");
        scanf("%d", &option);
        // Processing option entered by user
        switch (option) {
            case 0:
                printf("Exiting the program. Goodbye!\n");
                break;
            case 1:
                option1_manual_selection();
                break;
            case 2:
                option2_suggestion();
                break;
            case 3:
                option3_random();
                break;
            case 4:
                chatbot();
                break;
            default:
                printf("Invalid choice. Please enter a valid option.\n");
        }
        if (option != 0) {
            printf("Do you wish to go back to the home page? (y/n): ");
            scanf(" %c", &choice);
        }
    }
    while (option != 0 && (choice == 'y' || choice == 'Y'));
    return 0;
}
void createAccount() {
    struct User newUser;
    // Asking user to enter account details
    printf("Create a new account:\n");
    printf("Enter a username: ");
    scanf("%s", newUser.username);
    printf("Enter a password: ");
    scanf("%s", newUser.password);
    // Opening the file for writing, creating the file if it does not exist
    FILE *file = fopen("user_accounts.txt", "w");
    // Checking if the file opened
    if (file == NULL) {
        printf("Error creating user account. Please try again.\n");
        exit(EXIT_FAILURE);
    }
    // Writing the new username and password to the file
    fprintf(file, "%s %s\n", newUser.username, newUser.password);
    fclose(file);
    printf("Account created successfully!\n");
}
int authenticateUser(char *username, char *password) {
    struct User user;
    // Open the file for reading
    FILE *file = fopen("user_accounts.txt", "r");
    // Checking if the file opened
    if (file == NULL) {
        printf("Error reading user accounts. Please try again.\n");
        exit(EXIT_FAILURE);
    }
    // Comparing username and password in the file
    while (fscanf(file, "%s %s", user.username, user.password) == 2) {
        if (strcmp(username, user.username) == 0 && strcmp(password, user.password) == 0) {
            fclose(file);
            return 1; // If login successful
        }
    }
    fclose(file);
    return 0;  // If login unsuccessful
}
// Functions for mainpage
//Function 1(option 1)
void option1_manual_selection() {
    printf("You selected Option 1\n");
    // Removes the newline character left in the input buffer
    getchar();
    struct info travelData;
    // Array of available countries and their cities
    char countries[][50] = {"USA", "INDIA", "INDONESIA", "FRANCE", "AUSTRALIA", "JAPAN", "ITALY", "EGYPT", "SINGAPORE", "UAE", "ANTARCTICA"};
    char cities[][3][50] = {
        {"HAWAII"},
        {"GOA", "NEW DELHI", "MUMBAI", "ANDAMAN ANDNICOBAR ISLAND", "KOCHI"},
        {"BALI"},
        {"PARIS"},
        {"AUSTRALIA"},
        {"JAPAN"},
        {"ROME"},
        {"EGYPT"},
        {"SINGAPORE"},
        {"DUBAI"},
        {"ANTARCTICA"}};
    char transportation[][50] = {"PLANE", "TRAIN", "BUS", "TAXI", "CRUISE"};
    int tryAgain = 1;
    while (tryAgain) {
        // Asking user to enter country
        printf("Enter your country: ");
        fgets(travelData.country, sizeof(travelData.country), stdin);
        travelData.country[strcspn(travelData.country, "\n")] = '\0'; // Remove trailing newline
        // Convert country name to uppercase
        for (int i = 0; travelData.country[i]; i++) {
            travelData.country[i] = toupper(travelData.country[i]);
        }
        // Checking if the entered country is available
        int countryIndex = -1;
        for (int i = 0; i < sizeof(countries) / sizeof(countries[0]); i++) {
            if (strcmp(countries[i], travelData.country) == 0) {
                countryIndex = i;
                break;
            }
        }
        if (countryIndex != -1) {
            // Asking user for the city
            printf("For countries Australia, Japan, Egypt, Antarctica, Singapore we provide a package trip to the whole country only.\n");
            printf("For these places, country and city input will be the same which is the country name\n");
            printf("Enter your city: ");
            fgets(travelData.cities[0], sizeof(travelData.cities[0]), stdin);
            travelData.cities[0][strcspn(travelData.cities[0], "\n")] = '\0'; // Remove trailing newline
            // Converting city name to uppercase
            for (int i = 0; travelData.cities[0][i]; i++) {
                travelData.cities[0][i] = toupper(travelData.cities[0][i]);
            }
            // Checking if the entered city is available for the entered country
            int cityMatch = 0;
            for (int i = 0; i < 3; i++) {
                if (strcmp(cities[countryIndex][i], travelData.cities[0]) == 0) {
                    cityMatch = 1;
                    break;
                }
            }
            if (cityMatch) {
                // Asking user for mode of transportation
                printf("Enter your mode of transportation: ");
                fgets(travelData.transportation, sizeof(travelData.transportation), stdin);
                travelData.transportation[strcspn(travelData.transportation, "\n")] = '\0'; // Remove trailing newline
                // Convert transportation mode to uppercase
                for (int i = 0; travelData.transportation[i]; i++) {
                    travelData.transportation[i] = toupper(travelData.transportation[i]);
                }
                // Checking if the entered transportation mode is available
                int transportationMatch = 0;
                for (int i = 0; i < sizeof(transportation) / sizeof(transportation[0]); i++) {
                    if (strcmp(transportation[i], travelData.transportation) == 0) {
                        transportationMatch = 1;
                        break;
                    }
                }
                if (transportationMatch) {
                    // Asking user for dates of departure and arrival
                    printf("Enter your date of departure (in format YYYYMMDD): ");
                    fgets(travelData.departureDate, sizeof(travelData.departureDate), stdin);
                    travelData.departureDate[strcspn(travelData.departureDate, "\n")] = '\0'; // Remove trailing newline
                    printf("Enter your date of return (in format YYYYMMDD): ");
                    fgets(travelData.returnDate, sizeof(travelData.returnDate), stdin);
                    travelData.returnDate[strcspn(travelData.returnDate, "\n")] = '\0'; // Remove trailing newline
                    // Display the recorded travel information
                    printf("\n===== Recorded Travel Information =====\n");
                    printf("Country: %s\n", travelData.country);
                    printf("City: %s\n", travelData.cities[0]);
                    printf("Transportation: %s\n", travelData.transportation);
                    printf("Departure Date: %s\n", travelData.departureDate);
                    printf("Return Date: %s\n", travelData.returnDate);
                    printf("=======================================\n");
                    tryAgain = 0; // Successfully recorded travel information, exit loop
                } else {
                    printf("Invalid mode of transportation. Available modes are:\n");
                    for (int i = 0; i < sizeof(transportation) / sizeof(transportation[0]); i++) {
                        printf("%s\n", transportation[i]);
                    }
                    printf("Please try again.\n");
                }
            } else {
                printf("Invalid city entered for the selected country. Available cities for %s are:\n", travelData.country);
                for (int i = 0; i < 3; i++) {
                    printf("%s\n", cities[countryIndex][i]);
                }
                printf("Please try again.\n");
            }
        } else {
            printf("Invalid country entered. Available countries are:\n");
            for (int i = 0; i < sizeof(countries) / sizeof(countries[0]); i++) {
                printf("%s\n", countries[i]);
            }
            printf("Please try again.\n");
        }
    }
}
void option2_suggestion() {
    printf("You selected Option 2.\n");
    // Seed the random number generator
    srand(time(NULL));
    struct Trip suggestTrip(double priceRange, int numberOfDays) {
        struct Trip suggestedTrip;
        if (priceRange >= 500 && priceRange <= 1000) {
            // Array of destinations and transportation options for given price range
            char destinations[][50] = {"Hawaii", "Goa", "New Delhi", "Mumbai", "Kochi", "Egypt", "Japan"};
            char transportationOptions[][50] = {"Flight", "Train", "Bus"};
            // Randomly selecting a destination and transportation
            int randomDestIndex = rand() % (sizeof(destinations) / sizeof(destinations[0]));
            int randomTransIndex = rand() % (sizeof(transportationOptions) / sizeof(transportationOptions[0]));
            strcpy(suggestedTrip.destination, destinations[randomDestIndex]);
            strcpy(suggestedTrip.transportation, transportationOptions[randomTransIndex]);
            strcpy(suggestedTrip.hotel, "Malloc Manor");
        } else if (priceRange > 1000 && numberOfDays >= 1) {
            // Array of destinations and transportation options for the given price range
            char destinations[][50] = {"Bali", "Paris", "Australia", "Rome", "Singapore", "Dubai", "Antarctica"};
            char transportationOptions[][50] = {"Flight", "Train", "Bus", "Cruise"};
            // Randomly selecting a destination and transportation
            int randomDestIndex = rand() % (sizeof(destinations) / sizeof(destinations[0]));
            int randomTransIndex = rand() % (sizeof(transportationOptions) / sizeof(transportationOptions[0]));
            strcpy(suggestedTrip.destination, destinations[randomDestIndex]);
            strcpy(suggestedTrip.transportation, transportationOptions[randomTransIndex]);
            strcpy(suggestedTrip.hotel, "Malloc Manor");
        } else {
            // Default statements if anything not found or not available
            strcpy(suggestedTrip.destination, "No destination available");
            strcpy(suggestedTrip.transportation, "No mode of transportation is available");
            strcpy(suggestedTrip.hotel, "No hotel");
        }
        return suggestedTrip;
    }
    double priceRange;
    int numberOfDays;
    int suggestionCount = 0;
    while (suggestionCount < 3) {
        printf("Enter your price range for the trip: $");
        scanf("%lf", &priceRange);
        printf("Enter the number of days for the trip: ");
        scanf("%d", &numberOfDays);
        struct Trip suggestedTrip = suggestTrip(priceRange, numberOfDays);
        if (strcmp(suggestedTrip.destination, "No destination available") == 0) {
            // Ask user to increase the price range
            printf("\nSorry, based on your current budget, we couldn't find a suitable destination. Please consider increasing your price range.\n");
            continue;
        }
        printf("\nSuggested Trip Details:\n");
        printf("Destination: %s\n", suggestedTrip.destination);
        printf("Mode of Transportation: %s\n", suggestedTrip.transportation);
        printf("Hotel: %s\n", suggestedTrip.hotel);
        suggestionCount++;
        if (suggestionCount < 3) {
            printf("\nDo you want another suggestion? (1 for Yes, 0 for No): ");
            int userChoice;
            scanf("%d", &userChoice);

            if (userChoice == 0) {
                break;
            }
        } else {
            printf("\nIf you don't like the above suggestion as well, we suggest you manually plan the trip using first option. We hope that we will be able to make better suggestions for you in the future.\n");
        }
    }
}
void option3_random() {
    printf("You selected Option 3.\n");
    // Function to randomly choose a place based on the type of trip
    char* choosePlace(char* tripType) {
        // Arrays of places for each trip category
        char* leisurePlaces[] = {"Hawaii", "Goa", "Bali"};
        char* adventurePlaces[] = {"Antarctica", "Andaman & Nicobar Islands"};
        char* familyPlaces[] = {"Paris", "Australia", "Kerala"};
        char* culturalPlaces[] = {"Rome", "Japan", "Egypt", "New Delhi"};
        char* luxuryPlaces[] = {"Dubai", "Singapore", "Mumbai"};
        // Convert input to lowercase for case-insensitive comparison
        for (int i = 0; tripType[i]; i++) {
            tripType[i] = tolower(tripType[i]);
        }
        // Randomly choose a place based on the trip type
        if (strcmp(tripType, "leisure") == 0) {
            return leisurePlaces[rand() % (sizeof(leisurePlaces) / sizeof(leisurePlaces[0]))];
        }
        else if (strcmp(tripType, "adventure") == 0) {
            return adventurePlaces[rand() % (sizeof(adventurePlaces) / sizeof(adventurePlaces[0]))];
        }
        else if (strcmp(tripType, "family") == 0) {
            return familyPlaces[rand() % (sizeof(familyPlaces) / sizeof(familyPlaces[0]))];
        }
        else if (strcmp(tripType, "cultural") == 0) {
            return culturalPlaces[rand() % (sizeof(culturalPlaces) / sizeof(culturalPlaces[0]))];
        }
        else if (strcmp(tripType, "luxury") == 0) {
            return luxuryPlaces[rand() % (sizeof(luxuryPlaces) / sizeof(luxuryPlaces[0]))];
        }
        else {
            printf("Unknown trip type.\n");
            exit(0);  // Terminate the program
        }
    }
    // Seed for random number generation
    srand(time(NULL));
    // Loop to allow the user to continue
    while (1) {
        // Variables to store user input
        char tripType[20];
        float budget;
        int numPeople;
        char tryAgainChoice[3];
        // Get user input
        printf("Choose a type of trip (Leisure, Adventure, Family, Cultural, Luxury): ");
        scanf("%s", tripType);
        // Convert input to lowercase for case-insensitive comparison
        for (int i = 0; tripType[i]; i++) {
            tripType[i] = tolower(tripType[i]);
        }
        // Check if the trip type is unknown
        if (strcmp(tripType, "leisure") != 0 && strcmp(tripType, "adventure") != 0 &&
            strcmp(tripType, "family") != 0 && strcmp(tripType, "cultural") != 0 &&
            strcmp(tripType, "luxury") != 0) {
            printf("Unknown trip type.\n");
            return;
        }
        do {
            printf("Enter your budget in dollars: ");
            scanf("%f", &budget);
            // Check if the user's budget is less than 500
            if (budget < 500) {
                printf("Error: The budget should be at least $500.\n");
                printf("Do you want to try again? (yes/no): ");
                scanf("%s", tryAgainChoice);
                // Convert input to lowercase for case-insensitive comparison
                for (int i = 0; tryAgainChoice[i]; i++) {
                    tryAgainChoice[i] = tolower(tryAgainChoice[i]);
                }
                if (strcmp(tryAgainChoice, "no") == 0) {
                    return;
                }
            } else {
                break;
            }
        } while (1);
        printf("Enter the number of people traveling: ");
        scanf("%d", &numPeople);
        // Display user input and indicate that the destination has been finalized
        printf("\nTrip Details:\n");
        printf("Type of Trip: %s\n", tripType);
        printf("Budget: $%.2f\n", budget);
        printf("Number of People: %d\n", numPeople);
        // Randomly choose and display a place
        char* chosenPlace = choosePlace(tripType);
        // Display the chosen destination
        printf("Your destination has been finalized, and further details will be sent to you from time to time.\n");
        // Prompt the user if they want to continue
        printf("\nDo you wish to continue? (yes/no): ");
        scanf("%s", tryAgainChoice);
        // Convert input to lowercase for case-insensitive comparison
        for (int i = 0; tryAgainChoice[i]; i++) {
            tryAgainChoice[i] = tolower(tryAgainChoice[i]);
        }
        // Check if the user wants to continue
        if (strcmp(tryAgainChoice, "no") == 0) {
            return;
        }
    }
}
void chatbot() {
    printf("You selected Option 4.\n");
    // Function used to convert strings to lowercase
    void toLowerCase(char *str) {
        while (*str) {
            *str = (*str >= 'A' && *str <= 'Z') ? (*str + ('a' - 'A')) : *str;
            str++;
        }
    }
    // Common responses for all destinations
    void answerCommonQuestion(char *question) {
        // Conversion of question to lowercase
        toLowerCase(question);

        if (strstr(question, "hotel accommodations"))
        {
            printf("After reaching your destination, the travel guide will accommodate you to the Malloc Manor. For future details, contact Malloc Manor.\n");
        }
        else if (strstr(question, "travel guide"))
        {
        printf("A travel guide will be provided. For more details, check our website.\n");
        }
        else if (strstr(question, "application work"))
        {
        printf("Our agency provides three travel modes: Plain, Peaceful, and Adventurous. For more details, check out our website.\n");
        }
        else if (strstr(question, "discount"))
        {
            printf("Depending on the number of trips you take through our agency, a discount will be provided.\n");
        }
        else if (strstr(question, "elongate our stay"))
        {
            printf("We're happy to know you want to elongate your stay. To do this, go to the mode you choose and select change the trip end date to the date you want.\n");
        }
        else if (strstr(question, "cancellation"))
        {
            printf("If you want to cancel your booking, go to the home page and click on the cancel option. You will get a 40 percent refund if the trip is canceled within a week after booking; else, you'll get a 20 percent refund.\n");
        }
        else if (strstr(question, "mode of transportation"))
        {
            printf("The travel guide provided will decide on the best mode of transportation that will let you enjoy your trip to the fullest in your destination.\n");
        }
        else if (strstr(question, "currency converter"))
        {
            printf("All rooms in Malloc Hotel are equipped with a currency converting machine.\n");
        }
        else
        {
            printf("Sorry, I don't understand that question.\n");
        }
    }
    // Destination specific responses for all the destinations
    void answerDestinationQuestion(char *destination, char *question) {
        // Conversion of both destination and question to lowercase
        toLowerCase(destination);
        toLowerCase(question);

        //Hawaii
        if (strcmp(destination, "hawaii") == 0)
        {
            if (strstr(question, "popular places"))
            {
                printf("Popular places in Hawaii: Beaches, Volcanoes National Park, Waikiki and Pearl Harbor.\n");
            }
            else if (strstr(question, "best time to visit"))
            {
                printf("Best time to visit Hawaii: April to June and September to October.\n");
            }
            else
            {
                printf("Sorry, I don't understand that question for Hawaii.\n");
            }
        }
        //Goa
        else if (strcmp(destination, "goa") == 0)
        {
            if (strstr(question, "popular places"))
            {
                printf("Popular places in Goa: Beaches, Fort Aguada, Basilia of Bom Jesus, Dudhsagar Waterfalls.\n");
            }
            else if (strstr(question, "best time to visit"))
            {
                printf("Best time to visit Goa: October to February.\n");
            }
            else
            {
                printf("Sorry, I don't understand that question for Goa.\n");
            }
        }
        //Bali
        else if (strcmp(destination, "bali") == 0)
        {
            if (strstr(question, "popular places"))
            {
                printf("Popular places in Bai: Ubud, Kuta Beach, Tanah Lot, Tegallalang Rice Terraces.\n");
            }
            else if (strstr(question, "best time to visit"))
            {
                printf("Best time to visit Bali: April to October.\n");
            }
            else
            {
                printf("Sorry, I don't understand that question for Bali.\n");
            }
        }
        //Antartica
        else if (strcmp(destination, "antartica") == 0)
        {
            if (strstr(question, "popular places"))
            {
                printf("Popular places in Antartica: South Shetland Islands, Antartic Peninsula, Deception Island.\n");
            }
            else if (strstr(question, "best time to visit"))
            {
                printf("Best time to visit Antartica: November to March.\n");
            }
            else
            {
                printf("Sorry, I don't understand that question for Antartica.\n");
            }
        }
        //Andaman And Nicobar Islands
        else if (strcmp(destination, "andaman") == 0)
        {
            if (strstr(question, "popular places"))
            {
                printf("Popular places in Andaman and Nicobar Islands: Radhanagar Beach, Cellular Jail, Ross Island, Baratang Island.\n");
            }
            else if (strstr(question, "best time to visit"))
            {
                printf("Best time to visit Andaman and Nicobar Islands: November to April.\n");
            }
            else
            {
                printf("Sorry, I don't understand that question for Andaman and Nicobar Islands.\n");
            }
        }
        //Paris
        else if (strcmp(destination, "paris") == 0)
        {
            if (strstr(question, "popular places"))
            {
                printf("Popular places in Paris: Eiffel Tower, Louvre Museum, Notre-Dame Cathedral, Montmarte.\n");
            }
            else if (strstr(question, "best time to visit"))
            {
                printf("Best time to visit Paris: April to June and September to October.\n");
            }
            else
            {
                printf("Sorry, I don't understand that question for Paris.\n");
            }
        }
        //Australia
        else if (strcmp(destination, "australia") == 0)
        {
            if (strstr(question, "popular places"))
            {
                printf("Popular places in Australia: Sydney Opera House, Great Barrier Reef, Uluru, Melbourne.\n");
            }
            else if (strstr(question, "best time to visit"))
            {
                printf("Best time to visit Australia: December to February.\n");
            }
            else
            {
                printf("Sorry, I don't understand that question for Australia.\n");
            }
        }
        //Kerala
        else if (strcmp(destination, "kerala") == 0)
        {
            if (strstr(question, "popular places"))
            {
                printf("Popular places in Kerala: Backwaters, Mumnar, Alleppey, Periyar National Park.\n");
            }
            else if (strstr(question, "best time to visit"))
            {
                printf("Best time to visit Kerala: September to March.\n");
            }
            else
            {
                printf("Sorry, I don't understand that question for Kerala.\n");
            }
        }
        //Rome
        else if (strcmp(destination, "rome") == 0)
        {
            if (strstr(question, "popular places"))
            {
                printf("Popular places in Rome: Colosseum, Vatican City, Pantheon, Roman Forum.\n");
            }
            else if (strstr(question, "best time to visit"))
            {
                printf("Best time to visit Rome: April to June.\n");
            }
            else
            {
                printf("Sorry, I don't understand that question for Rome.\n");
            }
        }
        //Japan
        else if (strcmp(destination, "japan") == 0)
        {
            if (strstr(question, "popular places"))
            {
                printf("Popular places in Japan: Tokyo, Kyoto, Osaka, Hiroshima.\n");
            }
            else if (strstr(question, "best time to visit"))
            {
                printf("Best time to visit Japan: March to May.\n");
            }
            else
            {
                printf("Sorry, I don't understand that question for Japan.\n");
            }
        }
        //Egypt
        else if (strcmp(destination, "egypt") == 0)
        {
            if (strstr(question, "popular places"))
            {
                printf("Popular places in Egypt: Pyramids of Giza, Luxor Cairo, Alri Simbel.\n");
            }
            else if (strstr(question, "best time to visit"))
            {
                printf("Best time to visit Egypt: October to April.\n");
            }
            else
            {
                printf("Sorry, I don't understand that question for Egypt.\n");
            }
        }
        //New Delhi
        else if (strcmp(destination, "delhi") == 0)
        {
            if (strstr(question, "popular places"))
            {
                printf("Popular places in New Delhi: India Gate, Qutab Minar, Humayun's Tomb, Lotus Temple.\n");
            }
            else if (strstr(question, "best time to visit"))
            {
                printf("Best time to visit New Delhi: October to March.\n");
            }
            else
            {
                printf("Sorry, I don't understand that question for New Delhi.\n");
            }
        }
        //Dubai
        else if (strcmp(destination, "dubai") == 0)
        {
            if (strstr(question, "popular places"))
            {
                printf("Popular places in Dubai: Burj Khalifa, Palm Jumeirah, Dubai Mall, Desert Safari.\n");
            }
            else if (strstr(question, "best time to visit"))
            {
                printf("Best time to visit Dubai: November to March.\n");
            }
            else
            {
                printf("Sorry, I don't understand that question for Dubai.\n");
            }
        }
        //Singapore
        else if (strcmp(destination, "singapore") == 0)
        {
            if (strstr(question, "popular places"))
            {
                printf("Popular places in Singapore: Marina Bay Sandi, Gardens by the Bay, Sentora Island, Chinatown.\n");
            }
            else if (strstr(question, "best time to visit"))
            {
                printf("Best time to visit Singapore: February to April.\n");
            }
            else
            {
                printf("Sorry, I don't understand that question for Singapore.\n");
            }
        }
        //Mumbai
        else if (strcmp(destination, "mumbai") == 0)
        {
            if (strstr(question, "popular places"))
            {
                printf("Popular places in Mumbai: Gateway of India, Marine Drive, Elephanta Caves, Chhatrapati Shivaji Maharaj Terminus.\n");
            }
            else if (strstr(question, "best time to visit"))
            {
                printf("Best time to visit Mumbai: November to February.\n");
            }
            else
            {
                printf("Sorry, I don't understand that question for Mumbai.\n");
            }
        }
        //Destination not recognised
        else
        {
            printf("Sorry, I don't have information about that destination: %s.\n", destination);
        }
    }
    char destination[50];
    char question[100];
    // Loop to enter multiple destinations
    while (1) {
        // Input destination from the user
        printf("Enter destination (or type 'exit_destination' to quit): ");
        scanf("%s", destination);

        // Check if the user wants to exit
        if (strcmp(destination, "exit_destination") == 0) {
            break;
        }
        // Clear the input buffer
        while ((getchar()) != '\n');

        //Loop to let the user ask multiple questions for the current destination
        while (1) {
            printf("Enter your question (or type 'exit' to change destination): ");
            fgets(question, sizeof(question), stdin);

            // Remove newline character from the end of the question
            question[strcspn(question, "\n")] = '\0';

            // Check if the user wants to exit the current destination
            if (strcmp(question, "exit") == 0) {
                break;
            }
            // Check if the question is common or destination-specific
            if (strstr(question, "hotel accommodations") ||
                strstr(question, "travel guide") || strstr(question, "application work") || strstr(question, "discount") ||
                strstr(question, "elongate our stay") || strstr(question, "cancellation") || strstr(question, "mode of transportation") ||
                strstr(question, "currency converter")) {
                answerCommonQuestion(question);
            } else {
                answerDestinationQuestion(destination, question);
            }
        }
    }
}