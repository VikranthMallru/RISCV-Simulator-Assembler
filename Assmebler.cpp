#include <bits/stdc++.h>
using namespace std;

class Tokens
{
private:
 queue<string> tokens;
 char c;
 string s = "";

public:
 queue<string> tokenize(FILE *fp)
 {
 if (fp == NULL)
 {
 perror("Error opening file");
 return tokens;
 }

 if (fp)
 {
 while ((c = getc(fp)) != EOF)
 {
 if (c == ' ' || c == ',' || c == '\n' || c == '(')
 {
 if (s != " " && s != "" && s != "\n")
 {
 tokens.push(s);
 s = "";
 }
 }
 else
 {
 if (c != ')')
 {

 s += c;
 }
 }
 // putchar(c);
 }
 if (s != " " && s != "" && s != "\n")
 { // for EOF ka value
 tokens.push(s);
 s = "";
 }

 fclose(fp);
 }
 return tokens;
 }
};

string findTwosComplement(string str)
{
 int n = str.length();

 int i;
 for (i = n - 1; i >= 0; i--)
 {
 if (str[i] == '1')
 break;
 }
 if (i == -1)
 return '1' + str;
 for (int k = i - 1; k >= 0; k--)
 {
 if (str[k] == '1')
 str[k] = '0';
 else
 str[k] = '1';
 }
 return str;
}

string decToBinary(int n, int l)
{
 int negFlag = 0;
 if (n < 0)
 {
 negFlag = 1;
 n = -n;
 }
 string bin = "";
 while (n > 0)
 {
 int bit = n % 2;
 bin.push_back('0' + bit);
 n /= 2;
 }
 while (bin.length() != l)
 {
 bin += "0";
 }
 reverse(bin.begin(), bin.end());

 if (negFlag)
 {
 return findTwosComplement(bin);
 }

 return bin;
}

string Breaker(string s, int start, int end)
{

 string out = "";
 for (int i = start; i < end; i++)
 {
 out += s[i];
 }

 return out;
}

int main()
{

 Tokens t;
 FILE *fp;
 fp = fopen("factorial.txt", "r");
 auto tok = t.tokenize(fp);

 unordered_map<string, string> f3;
 unordered_map<string, string> f7;
 unordered_map<string, string> op;
 unordered_map<string, string> reg;
 unordered_map<string, string> type;

 unordered_map<string, int> cmd_len;

 f3 = {{"mul", "000"},
 {"add", "000"},
 {"addi", "000"},
 {"lw", "010"},
 {"sw", "010"},
 {"blt", "100"},
 {"beq", "000"},
 {"j", ""},
 {"jr", "000"},
 {"slli", "001"}};

 f7 = {{"mul", "0000001"},
 {"add", "0000000"},
 {"addi", ""},
 {"lw", ""},
 {"sw", ""},
 {"blt", ""},
 {"beq", ""},
 {"j", ""},
 {"jr", ""},
 {"slli", "0000000"}};

 op = {{"r", "0110011"},
 {"i", "0010011"},
 {"l", "0000011"},
 {"s", "0100011"},
 {"b", "1100011"},
 {"j", "1101111"},
 {"jr", "1100111"}};

 reg = {
 {"x0", "00000"}, {"x1", "00001"}, {"x2", "00010"}, {"x3", "00011"}, {"x4", "00100"}, {"x5", "00101"}, {"x6", "00110"}, {"x7", "00111"}, {"x8", "01000"}, {"x9", "01001"}, {"x10", "01010"}, {"x11", "01011"}, {"x12", "01100"}, {"x13", "01101"}, {"x14", "01110"}, {"x15", "01111"}, {"x16", "10000"}, {"x17", "10001"}, {"x18", "10010"}, {"x19", "10011"}, {"x20", "10100"}, {"x21", "10101"}, {"x22", "10110"}, {"x23", "10111"}, {"x24", "11000"}, {"x25", "11001"}, {"x26", "11010"}, {"x27", "11011"}, {"x28", "11100"}, {"x29", "11101"}, {"x30", "11110"}, {"x31", "11111"},
 // abi names
 {"sp", "00010"},
 {"ra", "00001"},
 {"s0", "01000"},
 {"a0", "01010"},
 {"a1", "01011"},
 {"a2", "01100"},
 {"a3", "01101"},
 {"a4", "01110"},
 {"a5", "01111"},
 {"a6", "10000"},
 {"a7", "10001"}};

 type = {{"mul", "r"},
 {"add", "r"},
 {"addi", "i"},
 {"lw", "l"},
 {"sw", "s"},
 {"blt", "b"},
 {"beq", "b"},
 {"j", "j"},
 {"jr", "j"},
 {"slli", "i"}};

 cmd_len = {
 {"r", 3},
 {"i", 3},
 {"s", 3},
 {"j", 1},
 {"b", 3},
 {"l", 3}

 };

 // cout<<'\n'<<decToBinary(-48,8)<<'\n';

 // store all outputs first
 vector<string> outputs;

 while (!tok.empty())
 {
 // cout<<tok.front()<<"|";
 // cout<<"\n"<<type[tok.front()]<<"\n";

 if (type[tok.front()] == "r")
 {
 string out = "";
 string read[cmd_len["r"] + 1];

 for (int i = 0; i < cmd_len["r"] + 1; i++)
 {
 read[i] = tok.front();
 tok.pop();
 }
 out = f7[read[0]] + reg[read[2]] + reg[read[3]] + f3[read[0]] + reg[read[1]] + op[type[read[0]]];
 outputs.push_back(out);
 }

 else if (type[tok.front()] == "i" || type[tok.front()] == "l")
 {
 string out = "";
 string read[cmd_len["i"] + 1];

 for (int i = 0; i < cmd_len["i"] + 1; i++)
 {
 read[i] = tok.front();
 tok.pop();
 }
 if (read[0] == "lw")
 {
 out = decToBinary(stoi(read[2]), 12) + reg[read[3]] + f3[read[0]] + reg[read[1]] + op[type[read[0]]];
 }
 else if (read[0] == "slli")
 {
 out = f7[read[0]] + decToBinary(stoi(read[3]), 5) + reg[read[2]] + f3[read[0]] + reg[read[1]] + op["i"];
 }
 else
 {
 out = decToBinary(stoi(read[3]), 12) + reg[read[2]] + f3[read[0]] + reg[read[1]] + op[type[read[0]]];
 }

 outputs.push_back(out);
 }
 else if (type[tok.front()] == "s")
 {
 string out = "";
 string read[cmd_len["s"] + 1];

 for (int i = 0; i < cmd_len["s"] + 1; i++)
 {
 read[i] = tok.front();
 tok.pop();
 }
 // if(read[0]=="lw"){
 // out = decToBinary(stoi(read[2]),12) + reg[read[3]] + f3[read[0]] + reg[read[1]] + op[type[read[0]]];
 // }else{
 // out = decToBinary(stoi(read[3]),12) + reg[read[1]] + f3[read[0]] + reg[read[2]] + op[type[read[0]]];
 // }type[tok.front()]=="j"

 out = Breaker(decToBinary(stoi(read[2]), 12), 0, 7) + reg[read[1]] + reg[read[3]] + f3[read[0]] + Breaker(decToBinary(stoi(read[2]), 12), 7, 12) + op[type[read[0]]];
 outputs.push_back(out);
 }
 else if (type[tok.front()] == "j")
 {
 string out = "";
 string read[cmd_len["j"] + 1];

 for (int i = 0; i < cmd_len["j"] + 1; i++)
 {
 read[i] = tok.front();
 tok.pop();
 }
 if (read[0] == "j")
 {
 // j type scrambled immediate encoding imm[20|10:1|11|19:12]
 string imm21 = decToBinary(stoi(read[1]), 21);
 string imm_j = string(1, imm21[0]) + Breaker(imm21, 10, 20) + string(1, imm21[9]) + Breaker(imm21, 1, 9);
 out = imm_j + reg["ra"] + op[type[read[0]]];
 }
 else
 {
 out = decToBinary(0, 12) + reg["x0"] + f3[read[0]] + reg["ra"] + op[read[0]];
 }
 outputs.push_back(out);
 }

 else if (type[tok.front()] == "b")
 {
 string out = "";
 string read[cmd_len["b"] + 1];

 for (int i = 0; i < cmd_len["b"] + 1; i++)
 {
 read[i] = tok.front();
 tok.pop();
 }
 // if(read[0] == "j"){
 // out = decToBinary(stoi(read[1]),20) + reg["ra"] + op[type[read[0]]];

 //}
 // else{
 // out = decToBinary(0,12) + reg["x0"] + f3[read[0]] + reg["ra"] + op[read[0]];
 //}
 // b type scrambled immediate encoding imm[12|10:5] and imm[4:1|11]
 string imm13 = decToBinary(stoi(read[3]), 13);
 string imm_upper = string(1, imm13[0]) + Breaker(imm13, 2, 8); // imm[12|10:5]
 string imm_lower = Breaker(imm13, 8, 12) + string(1, imm13[1]); // imm[4:1|11]
 out = imm_upper + reg[read[2]] + reg[read[1]] + f3[read[0]] + imm_lower + op[type[read[0]]];
 outputs.push_back(out);
 }
 else
 {
 tok.pop();
 }
 }

 // print all outputs in required format
 for (int i = 0; i < outputs.size(); i++)
 {
 cout << "\"" << outputs[i] << "\"";
 if (i != outputs.size() - 1)
 {
 cout << ",";
 }
 cout << "\n";
 }
}