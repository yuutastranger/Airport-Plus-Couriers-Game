#ifndef ERROR_H
#define ERROR_H

#include <iostream>
#include <fstream>
using namespace std;

class Error{
protected:
	string message;

public:
	Error(const string& msg = "Неизвестная ошибка") : message(msg) {}
	virtual ~Error() {}

	virtual string what() const {
		return "error: " + message;
	}
};

class SizeError : public Error {
private:	
	int sizeAllowedLeft;
	int sizeAllowedRight;
	int sizeErr;
public:
	SizeError(int size_allowed_left, int size_allowed_right, int size_err) :
	Error("Wrong size"), sizeAllowedLeft(size_allowed_left),
	sizeAllowedRight(size_allowed_right), sizeErr(size_err){}
	string what() const override { 
		if(sizeErr < sizeAllowedLeft){
			return "Size error: " + message + '\n' + to_string(sizeErr) 
			+ " < " + to_string(sizeAllowedLeft) + '\n'; 
		}
		else{
			return "Size error: " + message + '\n' + to_string(sizeErr)
			+" > " + to_string(sizeAllowedRight) + '\n'; 
		}
	}
};

class MemoryError : public Error {
	// эта ошибка вызывается в случае если мы бытемся содать 
	// обьект с данными которые требуют очень много памяти 
	private:
		size_t requestedSize;
	public:
	MemoryError(size_t size)
	: Error("Not enough memory"), requestedSize(size) {}

	size_t getSize() const { 
		return requestedSize; 
	}
	string what() const override {
		return "memory_error: " + message +
		" (запрошено " + to_string(requestedSize) + " байт)";
	}
};

class FileError : public Error {
	string filename;

public:
	FileError(const string& message, string fname)
	: Error(message), filename(fname) {}

	string getFilename() const { 
		return filename; 
	}

	string what() const override {
		return "FileError: " + message + " [файл: " + filename + "]";
	}
};

#endif