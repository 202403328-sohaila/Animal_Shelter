#ifndef ANIMAL_SHELTER_H
#define ANIMAL_SHELTER_H

#include <string>

struct Animal;
class AnimalList;
class AnimalBST;
class AdoptionQueue;
class AdoptionStack;

int readInt(const std::string& prompt);
std::string readText(const std::string& prompt);
int readNonNegativeInt(const std::string& prompt);
void printAnimal(const Animal& animal);
void addAnimal(AnimalList& list, AnimalBST& bst, const AdoptionStack& history);
void deleteAnimal(AnimalList& list, AnimalBST& bst);
void updateAnimal(AnimalList& list, AnimalBST& bst);
void searchById(const AnimalBST& bst);
void requestAdoption(AnimalList& list, AnimalBST& bst, AdoptionQueue& queue);
void processNextAdoption(AnimalList& list, AnimalBST& bst, AdoptionQueue& queue, AdoptionStack& history);
void undoLastAdoption(AnimalList& list, AnimalBST& bst, AdoptionStack& history);
void showStatus(const AnimalList& list, const AnimalBST& bst, const AdoptionQueue& queue, const AdoptionStack& history);
void printMenu();

#endif
