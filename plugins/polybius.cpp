#include <string>
#include <vector>
#include <map>
#include <sstream>
#include <cctype>
#include "../src/cipher_api.h"
using namespace std;
static const string ALPHABET = "ABCDEFGHIKLMNOPQRSTUVWXYZ";
static string lastResult;
static char normalizeChar(char ch){ ch=(char)toupper((unsigned char)ch); return ch=='J'?'I':ch; }
static bool isLatinLetter(char ch){ ch=normalizeChar(ch); return ALPHABET.find(ch)!=string::npos; }
static vector<vector<char>> square(){ return {{'A','B','C','D','E'},{'F','G','H','I','K'},{'L','M','N','O','P'},{'Q','R','S','T','U'},{'V','W','X','Y','Z'}}; }
static map<char,pair<int,int>> positions(const vector<vector<char>>& sq){ map<char,pair<int,int>> p; for(int i=0;i<5;i++) for(int j=0;j<5;j++) p[sq[i][j]]={i,j}; return p; }
static string onlyLetters(const string& text){ string r; for(char ch:text){ ch=normalizeChar(ch); if(isLatinLetter(ch)) r.push_back(ch);} return r; }
extern "C" const char* cipher_name(){ return "Шифр Полибия"; }
extern "C" const char* cipher_encrypt(const char* text, const char* key){
    (void)key; auto sq=square(); auto pos=positions(sq); string src=onlyLetters(text?text:""); string res;
    for(char ch:src){ auto [r,c]=pos[ch]; res += to_string(r+1)+to_string(c+1)+" "; }
    if(!res.empty()) res.pop_back(); lastResult=res; return lastResult.c_str();
}
extern "C" const char* cipher_decrypt(const char* text, const char* key){
    (void)key; auto sq=square(); string token,res; stringstream ss(text?text:"");
    while(ss>>token){ if(token.size()!=2 || !isdigit(token[0]) || !isdigit(token[1])){res+='?'; continue;} int r=token[0]-'1', c=token[1]-'1'; if(r>=0&&r<5&&c>=0&&c<5) res+=sq[r][c]; else res+='?'; }
    lastResult=res; return lastResult.c_str();
}
