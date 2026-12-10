#ifndef HPC_DISEASE_SIMULATION_H_
#define HPC_DISEASE_SIMULATION_H_
#endif // HPC_DISEASE_SIMULATION_H_

#include <string>

#pragma once
#include <vector>
#include <cstdlib> // For random number generation

class Person {
public:
    enum class Status { SUSCEPTIBLE, INFECTIOUS, VACCINATED, RECOVERED };

    Person(Status status, int numDays = 0);
    
    Status getStatus() const;
    void setStatus(Status status);
    void incrementNumDays();
    int getNumDays() const;


private:
    Status m_status;
    int m_numDays;
};

class Disease {
public:
    Disease(double infectionRate);

    double getInfectionRate() const;
    int getInfectionProbability() const;

private:
    double m_infectionRate;
};

class Population {
public:
    Population(int size, double vaccinationRate);

    int infectRandomPerson();
    void spreadDisease(const Disease& disease);

    bool hasInfectious() const;
    void printStats(const std::string& filename, const std::string& name) const;
    void IncrementingInfected() ;
    void RecoveringInfectedPersons(int duration);
    void printfinalStats(const std::string& filename, const std::string& name) const;
    //std::string getSummary() const;

private:
    std::vector<Person> m_persons;
    int m_size;
    double m_vaccinationRate;

    // Helper method to get index of a random susceptible person
    int getRandomSusceptiblePersonIndex() const;
     int getRandomPersonIndex() const;
     

};

