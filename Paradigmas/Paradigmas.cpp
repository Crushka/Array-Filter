#include <iostream>
#include <vector>
#include <cmath>
#include <string>
using namespace std;

void printArray(vector<int>& arr, int index = 0) {
	if (index >= arr.size()) {
		cout << endl;
		return;
	}
	cout << arr[index] << (index < arr.size() - 1 ? ", " : "");
	printArray(arr, index + 1);
}

vector<int> parseString(const string& str, int position = 0) {
	if (position >= str.length()) {
		return {};
	}

	int comma_position = str.find(',', position);
	string number_str = str.substr(position, comma_position - position);

	int current_number = stoi(number_str);

	if (comma_position == string::npos) {
		return { current_number };
	}

	vector<int> tail = parseString(str, comma_position + 1);
	tail.insert(tail.begin(), current_number);

	return tail;
}

template <typename Predicate>
vector<int> filter(const vector<int>& arr, Predicate pred, int index = 0) {
	if (index >= arr.size()) {
		return {};
	}

	vector<int> tail = filter(arr, pred, index + 1);

	if (pred(arr[index])) {
		tail.insert(tail.begin(), arr[index]);
	}

	return tail;
}

template <typename Transformer>
vector<int> transform(const vector<int>& arr, Transformer trans, int index = 0) {
	if (index >= arr.size()) {
		return {};
	}

	vector<int> tail = transform(arr, trans, index + 1);

	tail.insert(tail.begin(), trans(arr[index]));

	return tail;
}

int main() {
	string input;
	getline(cin, input);

	vector<int> nums = parseString(input);

	auto filterCondition = [](int x) { return x % 3 == 0; };
	auto transformCondition = [](int x) { return pow(x, 2); };

	vector<int> filteredNums = filter(nums, filterCondition);
	vector<int> transformedNums = transform(filteredNums, transformCondition);
	printArray(nums);
	printArray(filteredNums);
	printArray(transformedNums);

	return 0;
}