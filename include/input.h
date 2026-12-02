#ifndef INPUT_H
#define INPUT_H
#include <string>

int readInt(int minimum, int maximum);
double readDouble(double minimum, double maximum);
std::string readRequired();
std::string readChoice(const std::string choices[], int size);
std::string toLower(std::string value);
#endif
