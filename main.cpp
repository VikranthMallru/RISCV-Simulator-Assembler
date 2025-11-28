#include<bits/stdc++.h>

using namespace std;

/*****************************************************************************************************/
/************************************** ASSEMBLER SECTION START **************************************/
/*****************************************************************************************************/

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
            }
            if (s != " " && s != "" && s != "\n")
            {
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

string BreakerAsm(string s, int start, int end)
{
    string out = "";
    for (int i = start; i < end; i++)
    {
        out += s[i];
    }
    return out;
}

vector<string> assembleInstructions(const char* filename)
{
    Tokens t;
    FILE *fp;
    fp = fopen(filename, "r");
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
          {"jal", ""},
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
          {"jal", ""},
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
            {"jal", "j"},
            {"slli", "i"}};
    cmd_len = {
        {"r", 3},
        {"i", 3},
        {"s", 3},
        {"j", 1},
        {"b", 3},
        {"l", 3}
    };

    vector<string> outputs;
    while (!tok.empty())
    {
        string cmd = tok.front();
        tok.pop();
        if (cmd[cmd.length() - 1] == ':')
        {
            continue;
        }
        string instruction = "";
        string cmd_type = type[cmd];
        int length = cmd_len[cmd_type];
        if (strcmp(cmd_type.c_str(), "r") == 0)
        {
            string rd = tok.front();
            tok.pop();
            string rs1 = tok.front();
            tok.pop();
            string rs2 = tok.front();
            tok.pop();
            instruction = f7[cmd] + reg[rs2] + reg[rs1] + f3[cmd] + reg[rd] + op[cmd_type];
        }
        else if (strcmp(cmd_type.c_str(), "i") == 0)
        {
            string rd = tok.front();
            tok.pop();
            string rs1 = tok.front();
            tok.pop();
            int imm = stoi(tok.front());
            tok.pop();
            instruction = decToBinary(imm, 12) + reg[rs1] + f3[cmd] + reg[rd] + op[cmd_type];
        }
        else if (strcmp(cmd_type.c_str(), "l") == 0)
        {
            string rd = tok.front();
            tok.pop();
            int imm = stoi(tok.front());
            tok.pop();
            string rs1 = tok.front();
            tok.pop();
            instruction = decToBinary(imm, 12) + reg[rs1] + f3[cmd] + reg[rd] + op[cmd_type];
        }
        else if (strcmp(cmd_type.c_str(), "s") == 0)
        {
            string rs2 = tok.front();
            tok.pop();
            int imm = stoi(tok.front());
            tok.pop();
            string rs1 = tok.front();
            tok.pop();
            string bina = decToBinary(imm, 12);
            instruction = BreakerAsm(bina, 0, 7) + reg[rs2] + reg[rs1] + f3[cmd] + BreakerAsm(bina, 7, 12) + op[cmd_type];
        }
        else if (strcmp(cmd_type.c_str(), "b") == 0)
        {
            string rs1 = tok.front();
            tok.pop();
            string rs2 = tok.front();
            tok.pop();
            int imm = stoi(tok.front());
            tok.pop();
            string bina = decToBinary(imm, 13);
            instruction = BreakerAsm(bina, 0, 1) + BreakerAsm(bina, 2, 8) + reg[rs2] + reg[rs1] + f3[cmd] + BreakerAsm(bina, 8, 12) + BreakerAsm(bina, 1, 2) + op[cmd_type];
        }
        else if (strcmp(cmd_type.c_str(), "j") == 0)
        {
            if (cmd == "jal")
            {
                string rd = tok.front();
                tok.pop();
                int imm = stoi(tok.front());
                tok.pop();
                string bina = decToBinary(imm, 21);
                instruction = BreakerAsm(bina, 0, 1) + BreakerAsm(bina, 10, 20) + BreakerAsm(bina, 9, 10) + BreakerAsm(bina, 1, 9) + reg[rd] + op[cmd_type];
            }
            else
            {
                string rs1 = tok.front();
                tok.pop();
                instruction = decToBinary(0, 12) + reg[rs1] + f3[cmd] + reg["x0"] + op["jr"];
            }
        }
        outputs.push_back(instruction);
    }
    return outputs;
}

/*****************************************************************************************************/
/*************************************** ASSEMBLER SECTION END ***************************************/
/*****************************************************************************************************/

string signExtend(const string &s, int new_digits)
{
    if (s.size() >= new_digits)
        return s.substr(s.size() - new_digits);
    char sign_bit = s[0];
    string ext(new_digits - s.size(), sign_bit);
    return ext + s;
}

string Breaker(const string &s, int start, int end)
{
    if (start > end || end >= s.length())
    {
        cerr << "ERROR in Breaker: invalid indices" << endl;
        return "";
    }
    return s.substr(start, end - start + 1);
}

int binaryToSignedInt(const std::string &binaryString, int bitWidth)
{
    if (binaryString.empty())
    {
        return 0;
    }

    for (char c : binaryString)
    {
        if (c != '0' && c != '1')
        {
            cerr << "ERROR: Invalid binary string: " << binaryString << endl;
            return 0;
        }
    }
    if (binaryString.length() > bitWidth)
    {
        std::cerr << "Warning: Binary string length exceeds bit width." << std::endl;
    }

    int decimalValue = 0;
    bool isNegative = (binaryString[0] == '1');

    if (isNegative)
    {
        std::string invertedBinary = binaryString;
        for (char &bit : invertedBinary)
        {
            bit = (bit == '0' ? '1' : '0');
        }
        try
        {
            decimalValue = -stoll(invertedBinary, nullptr, 2) - 1;
        }
        catch (const std::exception &e)
        {
            cerr << "ERROR in stoll: " << e.what() << endl;
            cerr << "String: " << invertedBinary << endl;
            return 0;
        }
    }
    else
    {
        try
        {
            decimalValue = stoll(binaryString, nullptr, 2);
        }
        catch (const std::exception &e)
        {
            cerr << "ERROR in stoll: " << e.what() << endl;
            cerr << "String: " << binaryString << endl;
            return 0;
        }
    }

    return decimalValue;
}

int binaryToUnsignedInt(const std::string &binaryString)
{
    if (binaryString.empty())
        return 0;
    return stoi(binaryString, nullptr, 2);
}

typedef struct CW
{
    bool regRead;
    bool regWrite;
    bool ALUsrc;
    bool memRead;
    bool memWrite;
    bool mem2reg;
    bool branch;
    bool jump;
    string ALUOp;
} CW;

// Pipeline register structures
struct IF_ID
{
    string instruction;
    int PC;
    bool valid;
    
    IF_ID() : instruction(""), PC(0), valid(false) {}
};

struct ID_EX
{
    CW cw;
    int rs1_val;
    int rs2_val;
    int rs1;
    int rs2;
    int imm;
    int rd;
    int PC;
    string instruction;
    bool valid;
    
    ID_EX() : rs1_val(0), rs2_val(0), rs1(-1), rs2(-1), imm(0), rd(0), PC(0), instruction(""), valid(false) {}
};

struct EX_MO
{
    CW cw;
    int alu_result;
    int zero_flag;
    int negative_flag;
    int rs2_val;
    int rd;
    int PC;
    bool valid;
    
    EX_MO() : alu_result(0), zero_flag(0), negative_flag(0), rs2_val(0), rd(0), PC(0), valid(false) {}
};

struct MO_WB
{
    CW cw;
    int mem_data;
    int alu_result;
    int rd;
    int PC;
    bool valid;
    
    MO_WB() : mem_data(0), alu_result(0), rd(0), PC(0), valid(false) {}
};

class Processor
{
public:
    int PC;
    unordered_map<string, int> registers;
    
    Processor()
    {
        PC = 0;
        for (int i = 0; i < 32; i++)
        {
            registers.insert({"x" + to_string(i), 0});
        }
    }
    
    void printRegsDebug()
    {
        for (int i = 0; i < 32; i++)
        {
            int val = registers["x" + to_string(i)];
            if (val != 0)
            {
                cout << "  x" << i << " = " << val << endl;
            }
        }
    }
    
    int readReg(int regNum)
    {
        if (regNum == 0) return 0;
        return registers["x" + to_string(regNum)];
    }
    
    void writeReg(int regNum, int value)
    {
        if (regNum != 0)
        {
            registers["x" + to_string(regNum)] = value;
        }
    }

    int immGen(string s)
    {
        string binaryString = "";
        unordered_map<string, string> op;
        op = {{"r", "0110011"},
              {"i", "0010011"},
              {"l", "0000011"},
              {"s", "0100011"},
              {"b", "1100011"},
              {"j", "1101111"},
              {"jr", "1100111"}};
        auto op_code = Breaker(s, 25, 31);
        if (strcmp(op_code.c_str(), op["jr"].c_str()) == 0 || strcmp(op_code.c_str(), op["i"].c_str()) == 0 || strcmp(op_code.c_str(), op["l"].c_str()) == 0)
        {
            binaryString = signExtend(Breaker(s, 0, 11), 32);
        }
        else if (strcmp(op_code.c_str(), op["j"].c_str()) == 0)
        {
            string imm20 = Breaker(s, 0, 0);
            string imm19_12 = Breaker(s, 12, 19);
            string imm11 = Breaker(s, 11, 11);
            string imm10_1 = Breaker(s, 1, 10);
            binaryString = signExtend(imm20 + imm19_12 + imm11 + imm10_1 + "0", 32);
        }
        else if (strcmp(op_code.c_str(), op["b"].c_str()) == 0)
        {
            string imm12 = Breaker(s, 0, 0);
            string imm10_5 = Breaker(s, 1, 6);
            string imm4_1 = Breaker(s, 20, 23);
            string imm11 = Breaker(s, 24, 24);
            binaryString = signExtend(imm12 + imm11 + imm10_5 + imm4_1 + "0", 32);
        }
        else if (strcmp(op_code.c_str(), op["s"].c_str()) == 0)
        {
            binaryString = signExtend(Breaker(s, 0, 6) + Breaker(s, 20, 24), 32);
        }
        return binaryToSignedInt(binaryString, 32);
    }

    string ALUControl(CW cw, string instruction)
    {
        if (cw.ALUOp == "00")
        {
            return "0010";
        }
        else if (cw.ALUOp == "01")
        {
            return "0110";
        }
        else if (cw.ALUOp == "10")
        {
            string funct7 = Breaker(instruction, 0, 6);
            string funct3 = Breaker(instruction, 17, 19);
            if (funct3 == "000" && funct7 == "0000000")
                return "0010";
            else if (funct3 == "000" && funct7 == "0100000")
                return "0110";
            else if (funct3 == "111")
                return "0000";
            else if (funct3 == "110")
                return "0001";
            else if (funct3 == "100")
                return "0011";
            else if (funct3 == "000" && funct7 == "0000001")
                return "1000";
            else if (funct3 == "001")
                return "0100";
        }
        else if (cw.ALUOp == "11")
        {
            string funct3 = Breaker(instruction, 17, 19);
            if (funct3 == "000")
                return "0010";
            else if (funct3 == "111")
                return "0000";
            else if (funct3 == "110")
                return "0001";
            else if (funct3 == "100")
                return "0011";
            else if (funct3 == "001")
                return "0100";
        }
        return "0000";
    }

    pair<int, int> ALU(string ALU_Select, int rs1, int rs2)
    {
        int out = -1;
        if (strcmp(ALU_Select.c_str(), "0000") == 0)
        {
            out = rs1 & rs2;
        }
        else if (strcmp(ALU_Select.c_str(), "0001") == 0)
        {
            out = rs1 | rs2;
        }
        else if (strcmp(ALU_Select.c_str(), "0010") == 0)
        {
            out = rs1 + rs2;
        }
        else if (strcmp(ALU_Select.c_str(), "0011") == 0)
        {
            out = rs1 ^ rs2;
        }
        else if (strcmp(ALU_Select.c_str(), "0100") == 0)
        {
            out = rs1 << rs2;
        }
        else if (strcmp(ALU_Select.c_str(), "0110") == 0)
        {
            out = rs1 - rs2;
        }
        else if (strcmp(ALU_Select.c_str(), "1000") == 0)
        {
            out = rs1 * rs2;
        }
        else
        {
            cerr << "invalid input: " << ALU_Select << endl;
            return {-1, -1};
        }
        return {out, out == 0};
    }

    CW controlUnit(const string &opcode)
    {
        CW cw = {};
        if (opcode == "0110011")
        {
            cw.regRead = true;
            cw.regWrite = true;
            cw.ALUsrc = false;
            cw.memRead = false;
            cw.memWrite = false;
            cw.mem2reg = false;
            cw.branch = false;
            cw.jump = false;
            cw.ALUOp = "10";
        }
        else if (opcode == "0010011")
        {
            cw.regRead = true;
            cw.regWrite = true;
            cw.ALUsrc = true;
            cw.memRead = false;
            cw.memWrite = false;
            cw.mem2reg = false;
            cw.branch = false;
            cw.jump = false;
            cw.ALUOp = "11";
        }
        else if (opcode == "0000011")
        {
            cw.regRead = true;
            cw.regWrite = true;
            cw.ALUsrc = true;
            cw.memRead = true;
            cw.memWrite = false;
            cw.mem2reg = true;
            cw.branch = false;
            cw.jump = false;
            cw.ALUOp = "00";
        }
        else if (opcode == "0100011")
        {
            cw.regRead = true;
            cw.regWrite = false;
            cw.ALUsrc = true;
            cw.memRead = false;
            cw.memWrite = true;
            cw.mem2reg = false;
            cw.branch = false;
            cw.jump = false;
            cw.ALUOp = "00";
        }
        else if (opcode == "1100011")
        {
            cw.regRead = true;
            cw.regWrite = false;
            cw.ALUsrc = false;
            cw.memRead = false;
            cw.memWrite = false;
            cw.mem2reg = false;
            cw.branch = true;
            cw.jump = false;
            cw.ALUOp = "01";
        }
        else if (opcode == "1101111")
        {
            cw.regRead = false;
            cw.regWrite = true;
            cw.ALUsrc = false;
            cw.memRead = false;
            cw.memWrite = false;
            cw.mem2reg = false;
            cw.branch = false;
            cw.jump = true;
            cw.ALUOp = "00";
        }
        else if (opcode == "1100111")
        {
            cw.regRead = true;
            cw.regWrite = true;
            cw.ALUsrc = true;
            cw.memRead = false;
            cw.memWrite = false;
            cw.mem2reg = false;
            cw.branch = false;
            cw.jump = true;
            cw.ALUOp = "00";
        }
        return cw;
    }
};

class RAM
{
private:
    vector<string> IM;
    unordered_map<int, int> DataMemory;

public:
    void loadInstructions(const vector<string>& instructions)
    {
        IM = instructions;
    }
    
    int accessMEM(CW cw, int effectiveAddress, int SD_Value)
    {
        int LD_Result = -1;
        auto it = DataMemory.find(effectiveAddress);
        if (cw.memWrite)
        {
            DataMemory[effectiveAddress] = SD_Value;
        }
        if (cw.memRead)
        {
            if (it != DataMemory.end())
            {
                LD_Result = DataMemory.at(effectiveAddress);
            }
            else
            {
                LD_Result = 0;
            }
        }
        return LD_Result;
    }
    
    void traverseMEM()
    {
        if (DataMemory.empty())
        {
            cout << "  [Memory is empty]" << endl;
            return;
        }
        cout << left << setw(20) << "  Address" << setw(15) << "Value" << endl;
        cout << "  " << string(33, '-') << endl;
        for (const auto &u : DataMemory)
        {
            cout << "  " << setw(20) << u.first << setw(15) << u.second << endl;
        }
    }
    
    string InstructionFetch(int instruction_number)
    {
        if (instruction_number / 4 >= IM.size())
            return "";
        return IM[instruction_number / 4];
    }
    
    int getIMSize()
    {
        return IM.size();
    }
};

// Hazard detection: check if we need to stall for load-use hazard
bool detectLoadUseHazard(ID_EX &id_ex, IF_ID &if_id)
{
    if (!id_ex.valid || !if_id.valid) return false;
    
    if (id_ex.cw.memRead && id_ex.rd != 0)
    {
        int rs1 = binaryToUnsignedInt(Breaker(if_id.instruction, 12, 16));
        int rs2 = binaryToUnsignedInt(Breaker(if_id.instruction, 7, 11));
        
        if (id_ex.rd == rs1 || id_ex.rd == rs2)
        {
            return true;
        }
    }
    return false;
}

// Forwarding unit: determines if forwarding is needed
pair<int, int> getForwardedOperands(ID_EX &id_ex, EX_MO &ex_mo, MO_WB &mo_wb, Processor &P)
{
    int alusrc1 = id_ex.rs1_val;
    int alusrc2 = id_ex.rs2_val;
    
    // Forward from EX/MO stage (EX hazard)
    if (ex_mo.valid && ex_mo.cw.regWrite && ex_mo.rd != 0)
    {
        if (ex_mo.rd == id_ex.rs1)
        {
            alusrc1 = ex_mo.alu_result;
        }
        if (ex_mo.rd == id_ex.rs2)
        {
            alusrc2 = ex_mo.alu_result;
        }
    }
    
    // Forward from MO/WB stage (MEM hazard)
    if (mo_wb.valid && mo_wb.cw.regWrite && mo_wb.rd != 0)
    {
        int wb_data = mo_wb.cw.mem2reg ? mo_wb.mem_data : mo_wb.alu_result;
        
        // Only forward if EX/MO stage is not already forwarding
        if (!(ex_mo.valid && ex_mo.cw.regWrite && ex_mo.rd == id_ex.rs1))
        {
            if (mo_wb.rd == id_ex.rs1)
            {
                alusrc1 = wb_data;
            }
        }
        if (!(ex_mo.valid && ex_mo.cw.regWrite && ex_mo.rd == id_ex.rs2))
        {
            if (mo_wb.rd == id_ex.rs2)
            {
                alusrc2 = wb_data;
            }
        }
    }
    
    return {alusrc1, alusrc2};
}
int main()
{
    cout << "=== Assembling instructions from .txt file ===" << endl;
    cout<<"which file to run:";
    string s;
    cin>>s;
    vector<string> assembled = assembleInstructions((s + ".txt").c_str());
    cout << "Assembled " << assembled.size() << " instructions" << endl;
    
    cout << "\n=== Assembled Instructions (Binary) ===" << endl;
    for (int i = 0; i < assembled.size(); i++)
    {
        cout << "PC " << (i*4) << ": " << assembled[i] << endl;
    }
    cout << endl;
    
    Processor P;
    RAM R;
    R.loadInstructions(assembled);
    
    // Pipeline registers
    IF_ID if_id;
    ID_EX id_ex;
    EX_MO ex_mo;
    MO_WB mo_wb;
    
    int clock = 0;
    bool stall = false;
    bool flush = false;
    bool program_finished = false;  // Track if we've reached end of program
    
    while (true)
    {
        clock++;
        int cycleLimit = 1500;
        if (clock > cycleLimit)
        {
            cerr << "\nERROR: Exceeded "<<cycleLimit<<" cycles, possible infinite loop!" << endl;
            break;
        }
        
        // WB stage
        MO_WB next_mo_wb;
        if (mo_wb.valid)
        {
            if (mo_wb.cw.regWrite && mo_wb.rd != 0)
            {
                int write_data = mo_wb.cw.mem2reg ? mo_wb.mem_data : mo_wb.alu_result;
                P.writeReg(mo_wb.rd, write_data);
            }
        }
        
        // MO stage
        EX_MO next_ex_mo;
        if (ex_mo.valid)
        {
            next_mo_wb.cw = ex_mo.cw;
            next_mo_wb.alu_result = ex_mo.alu_result;
            next_mo_wb.rd = ex_mo.rd;
            next_mo_wb.PC = ex_mo.PC;
            next_mo_wb.valid = true;
            
            if (ex_mo.cw.memRead)
            {
                next_mo_wb.mem_data = R.accessMEM(ex_mo.cw, ex_mo.alu_result, 0);
            }
            if (ex_mo.cw.memWrite)
            {
                R.accessMEM(ex_mo.cw, ex_mo.alu_result, ex_mo.rs2_val);
            }
        }
        
        // EX stage
        ID_EX next_id_ex;
        if (id_ex.valid && !flush)
        {
            // Get forwarded operands
            auto forwarded = getForwardedOperands(id_ex, ex_mo, mo_wb, P);
            int alusrc1 = forwarded.first;
            int alusrc2 = id_ex.cw.ALUsrc ? id_ex.imm : forwarded.second;
            
            string alu_control = P.ALUControl(id_ex.cw, id_ex.instruction);
            auto alu_output = P.ALU(alu_control, alusrc1, alusrc2);
            
            next_ex_mo.cw = id_ex.cw;
            next_ex_mo.alu_result = alu_output.first;
            next_ex_mo.zero_flag = alu_output.second;
            next_ex_mo.negative_flag = (alu_output.first < 0);
            next_ex_mo.rs2_val = forwarded.second;
            next_ex_mo.rd = id_ex.rd;
            next_ex_mo.PC = id_ex.PC;
            next_ex_mo.valid = true;
            
            // Check for branch resolution
            if (id_ex.cw.branch)
            {
                string funct3 = Breaker(id_ex.instruction, 17, 19);
                bool branch_taken = false;
                
                if (funct3 == "000")  // beq
                {
                    branch_taken = next_ex_mo.zero_flag;
                }
                else if (funct3 == "100")  // blt
                {
                    branch_taken = next_ex_mo.negative_flag;
                }
                
                if (branch_taken)
                {
                    P.PC = id_ex.PC + id_ex.imm;
                    flush = true;
                }
            }
            else if (id_ex.cw.jump)
            {
                if (id_ex.cw.ALUsrc)  // JALR
                {
                    P.PC = (alusrc1 + id_ex.imm) & ~1;
                }
                else  // JAL
                {
                    P.PC = id_ex.PC + id_ex.imm;
                }
                
                // Write return address
                if (id_ex.rd != 0)
                {
                    next_ex_mo.alu_result = id_ex.PC + 4;
                }
                flush = true;
            }
        }
        
        // ID stage
        IF_ID next_if_id;
        stall = detectLoadUseHazard(id_ex, if_id);
        
        if (if_id.valid && !stall && !flush)
        {
            string opcode = Breaker(if_id.instruction, 25, 31);
            next_id_ex.cw = P.controlUnit(opcode);
            
            int rs1 = binaryToUnsignedInt(Breaker(if_id.instruction, 12, 16));
            int rs2 = binaryToUnsignedInt(Breaker(if_id.instruction, 7, 11));
            int rd = 0;
            
            // Only extract rd for instructions that write to registers
            // NOT for branches (B-type) or stores (S-type)
            if (opcode != "1100011" && opcode != "0100011")
            {
                rd = binaryToUnsignedInt(Breaker(if_id.instruction, 20, 24));
            }
            
            next_id_ex.rs1 = rs1;
            next_id_ex.rs2 = rs2;
            next_id_ex.rs1_val = P.readReg(rs1);
            next_id_ex.rs2_val = P.readReg(rs2);
            next_id_ex.imm = P.immGen(if_id.instruction);
            next_id_ex.rd = rd;
            next_id_ex.PC = if_id.PC;
            next_id_ex.instruction = if_id.instruction;
            next_id_ex.valid = true;
        }
        else if (stall)
        {
            // Insert bubble in ID/EX
            next_id_ex.valid = false;
            // Keep IF/ID the same (don't advance)
            next_if_id = if_id;
        }
        
        // IF stage
        if (!stall && !flush)
        {
            if (P.PC < R.getIMSize() * 4)
            {
                string instruction = R.InstructionFetch(P.PC);
                next_if_id.instruction = instruction;
                next_if_id.PC = P.PC;
                next_if_id.valid = true;
                P.PC += 4;
            }
            else
            {
                // PC has gone past the program - no more instructions to fetch
                program_finished = true;
            }
        }
        else if (flush)
        {
            // Insert bubble in IF/ID
            next_if_id.valid = false;
        }
        
        // Update pipeline registers
        mo_wb = next_mo_wb;
        ex_mo = next_ex_mo;
        if (!stall)
        {
            id_ex = next_id_ex;
            if_id = next_if_id;
        }
        
        flush = false;
        
        // Check termination AFTER updating pipeline
        // All stages empty AND no more instructions to fetch
        if (!if_id.valid && !id_ex.valid && !ex_mo.valid && !mo_wb.valid && program_finished)
        {
            cout << "\n[Pipeline empty - execution complete]" << endl;
            break;
        }
        
        // Print concise status every 10 cycles
        if (clock % 10 == 0)
        {
            cout << "Cycle " << clock << ": ";
            if (if_id.valid) cout << "IF ";
            if (id_ex.valid) cout << "ID ";
            if (ex_mo.valid) cout << "EX ";
            if (mo_wb.valid) cout << "WB ";
            if (stall) cout << "[STALL] ";
            cout << "| x5=" << P.readReg(5) << " x6=" << P.readReg(6) 
                 << " x7=" << P.readReg(7) << " x8=" << P.readReg(8) << endl;
        }
    }

    cout << "\n=== Execution Complete ===" << endl;
    cout << "Total Clock Cycles: " << clock << endl;
    cout << "\n=== Final Register State ===" << endl;
    P.printRegsDebug();
    cout << "\n=== Data Memory Contents ===" << endl;
    R.traverseMEM();

    return 0;
}
