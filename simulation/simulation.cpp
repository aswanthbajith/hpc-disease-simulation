
#include "simulation.h"
#include <fstream>
#include <iostream>
#include <random>
#include <vector>

// Implementation of Person class

Person::Person(Status status, int numDays) : m_status(status), m_numDays(numDays) {}

Person::Status Person::getStatus() const {
    return m_status;
}

void Person::setStatus(Status status) {
    m_status = status;
}


int Person::getNumDays() const {
        return m_numDays;
    }
void Person::incrementNumDays(){
    m_numDays++;
}

// Implementation of Disease class
Disease::Disease(double infectionRate) : m_infectionRate(infectionRate) {}

double Disease::getInfectionRate() const {
    return m_infectionRate;
}

// Implementation of Population class
Population::Population(int size, double vaccinationRate) : m_size(size), m_vaccinationRate(vaccinationRate) {

    // Initialize population with susceptible individuals based on vaccination rate
    int numVaccinated = static_cast<int>(size * vaccinationRate);
    for (int i = 0; i < size; ++i) {
        if (i < numVaccinated) {
            m_persons.push_back(Person(Person::Status::VACCINATED));
        } else {
            m_persons.push_back(Person(Person::Status::SUSCEPTIBLE));
        }
    }
}

int Population::infectRandomPerson() {
    // Randomly select a susceptible person and infect them
    // For simplicity, let's assume we have already implemented random selection logic
    // and have a method getRandomSusceptiblePersonIndex() to get the index of a susceptible person
    int index = getRandomSusceptiblePersonIndex();
    //std::cout << "first person" << index << " --\n";
    //std::string x = m_persons[index].getStatus();
    
    m_persons[index].setStatus(Person::Status::INFECTIOUS);
    if (m_persons[index].getStatus() == Person::Status::INFECTIOUS) {
            //std::cout << "first person infected.." << std::endl;
            m_persons[index].incrementNumDays();
        }
    return index;

}

void Population::RecoveringInfectedPersons(int duration) {
    for (auto& person : m_persons) {
        if (person.getStatus() == Person::Status::INFECTIOUS) {
            if (person.getNumDays() == duration){
            person.setStatus(Person::Status::RECOVERED);
            } // Incrementing Day by  one
        }
    }
}

void Population::spreadDisease(const Disease& disease) {
    // For each infectious person, spread the disease to random susceptible persons
    int i = 0;
    std::vector<int> infectiousindex;
    for (auto& person : m_persons) {
        if (person.getStatus() == Person::Status::INFECTIOUS) {
            infectiousindex.push_back(i);
          //  std::cout << "infected  person index.." << i << " --\n";
        }
    }
            // Spread disease to susceptible persons based on infection rate
            // For simplicity, let's assume we have already implemented random selection logic
            // and have a method getRandomSusceptiblePersonIndex() to get the index of a susceptible person
            int probofinfecting  = 0;
    for (auto j : infectiousindex) {
        //spreading disease from infected persons  of the current time_stamp  
            for (int i = 0; i < 6; ++i) {
                int index = getRandomPersonIndex();
                if ((m_persons[index].getStatus() == Person::Status::SUSCEPTIBLE))
                {
                probofinfecting= disease.getInfectionProbability();
                //std::cout << "probability of getting infected in  this step..." << probofinfecting << " --\n";
                //std::cout << "infection rate is..." << disease.getInfectionRate()*100 << " %";
                if (probofinfecting < disease.getInfectionRate()*100){

                    m_persons[index].setStatus(Person::Status::INFECTIOUS);
                    m_persons[index].incrementNumDays();
                    //std::cout << "infecting person index.." << index << " --\n";
                }
                
                

            }
        }
    
}

}
void Population::IncrementingInfected() {
    for (auto& person : m_persons) {
        if (person.getStatus() == Person::Status::INFECTIOUS) {
            person.incrementNumDays(); // Incrementing Day by  one
        }
    }
}

bool Population::hasInfectious() const {
    for (const auto& person : m_persons) {
        if (person.getStatus() == Person::Status::INFECTIOUS) {
            return true; // Found at least one infectious person
        }
    }
    return false; // No infectious person found
}



int Population::getRandomSusceptiblePersonIndex() const {
    // Create a random number generator
    std::random_device rd;
    std::mt19937 gen(rd());
    
    // Create a distribution for generating random indices
    std::uniform_int_distribution<> dis(0, m_persons.size() - 1);
    
    // Generate a random index until a susceptible person is found
    int randomIndex;
    do {
        randomIndex = dis(gen);
    } while (m_persons[randomIndex].getStatus() != Person::Status::SUSCEPTIBLE);
    
    // Return the random index of a susceptible person
    return randomIndex;
}



int Population::getRandomPersonIndex() const {
    // Create a random number generator
    std::random_device rd;
    std::mt19937 gen(rd());
    
    // Create a distribution for generating random indices
    std::uniform_int_distribution<> dis(0, m_persons.size() - 1);
    

    
    // Return the random index of a susceptible person
    return dis(gen);
}

int Disease::getInfectionProbability() const {
    std::random_device rd;
    std::mt19937 gen(rd());

    std::uniform_int_distribution<> dis(0,100);
    //Return the probablity of getting infected
    return dis(gen);
}

void Population::printStats(const std::string& filename, const std::string& name) const {
        int susceptibleCount = 0;
        int infectiousCount = 0;
        int vaccinatedCount = 0;
        int recoveredCount = 0;

        for (const auto& person : m_persons) {
            switch (person.getStatus()) {
                case Person::Status::SUSCEPTIBLE:
                    susceptibleCount++;
                    break;
                case Person::Status::INFECTIOUS:
                    infectiousCount++;
                    break;
                case Person::Status::VACCINATED:
                    vaccinatedCount++;
                    break;
                case Person::Status::RECOVERED:
                    recoveredCount++;
                    break;
            }
        }

        //std::cout << "Total Susceptible: " << susceptibleCount << std::endl;
        //std::cout << "Total Infectious: " << infectiousCount << std::endl;
        //std::cout << "Total Vaccinated: " << vaccinatedCount << std::endl;
        //std::cout << "Total Recovered: " << recoveredCount << std::endl;

        std::ofstream file(filename, std::ios::app);
       if (!file.is_open()) {
        std::cerr << "Error: Can't open the file " << filename << std::endl;
        return;
    }

    // Check if the file is empty and write the header if necessary
    std::ifstream infile(filename);
    bool is_empty = infile.peek() == std::ifstream::traits_type::eof();
    infile.close();

    if (is_empty) {
        file << "Name,Infectious,Recovered,Susceptible,Vaccinated\n";
    }

    // Write data
    file << name << "," << infectiousCount << "," << recoveredCount << "," << susceptibleCount << ","  << vaccinatedCount <<  "\n";

    file.close();

    }
 void Population::printfinalStats(const std::string& filename, const std::string& name) const {
        int susceptibleCount = 0;
        int vaccinatedCount = 0;
        int recoveredCount = 0;

        for (const auto& person : m_persons) {
            switch (person.getStatus()) {
                case Person::Status::SUSCEPTIBLE:
                    susceptibleCount++;
                    break;
                case Person::Status::VACCINATED:
                    vaccinatedCount++;
                    break;
                case Person::Status::RECOVERED:
                    recoveredCount++;
                    break;
            }
        }

        std::cout << "Final Susceptible: " << susceptibleCount << std::endl;
        std::cout << "Final Vaccinated: " << vaccinatedCount << std::endl;
        std::cout << "Final Recovered: " << recoveredCount << std::endl;

        
        std::ofstream file(filename, std::ios::app);

    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << filename << std::endl;
        return;
    }

    // Check if the file is empty and write the header if necessary
    // Write data

    file << name << "\n" << "Susceptible_Persons: " << "," << susceptibleCount << "\n" << "Recovered_persons: " << "," << recoveredCount << "\n"  << "Vaccinated_count: "  << "," << vaccinatedCount <<  "\n";

    file.close();

    }
