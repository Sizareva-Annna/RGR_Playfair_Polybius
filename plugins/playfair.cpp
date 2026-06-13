#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <cctype>
#include "../src/cipher_api.h"
using namespace std;

static const string ALPHABET = "ABCDEFGHIKLMNOPQRSTUVWXYZ";
static string lastResult;

static char normalizeChar(char ch){ ch=(char)toupper((unsigned char)ch); return ch=='J'?'I':ch; }
static bool isLatinLetter(char ch){ ch=normalizeChar(ch); return ALPHABET.find(ch)!=string::npos; }

static vector<vector<char>> buildSquare(const string& key){
    string used, source = key + ALPHABET;
    for(char ch: source){ ch=normalizeChar(ch); if(isLatinLetter(ch) && used.find(ch)==string::npos) used.push_back(ch); }
    vector<vector<char>> sq(5, vector<char>(5)); int k=0;
    for(int i=0;i<5;i++) for(int j=0;j<5;j++) sq[i][j]=used[k++];
    return sq;
}
static map<char,pair<int,int>> positions(const vector<vector<char>>& sq){
    map<char,pair<int,int>> p; for(int i=0;i<5;i++) for(int j=0;j<5;j++) p[sq[i][j]]={i,j}; return p;
}
static string onlyLetters(const string& text){ string r; for(char ch:text){ ch=normalizeChar(ch); if(isLatinLetter(ch)) r.push_back(ch);} return r; }
static string prepare(const string& text){
    string src=onlyLetters(text), r;
    for(size_t i=0;i<src.size();){ char a=src[i], b=(i+1<src.size()?src[i+1]:'X'); if(a==b){r+=a; r+='X'; i++;} else {r+=a; r+=b; i+=2;} }
    if(r.size()%2) r+='X'; return r;
}

extern "C" const char* cipher_name(){ return "Шифр Плейфера"; }

extern "C" const char* cipher_encrypt(const char* text, const char* key){
    auto sq=buildSquare(key?key:""); auto pos=positions(sq); string src=prepare(text?text:""); string res;
    for(size_t i=0;i<src.size();i+=2){ char a=src[i], b=src[i+1]; auto [r1,c1]=pos[a]; auto [r2,c2]=pos[b];
        if(r1==r2){ res+=sq[r1][(c1+1)%5]; res+=sq[r2][(c2+1)%5]; }
        else if(c1==c2){ res+=sq[(r1+1)%5][c1]; res+=sq[(r2+1)%5][c2]; }
        else { res+=sq[r1][c2]; res+=sq[r2][c1]; }
    }
    lastResult=res; return lastResult.c_str();
}

extern "C" const char* cipher_decrypt(const char* text, const char* key){
    auto sq=buildSquare(key?key:""); auto pos=positions(sq); string src=onlyLetters(text?text:""); if(src.size()%2) src+='X'; string res;
    for(size_t i=0;i<src.size();i+=2){ char a=src[i], b=src[i+1]; auto [r1,c1]=pos[a]; auto [r2,c2]=pos[b];
        if(r1==r2){ res+=sq[r1][(c1+4)%5]; res+=sq[r2][(c2+4)%5]; }
        else if(c1==c2){ res+=sq[(r1+4)%5][c1]; res+=sq[(r2+4)%5][c2]; }
        else { res+=sq[r1][c2]; res+=sq[r2][c1]; }
    }
    lastResult=res; return lastResult.c_str();
}
