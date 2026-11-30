#ifndef FILEPROCESSOR_H
#define FILEPROCESSOR_H

#include <string>
#include <iostream>

bool containsTwoDigitNumber(const std::string& line);
void processFile(const std::string& filename, std::ostream& out);
void createFileInteractive(const std::string& filename, std::istream& in, std::ostream& out);

#endif