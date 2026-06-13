#include <iostream>
#include <vector>
#include <string>
#include <filesystem>
#include <dlfcn.h>
#include "cipher_api.h"
using namespace std;
namespace fs = std::filesystem;

struct Plugin { void* handle; string path; string name; cipher_encrypt_func encrypt; cipher_decrypt_func decrypt; };

int main(){
    setlocale(LC_ALL, "");
    string password; cout << "Введите пароль: "; getline(cin, password);
    if(password != "student"){ cout << "Ошибка: неверный пароль\n"; return 0; }

    vector<Plugin> plugins;
    for(const auto& entry: fs::directory_iterator("./lib")){
        if(entry.path().extension() == ".so"){
            void* h = dlopen(entry.path().c_str(), RTLD_LAZY);
            if(!h){ cerr << "Ошибка загрузки библиотеки: " << dlerror() << endl; continue; }
            auto name = (cipher_name_func)dlsym(h, "cipher_name");
            auto enc = (cipher_encrypt_func)dlsym(h, "cipher_encrypt");
            auto dec = (cipher_decrypt_func)dlsym(h, "cipher_decrypt");
            if(name && enc && dec) plugins.push_back({h, entry.path().string(), name(), enc, dec});
            else { cerr << "Библиотека не подходит: " << entry.path() << endl; dlclose(h); }
        }
    }
    if(plugins.empty()){ cout << "В папке lib не найдено библиотек .so\n"; return 0; }

    while(true){
        cout << "\n=== Главное меню ===\n";
        for(size_t i=0;i<plugins.size();++i) cout << i+1 << ". " << plugins[i].name << endl;
        cout << "0. Выход\nВыберите шифр: ";
        int n; cin >> n; cin.ignore();
        if(n==0) break;
        if(n<1 || n>(int)plugins.size()){ cout << "Ошибка: нет такого пункта\n"; continue; }
        Plugin& p = plugins[n-1];
        cout << "1. Зашифровать\n2. Расшифровать\nВыберите действие: ";
        int act; cin >> act; cin.ignore();
        string text,key;
        cout << "Введите текст: "; getline(cin,text);
        cout << "Введите ключ, если нужен. Для Полибия можно оставить пустым: "; getline(cin,key);
        if(act==1) cout << "Результат: " << p.encrypt(text.c_str(), key.c_str()) << endl;
        else if(act==2) cout << "Результат: " << p.decrypt(text.c_str(), key.c_str()) << endl;
        else cout << "Ошибка: нет такого действия\n";
    }
    for(auto& p:plugins) dlclose(p.handle);
    cout << "Работа завершена\n";
    return 0;
}
