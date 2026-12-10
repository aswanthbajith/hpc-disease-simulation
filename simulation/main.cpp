#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <utility>
#include "simulation.h"
#include "../include/INIReader.h"

int main() {
    //Disease disease(0.15); // Example infection rate: 15%

    INIReader reader("disease_in.ini");

    if (reader.ParseError() != 0) {
        std::cerr << "Can't load/Not Found 'disease_in.ini'\n";
        return 1;
    }

    // Read disease parameters
    std::string disease_name = reader.Get("disease", "name", "UNKNOWN");
    double transmissability = reader.GetReal("disease", "transmissability", 0.0);
    int duration = reader.GetInteger("disease", "duration", 0);

    Disease disease(transmissability);

    // Read global parameters
    int num_populations = reader.GetInteger("global", "num_populations", 0);

    // Store populations in a vector
    std::vector<Population> populations;
    std::vector<std::string> popnames;
    std::vector<bool> patient_zero;
    for (int i = 1; i <= num_populations; ++i) {
        std::string section = "population_" + std::to_string(i);
        std::string population_name = reader.Get(section, "name", "UNKNOWN");
        int size = reader.GetInteger(section, "size", 0);
        double vaccination_rate = reader.GetReal(section, "vaccination_rate", 0.0);
        bool patient_0 = reader.GetBoolean(section, "patient_0", false);

        Population population(size, vaccination_rate);
        populations.push_back(population);
        popnames.push_back(population_name);
        patient_zero.push_back(patient_0);
        // Infect the first person if patient_0 is true
        /*if (patient_0) {
            populations.back().infectRandomPerson();
        }*/
    }
    {std::ofstream ofs("disease_details.csv", std::ios::trunc);}

    // Run the simulation until the disease is eradicated
    int timestamp = 0;
    while (true) {
        for (auto& population : populations) {
            // Infect a random person in each population at the start of the simulation
            population.IncrementingInfected();
            population.RecoveringInfectedPersons(duration);

            if (timestamp == 0) {
                population.infectRandomPerson();
                for (size_t i = 0; i < populations.size(); ++i) {
                populations[i].printStats("disease_details.csv" , popnames[i]);           
                }
            }
            population.spreadDisease(disease);
        }

        // Increment timestamp
        timestamp++;
        //std::cout << "Day Number: " << timestamp << std::endl;

        // Print statistics for each population
        for (size_t i = 0; i < populations.size(); ++i) {
            populations[i].printStats("disease_details.csv", popnames[i]);
        }

        // Check if the disease is eradicated in all populations
        bool allEradicated = true;
        for (const auto& population : populations) {
            if (population.hasInfectious()) {
                allEradicated = false;
                break;
            }
        }
        if (allEradicated) {
            std::cout << "Simulation Ended in " << timestamp+1 << "th Day." << std::endl;
            break;
        }
    }
    std::ofstream ofs("disease_stats.csv", std::ios::trunc);
    std::ofstream file("disease_stats.csv", std::ios::app);

    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << "disease_stats.csv" << std::endl;
        
    }
    file << "Total Steps/Daycount: " << timestamp+1 << "\n" << "key" << "," << "value \n";
    file.close();
    for (size_t i = 0; i < populations.size(); ++i) {
        populations[i].printfinalStats("disease_stats.csv", popnames[i]);
    }
    return 0;
}
