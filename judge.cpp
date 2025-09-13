#include <bits/stdc++.h>
#include <Windows.h>
#include <io.h>
#include <direct.h>
using namespace std;

/*需测试代码和测试点均以"1.in""1.out""1.cpp" "2.in""2.out""2.cpp" 的格式存在和此程序的同一母目录下。类似于：
home:
judge.cpp
textpoint:
1.in
1.out
2.in
2.out
.......
cpps:
1.cpp
2.cpp
*/

const string TESTPOINT_DIR = "textpoint";
const string CPP_DIR = "cpps";
const string TEMP_EXE = "temp_program.exe";

// 编译C++程序
bool compileProgram(const string& cppFile) {
	string command = "g++ -std=c++11 -O2 -o " + TEMP_EXE + " " + cppFile;
	int result = system(command.c_str());
	return result == 0;
}

// 运行程序并获取输出
string runProgram(const string& inputFile) {
	string command = TEMP_EXE + " < " + inputFile + " > temp_output.txt";
	system(command.c_str());
	
	ifstream outputFile("temp_output.txt");
	string output((istreambuf_iterator<char>(outputFile)), 
				  istreambuf_iterator<char>());
	outputFile.close();
	
	// 去除末尾的换行和空格
	while (!output.empty() && (output.back() == '\n' || output.back() == '\r' || output.back() == ' ')) {
		output.pop_back();
	}
	
	return output;
}

// 读取文件内容
string readFile(const string& filename) {
	ifstream file(filename);
	if (!file.is_open()) {
		return "";
	}
	string content((istreambuf_iterator<char>(file)), 
				   istreambuf_iterator<char>());
	file.close();
	
	// 去除末尾的换行和空格
	while (!content.empty() && (content.back() == '\n' || content.back() == '\r' || content.back() == ' ')) {
		content.pop_back();
	}
	
	return content;
}

// 检查目录是否存在，不存在则创建
void checkAndCreateDir(const string& dirName) {
	if (_access(dirName.c_str(), 0) == -1) {
		_mkdir(dirName.c_str());
	}
}

int main() {
	int n, m;
	cout << "请输入需测试代码数和测试点数: ";
	cin >> n >> m;
	
	// 检查并创建必要的目录
	checkAndCreateDir(TESTPOINT_DIR);
	checkAndCreateDir(CPP_DIR);
	
	for (int i = 1; i <= n; i++) {
		string cppFile = CPP_DIR + "/" + to_string(i) + ".cpp";
		
		// 检查cpp文件是否存在
		if (_access(cppFile.c_str(), 0) == -1) {
			cout << "代码文件 " << cppFile << " 不存在，跳过测试" << endl;
			continue;
		}
		
		// 编译程序
		cout << "正在编译 " << cppFile << "..." << endl;
		if (!compileProgram(cppFile)) {
			cout << "编译失败: " << cppFile << endl;
			continue;
		}
		
		vector<int> passedTests;
		vector<int> failedTests;
		int score = 0;
		
		for (int j = 1; j <= m; j++) {
			string inputFile = TESTPOINT_DIR + "/" + to_string(j) + ".in";
			string expectedOutputFile = TESTPOINT_DIR + "/" + to_string(j) + ".out";
			
			// 检查测试文件是否存在
			if (_access(inputFile.c_str(), 0) == -1 || 
				_access(expectedOutputFile.c_str(), 0) == -1) {
				cout << "测试点 " << j << " 的文件不存在，跳过" << endl;
				continue;
			}
			
			// 运行程序并获取输出
			string actualOutput = runProgram(inputFile);
			string expectedOutput = readFile(expectedOutputFile);
			
			// 比较输出
			if (actualOutput == expectedOutput) {
				passedTests.push_back(j);
				score += 10;
			} else {
				failedTests.push_back(j);
			}
		}
		
		// 输出结果
		cout << "\n目前测试代码名: " << cppFile << endl;
		
		cout << "通过测试点: ";
		if (passedTests.empty()) {
			cout << "无";
		} else {
			for (int test : passedTests) {
				cout << test << " ";
			}
		}
		cout << endl;
		
		cout << "未通过测试点: ";
		if (failedTests.empty()) {
			cout << "无";
		} else {
			for (int test : failedTests) {
				cout << test << " ";
			}
		}
		cout << endl;
		
		cout << "得分: " << score << "/" << m * 10 << "\n\n" << endl;
		
		// 清理临时文件
		remove(TEMP_EXE.c_str());
		remove("temp_output.txt");
	}
	
	return 0;
}
