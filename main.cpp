#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <stdexcept>
#include "httplib.h"
#include "json.hpp"
#include "ArraySequence.h"
#include "ListSequence.h"
#include "BitSequence.h"
#include "ImmutableArraySequence.h"
#include "SequenceOperations.h"
#include "ImmutableListSequence.h"

using json = nlohmann::json;

ArraySequence<int>* g_array = nullptr;
ListSequence<int>* g_list = nullptr;
BitSequence* g_bits = nullptr;
bool g_isImmutableMode = false;

int MapDouble(int x) { return x * 2; }
bool FilterEven(int x) { return x % 2 == 0; }
int ReduceSum(int a, int b) { return a + b; }

void Send(httplib::Response& res, const json& j) {
    try {
        res.set_content(j.dump(), "application/json");
    } catch (...) {
        res.set_content(R"({"error": "JSON Encoding Error"})", "application/json");
    }
}

int GetInt(const httplib::Request& req, const char* key) {
    if (!req.has_param(key)) throw std::runtime_error("Parameter missing");
    std::string s = req.get_param_value(key);
    if (s.empty()) throw std::runtime_error("Empty input");
    return std::stoi(s);
}

size_t GetIdx(const httplib::Request& req, const char* key) {
    if (!req.has_param(key)) throw std::runtime_error("Index missing");
    std::string s = req.get_param_value(key);
    if (s.empty()) throw std::runtime_error("Empty index");
    return std::stoull(s);
}

int main() {
    httplib::Server svr;
    svr.set_mount_point("/", "./");
    svr.set_default_headers({{"Access-Control-Allow-Origin", "*"}});
    svr.Get("/array/create", [](const httplib::Request&, httplib::Response& res) {
        if (g_array) delete g_array;
        
        if (g_isImmutableMode) {
            g_array = reinterpret_cast<ArraySequence<int>*>(new ImmutableArraySequence<int>());
            Send(res, {{"status", "OK"}, {"msg", "СОЗДАН IMMUTABLE ARRAY"}});
        } else {
            g_array = new ArraySequence<int>();
            Send(res, {{"status", "OK"}, {"msg", "СОЗДАН ОБЫЧНЫЙ ARRAY"}});
        }
    });
    svr.Get("/settings/toggle_immutable", [](const httplib::Request& req, httplib::Response& res) {
        std::string val = req.get_param_value("val");
        g_isImmutableMode = (val == "true");
        Send(res, {{"status", "OK"}, {"mode", g_isImmutableMode ? "Immutable" : "Mutable"}});
    });

    svr.Get("/array/print", [](const httplib::Request&, httplib::Response& res) {
        json j;
        try {
            if (!g_array) throw std::runtime_error("Array not created");
            std::vector<int> items;
            for (size_t i = 0; i < g_array->GetLength(); ++i) items.push_back(g_array->Get(i));
            j = {{"status", "OK"}, {"size", g_array->GetLength()}, {"data", items}};
        } catch (const std::exception& e) { j["error"] = e.what(); }
          catch (...) { j["error"] = "CRITICAL: Array print crashed!"; }
        Send(res, j);
    });

    svr.Get("/array/append", [](const httplib::Request& req, httplib::Response& res) {
        json j;
        try {
            if (!g_array) throw std::runtime_error("Создайте массив!");
            int val = GetInt(req, "val");
            Sequence<int>* nextVersion = g_array->Append(val);
            
            if (nextVersion != g_array) {
                delete g_array;
                g_array = static_cast<ArraySequence<int>*>(nextVersion);
            }
            
            j = {{"status", "OK"}, {"msg", "Добавлено"}};
        } catch (const std::exception& e) { j["error"] = e.what(); }
          catch (...) { j["error"] = "CRITICAL: Array Append crashed!"; }
        Send(res, j);
    });
    svr.Get("/array/prepend", [](const httplib::Request& req, httplib::Response& res) {
        json j;
        try {
            if (!g_array) throw std::runtime_error("Создайте массив!");
            int val = GetInt(req, "val");
            
            Sequence<int>* nextVersion = g_array->Prepend(val);
            
            if (nextVersion != g_array) {
                delete g_array;
                g_array = static_cast<ArraySequence<int>*>(nextVersion);
            }
            
            j = {{"status", "OK"}, {"msg", "Добавлено в начало"}};
        } catch (const std::exception& e) { j["error"] = e.what(); }
          catch (...) { j["error"] = "CRITICAL: Array Prepend crashed!"; }
        Send(res, j);
    });
    svr.Get("/array/insert", [](const httplib::Request& req, httplib::Response& res) {
        json j;
        try {
            if (!g_array) throw std::runtime_error("Создайте массив!");
            int val = GetInt(req, "val");
            int idx = GetInt(req, "idx");
            
            Sequence<int>* nextVersion = g_array->InsertAt(val, idx);
            
            if (nextVersion != g_array) {
                delete g_array;
                g_array = static_cast<ArraySequence<int>*>(nextVersion);
            }
            
            j = {{"status", "OK"}, {"msg", "Вставлено по индексу"}};
        } catch (const std::exception& e) { j["error"] = e.what(); }
          catch (...) { j["error"] = "CRITICAL: Array InsertAt crashed!"; }
        Send(res, j);
    });
    svr.Get("/array/concat", [](const httplib::Request& req, httplib::Response& res) {
        json j;
        try {
            if (!g_array) throw std::runtime_error("Array not created");
            std::string vals = req.get_param_value("vals");
            if (vals.empty()) throw std::runtime_error("Введите числа через запятую (например: 1,2,3)");

            ArraySequence<int> tempSeq;
            std::stringstream ss(vals);
            std::string item;
            while (std::getline(ss, item, ',')) {
                tempSeq.Append(std::stoi(item));
            }
            Sequence<int>* result = g_array->Concat(&tempSeq);
            delete g_array;
            g_array = static_cast<ArraySequence<int>*>(result);

            j = {{"status", "OK"}, {"msg", "Массивы успешно склеены"}};
        } catch (const std::exception& e) { j["error"] = e.what(); }
          catch (...) { j["error"] = "CRITICAL: Array Concat crashed!"; }
        Send(res, j);
    });
    svr.Get("/list/create", [](const httplib::Request&, httplib::Response& res) {
        if (g_list) delete g_list;
        
        if (g_isImmutableMode) {
            g_list = reinterpret_cast<ListSequence<int>*>(new ImmutableListSequence<int>());
            Send(res, {{"status", "OK"}, {"msg", "СОЗДАН IMMUTABLE LIST"}});
        } else {
            g_list = new ListSequence<int>();
            Send(res, {{"status", "OK"}, {"msg", "СОЗДАН ОБЫЧНЫЙ LIST"}});
        }
    });

    svr.Get("/list/print", [](const httplib::Request&, httplib::Response& res) {
        json j;
        try {
            if (!g_list) throw std::runtime_error("List not created");
            std::vector<int> items;
            for (size_t i = 0; i < g_list->GetLength(); ++i) items.push_back(g_list->Get(i));
            j = {{"status", "OK"}, {"size", g_list->GetLength()}, {"data", items}};
        } catch (const std::exception& e) { j["error"] = e.what(); }
          catch (...) { j["error"] = "CRITICAL: List print crashed!"; }
        Send(res, j);
    });

    svr.Get("/list/append", [](const httplib::Request& req, httplib::Response& res) {
        json j;
        try {
            if (!g_list) throw std::runtime_error("Создайте список!");
            int val = GetInt(req, "val");
            Sequence<int>* nextVersion = g_list->Append(val);
            
            if (nextVersion != g_list) {
                delete g_list;
                g_list = static_cast<ListSequence<int>*>(nextVersion);
            }
            
            j = {{"status", "OK"}, {"msg", "Добавлено в список"}};
        } catch (const std::exception& e) { j["error"] = e.what(); }
          catch (...) { j["error"] = "CRITICAL: List Append crashed!"; }
        Send(res, j);
    });
    svr.Get("/list/prepend", [](const httplib::Request& req, httplib::Response& res) {
        json j;
        try {
            if (!g_list) throw std::runtime_error("Создайте список!");
            int val = GetInt(req, "val");
            
            Sequence<int>* nextVersion = g_list->Prepend(val);
            
            if (nextVersion != g_list) {
                delete g_list;
                g_list = static_cast<ListSequence<int>*>(nextVersion);
            }
            
            j = {{"status", "OK"}, {"msg", "Добавлено в начало списка"}};
        } catch (const std::exception& e) { j["error"] = e.what(); }
          catch (...) { j["error"] = "CRITICAL: List Prepend crashed!"; }
        Send(res, j);
    });
    svr.Get("/list/insert", [](const httplib::Request& req, httplib::Response& res) {
        json j;
        try {
            if (!g_list) throw std::runtime_error("Создайте список!");
            int val = GetInt(req, "val");
            int idx = GetInt(req, "idx"); 
            
            Sequence<int>* nextVersion = g_list->InsertAt(val, idx);
            
            if (nextVersion != g_list) {
                delete g_list;
                g_list = static_cast<ListSequence<int>*>(nextVersion);
            }
            
            j = {{"status", "OK"}, {"msg", "Вставлено по индексу"}};
        } catch (const std::exception& e) { j["error"] = e.what(); }
          catch (...) { j["error"] = "CRITICAL: List InsertAt crashed!"; }
        Send(res, j);
    });
    svr.Get("/list/concat", [](const httplib::Request& req, httplib::Response& res) {
        json j;
        try {
            if (!g_list) throw std::runtime_error("List not created");
            std::string vals = req.get_param_value("vals");
            if (vals.empty()) throw std::runtime_error("Введите числа через запятую (например: 1,2,3)");

            ListSequence<int> tempSeq;
            std::stringstream ss(vals);
            std::string item;
            
            while (std::getline(ss, item, ',')) {
                tempSeq.Append(std::stoi(item));
            }

            Sequence<int>* result = g_list->Concat(&tempSeq);
            
            delete g_list;
            g_list = static_cast<ListSequence<int>*>(result);

            j = {{"status", "OK"}, {"msg", "Списки успешно склеены"}};
        } catch (const std::exception& e) { j["error"] = e.what(); }
          catch (...) { j["error"] = "CRITICAL: List Concat crashed!"; }
        Send(res, j);
    });
    svr.Get("/bits/create", [](const httplib::Request&, httplib::Response& res) {
        if (g_bits) delete g_bits;
        g_bits = new BitSequence();
        Send(res, {{"status", "OK"}, {"msg", "BitSequence created"}});
    });

    svr.Get("/bits/print", [](const httplib::Request&, httplib::Response& res) {
        json j;
        try {
            if (!g_bits) throw std::runtime_error("Bits not created");
            std::vector<int> items;
            for (size_t i = 0; i < g_bits->GetLength(); ++i) items.push_back(g_bits->Get(i).GetValue());
            j = {{"status", "OK"}, {"size", g_bits->GetLength()}, {"data", items}};
        } catch (const std::exception& e) { j["error"] = e.what(); }
          catch (...) { j["error"] = "CRITICAL: Bits print crashed!"; }
        Send(res, j);
    });

    svr.Get("/bits/append", [](const httplib::Request& req, httplib::Response& res) {
        json j;
        try {
            if (!g_bits) throw std::runtime_error("Bits not created");
            g_bits->Append(Bit(GetInt(req, "val")));
            j = {{"status", "OK"}, {"msg", "Bit appended"}};
        } catch (const std::exception& e) { j["error"] = e.what(); }
          catch (...) { j["error"] = "CRITICAL: Bits Append crashed!"; }
        Send(res, j);
    });

    svr.Get("/bits/not", [](const httplib::Request&, httplib::Response& res) {
        json j;
        try {
            if (!g_bits) throw std::runtime_error("Bits not created");
            BitSequence* inverted = g_bits->Not();
            delete g_bits;
            g_bits = inverted;
            std::vector<int> items;
            for (size_t i = 0; i < g_bits->GetLength(); ++i) items.push_back(g_bits->Get(i).GetValue());
            j = {{"status", "OK"}, {"msg", "Inverted"}, {"data", items}};
        } catch (const std::exception& e) { j["error"] = e.what(); }
          catch (...) { j["error"] = "CRITICAL: Bits Not crashed!"; }
        Send(res, j);
    });

    svr.Get("/bits/and", [](const httplib::Request& req, httplib::Response& res) {
        json j;
        try {
            if (!g_bits) throw std::runtime_error("Биты не созданы");
            std::string vals = req.get_param_value("vals");
            if (vals.empty()) throw std::runtime_error("Введите маску через запятую (например: 1,0,1)");

            BitSequence second;
            std::stringstream ss(vals);
            std::string item;
            while (std::getline(ss, item, ',')) second.Append(Bit(std::stoi(item)));

            BitSequence* result = g_bits->And(&second);
            delete g_bits;
            g_bits = result;

            std::vector<int> resData;
            for(size_t i=0; i<g_bits->GetLength(); ++i) resData.push_back(g_bits->Get(i).GetValue());
            j = {{"status", "OK"}, {"msg", "AND выполнено"}, {"data", resData}};
        } catch (const std::exception& e) { j["error"] = e.what(); }
          catch (...) { j["error"] = "CRITICAL: Bits And crashed!"; }
        Send(res, j);
    });

    svr.Get("/bits/or", [](const httplib::Request& req, httplib::Response& res) {
        json j;
        try {
            if (!g_bits) throw std::runtime_error("Биты не созданы");
            std::string vals = req.get_param_value("vals");
            if (vals.empty()) throw std::runtime_error("Введите маску через запятую (например: 1,0,1)");

            BitSequence second;
            std::stringstream ss(vals);
            std::string item;
            while (std::getline(ss, item, ',')) second.Append(Bit(std::stoi(item)));

            BitSequence* result = g_bits->Or(&second);
            delete g_bits;
            g_bits = result;

            std::vector<int> resData;
            for(size_t i=0; i<g_bits->GetLength(); ++i) resData.push_back(g_bits->Get(i).GetValue());
            j = {{"status", "OK"}, {"msg", "OR выполнено"}, {"data", resData}};
        } catch (const std::exception& e) { j["error"] = e.what(); }
          catch (...) { j["error"] = "CRITICAL: Bits Or crashed!"; }
        Send(res, j);
    });

    svr.Get("/bits/xor", [](const httplib::Request& req, httplib::Response& res) {
        json j;
        try {
            if (!g_bits) throw std::runtime_error("Биты не созданы");
            std::string vals = req.get_param_value("vals");
            if (vals.empty()) throw std::runtime_error("Введите маску через запятую (например: 1,0,1)");

            BitSequence second;
            std::stringstream ss(vals);
            std::string item;
            while (std::getline(ss, item, ',')) second.Append(Bit(std::stoi(item)));

            BitSequence* result = g_bits->Xor(&second);
            delete g_bits;
            g_bits = result;

            std::vector<int> resData;
            for(size_t i=0; i<g_bits->GetLength(); ++i) resData.push_back(g_bits->Get(i).GetValue());
            j = {{"status", "OK"}, {"msg", "XOR выполнено"}, {"data", resData}};
        } catch (const std::exception& e) { j["error"] = e.what(); }
          catch (...) { j["error"] = "CRITICAL: Bits Xor crashed!"; }
        Send(res, j);
    });
    svr.Get("/mapreduce/run_array", [](const httplib::Request&, httplib::Response& res) {
        json j;
        try {
            if (!g_array || g_array->GetLength() == 0) throw std::runtime_error("Empty array");
            
            std::vector<int> originalData;
            for (size_t i = 0; i < g_array->GetLength(); ++i) originalData.push_back(g_array->Get(i));

            Sequence<int>* mapped = Map<int, int>(g_array, MapDouble);
            Sequence<int>* filtered = Where<int>(g_array, FilterEven);
            int sum = Reduce<int, int>(g_array, ReduceSum, 0);

            std::vector<int> mapData, filterData;
            for (size_t i = 0; i < mapped->GetLength(); ++i) mapData.push_back(mapped->Get(i));
            for (size_t i = 0; i < filtered->GetLength(); ++i) filterData.push_back(filtered->Get(i));

            delete mapped; delete filtered;
            
            j = {
                {"status", "OK"},
                {"target", "ArraySequence"},
                {"0_Original", originalData},
                {"1_Map_x2", mapData},
                {"2_Where_Even", filterData},
                {"3_Reduce_Sum", sum}
            };
        } catch (const std::exception& e) { j["error"] = e.what(); }
          catch (...) { j["error"] = "CRITICAL: MapReduce crashed!"; }
        Send(res, j);
    });

    svr.Get("/mapreduce/run_list", [](const httplib::Request&, httplib::Response& res) {
        json j;
        try {
            if (!g_list || g_list->GetLength() == 0) throw std::runtime_error("Список пуст");
            std::vector<int> originalData;
            for (size_t i = 0; i < g_list->GetLength(); ++i) {
                originalData.push_back(g_list->Get(i));
            }

            Sequence<int>* mapped = Map<int, int>(g_list, MapDouble);
            Sequence<int>* filtered = Where<int>(g_list, FilterEven);
            int sum = Reduce<int, int>(g_list, ReduceSum, 0);

            std::vector<int> mapData, filterData;
            for (size_t i = 0; i < mapped->GetLength(); ++i) mapData.push_back(mapped->Get(i));
            for (size_t i = 0; i < filtered->GetLength(); ++i) filterData.push_back(filtered->Get(i));

            delete mapped; delete filtered;

            j = {
                {"status", "OK"},
                {"target", "ListSequence"},
                {"0_Original", originalData},
                {"1_Map_x2", mapData},
                {"2_Where_Even", filterData},
                {"3_Reduce_Sum", sum}
            };
        } catch (const std::exception& e) { j["error"] = e.what(); }
          catch (...) { j["error"] = "CRITICAL: List MapReduce crashed!"; }
        Send(res, j);
    });

    std::cout << "==========================================" << std::endl;
    std::cout << "СЕРВЕР УСПЕШНО ЗАПУЩЕН!" << std::endl;
    std::cout << "Открой в браузере: http://127.0.0.1:8081/index.html" << std::endl;
    std::cout << "==========================================" << std::endl;
    
    svr.listen("127.0.0.1", 8081);
    return 0;
}