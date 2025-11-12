#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>
#include <algorithm> 
#include <map>       
#include <cctype>    
#include <stdexcept> 

using namespace std;

string normalize(string s) {
    transform(s.begin(), s.end(), s.begin(), 
              [](unsigned char c){ return tolower(c); });
    return s;
}

string getCoordinates() {
    if (system("curl -s https://ipinfo.io/loc > loc.txt") != 0) {
        return "Error fetching location (Is 'curl' installed?).";
    }
    
    ifstream file("loc.txt");
    string loc;
    if (getline(file, loc).fail()) {
        loc = ""; 
    }
    file.close();
    
#ifdef _WIN32
    system("del loc.txt"); 
#else
    system("rm -f loc.txt"); 
#endif

    if (loc.empty()) {
        return "I couldn't fetch your live location right now.";
    } else {
        return "Your coordinates are: " + loc + "\n(Near K.R. Mangalam University, Sohna)";
    }
}

string getTime() {
    string t;
#ifdef _WIN32
    system("echo %time% > t.txt");
#else
    system("date +%r > t.txt"); 
#endif
    
    ifstream file("t.txt");
    getline(file, t);
    file.close();

#ifdef _WIN32
    system("del t.txt"); 
#else
    system("rm -f t.txt"); 
#endif
    
    if (t.empty()) {
        return "I couldn't retrieve the current system time.";
    }
    return "The current time is " + t + ".";
}

int main() {
    map<string, string> responses = {
        {"hi, hello, hey", "Hello! Good to see you. How can I help you today?"},
        {"how are you", "I'm doing great! Thanks for asking. How about you?"},
        {"who are you, what is your name", "I'm Saarthi, a C++ chatbot created to assist you."},
        {"road, road condition", "The nearby roads seem smooth with light traffic."},
        {"hospital, nearby hospital", "The nearest hospital is Civil Hospital Sohna, about 6 km away."},
        {"restaurants, restaurant, food", "Here are some good places:\n1. Bikanervala\n2. The Urban Dhaba\n3. Domino's Pizza\n4. Amritsari Kulcha Junction"},
        {"petrol pump, nearest petrol pump, fuel station", "Refuel at:\n1. Indian Oil (3.8 km)\n2. Bharat Petroleum (4.2 km)\n3. HP Petrol Pump (4.5 km)"},
        {"mechanic, nearby mechanic, mechanic shop", "Nearby workshops:\n1. Sharma Auto Garage\n2. Rajesh Motors\n3. Auto Fix Workshop"},
        {"help, emergency", "In case of emergency:\nPolice: 100\nAmbulance: 108\nFire: 101\nStay calm and reach out immediately."},
    };

    string input;

    cout << "Saarthi: Hey there! I'm Saarthi, your assistant.\n";
    cout << "Type 'bye' whenever you wish to exit.\n\n";

    while (true) {
        cout << "You: ";
        getline(cin, input);
        string normalizedInput = normalize(input);

        if (normalizedInput == "bye" || normalizedInput == "exit") {
            cout << "Saarthi: Goodbye! Take care and stay safe.\n";
            break;
        }

        if (normalizedInput == "location" || normalizedInput == "where am i") {
            cout << "Saarthi: " << getCoordinates() << "\n";
        }
        else if (normalizedInput == "time" || normalizedInput == "current time") {
            cout << "Saarthi: " << getTime() << "\n";
        }
        else {
            bool found = false;
            for (const auto& pair : responses) {
                if (pair.first.find(normalizedInput) != string::npos) {
                    cout << "Saarthi: " << pair.second << "\n";
                    found = true;
                    break;
                }
            }
            if (!found) {
                cout << "Saarthi: Hmm, I didn't get that. Try asking about hospitals, petrol pumps, or the time.\n";
            }
        }
    }

    return 0;
}
