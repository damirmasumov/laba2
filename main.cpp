#include <iostream>
#include <string>
#include <sstream>
#include "httplib.h"
#include "json.hpp"
#include "SequenceException.h"
#include "ArraySequence.h"
#include "ListSequence.h"
#include "BitSequence.h"
#include "ImmutableArraySequence.h"
#include "ImmutableListSequence.h"
#include "SequenceOperations.h"

using json = nlohmann::json;

int MapDouble(int x) { return x * 2; }
bool FilterEven(int x) { return x % 2 == 0; }
int ReduceSum(int a, int b) { return a + b; }

class AppState {
public:
    Sequence<int>* arraySeq = nullptr;
    Sequence<int>* listSeq = nullptr;
    BitSequence* bitsSeq = nullptr;
    bool isImmutableMode = false;

    ~AppState() {
        delete arraySeq;
        delete listSeq;
        delete bitsSeq;
    }

    void UpdateArray(Sequence<int>* newSeq) {
        if (arraySeq != newSeq) {
            delete arraySeq;
            arraySeq = newSeq;
        }
    }

    void UpdateList(Sequence<int>* newSeq) {
        if (listSeq != newSeq) {
            delete listSeq;
            listSeq = newSeq;
        }
    }

    void UpdateBits(BitSequence* newSeq) {
        if (bitsSeq != newSeq) {
            delete bitsSeq;
            bitsSeq = newSeq;
        }
    }
};

class HttpUtils {
public:
    static void SendJson(httplib::Response& res, const json& j) {
        try {
            res.set_content(j.dump(), "application/json");
        } catch (...) {
            res.set_content(R"({"error": "JSON Encoding Error"})", "application/json");
        }
    }

    static int GetIntParam(const httplib::Request& req, const char* key) {
        if (!req.has_param(key)) throw HttpException("Parameter missing: ");
        std::string s = req.get_param_value(key);
        if (s.empty()) throw HttpException("Empty input");
        try {
            return std::stoi(s);
        } catch (...) {
            throw HttpException("Invalid number format");
        }
    }

    template <class T>
    static json SeqToJson(Sequence<T>* seq) {
        json arr = json::array();
        if (!seq) return arr;
        
        SequenceIterator<T>* it = seq->GetIterator();
        while (it->HasNext()) {
            arr.push_back(it->Next());
        }
        delete it;
        
        return arr;
    }

    static json BitsToJson(BitSequence* seq) {
        json arr = json::array();
        if (!seq) return arr;
        
        SequenceIterator<Bit>* it = seq->GetIterator();
        while (it->HasNext()) {
            arr.push_back(it->Next().GetValue()); 
        }
        delete it;
        
        return arr;
    }
};

class ApiController {
private:
    AppState& state;

public:
    ApiController(AppState& appState) : state(appState) {}

    void RegisterRoutes(httplib::Server& svr) {
        
        svr.Get("/settings/toggle_immutable", [&](const httplib::Request& req, httplib::Response& res) {
            std::string val = req.get_param_value("val");
            state.isImmutableMode = (val == "true");
            HttpUtils::SendJson(res, {{"mode", state.isImmutableMode ? "Immutable" : "Mutable"}});
        });

        svr.Get("/array/create", [&](const httplib::Request&, httplib::Response& res) {
            if (state.isImmutableMode) {
                state.UpdateArray(new ImmutableArraySequence<int>());
                HttpUtils::SendJson(res, {{"msg", "СОЗДАН IMMUTABLE ARRAY"}});
            } else {
                state.UpdateArray(new ArraySequence<int>());
                HttpUtils::SendJson(res, {{"msg", "СОЗДАН ОБЫЧНЫЙ ARRAY"}});
            }
        });

        svr.Get("/array/print", [&](const httplib::Request&, httplib::Response& res) {
            json j;
            try {
                if (!state.arraySeq) throw HttpException("Array not created");
                j = {{"size", state.arraySeq->GetLength()}, {"data", HttpUtils::SeqToJson(state.arraySeq)}};
            } catch (const SequenceException& e) { j["error"] = e.what(); }
            HttpUtils::SendJson(res, j);
        });

        svr.Get("/array/append", [&](const httplib::Request& req, httplib::Response& res) {
            json j;
            try {
                if (!state.arraySeq) throw HttpException("Создайте массив!");
                state.UpdateArray(state.arraySeq->Append(HttpUtils::GetIntParam(req, "val")));
                j = {{"msg", "Добавлено"}};
            } catch (const SequenceException& e) { j["error"] = e.what(); }
            HttpUtils::SendJson(res, j);
        });

        svr.Get("/array/prepend", [&](const httplib::Request& req, httplib::Response& res) {
            json j;
            try {
                if (!state.arraySeq) throw HttpException("Создайте массив!");
                state.UpdateArray(state.arraySeq->Prepend(HttpUtils::GetIntParam(req, "val")));
                j = {{"msg", "Добавлено в начало"}};
            } catch (const SequenceException& e) { j["error"] = e.what(); }
            HttpUtils::SendJson(res, j);
        });

        svr.Get("/array/insert", [&](const httplib::Request& req, httplib::Response& res) {
            json j;
            try {
                if (!state.arraySeq) throw HttpException("Создайте массив!");
                int val = HttpUtils::GetIntParam(req, "val");
                int idx = HttpUtils::GetIntParam(req, "idx");
                state.UpdateArray(state.arraySeq->InsertAt(val, idx));
                j = {{"msg", "Вставлено по индексу"}};
            } catch (const SequenceException& e) { j["error"] = e.what(); }
            HttpUtils::SendJson(res, j);
        });

        svr.Get("/array/concat", [&](const httplib::Request& req, httplib::Response& res) {
            json j;
            try {
                if (!state.arraySeq) throw HttpException("Array not created");
                std::string vals = req.get_param_value("vals");
                if (vals.empty()) throw HttpException("Введите числа через запятую");

                ArraySequence<int> tempSeq;
                std::stringstream ss(vals);
                std::string item;
                while (std::getline(ss, item, ',')) {
                    tempSeq.Append(std::stoi(item)); 
                }
                state.UpdateArray(state.arraySeq->Concat(&tempSeq));
                j = {{"msg", "Массивы успешно склеены"}};
            } catch (const SequenceException& e) { j["error"] = e.what(); }
            HttpUtils::SendJson(res, j);
        });

        svr.Get("/list/create", [&](const httplib::Request&, httplib::Response& res) {
            if (state.isImmutableMode) {
                state.UpdateList(new ImmutableListSequence<int>());
                HttpUtils::SendJson(res, {{"msg", "СОЗДАН IMMUTABLE LIST"}});
            } else {
                state.UpdateList(new ListSequence<int>());
                HttpUtils::SendJson(res, {{"msg", "СОЗДАН ОБЫЧНЫЙ LIST"}});
            }
        });

        svr.Get("/list/print", [&](const httplib::Request&, httplib::Response& res) {
            json j;
            try {
                if (!state.listSeq) throw HttpException("List not created");
                j = {{"size", state.listSeq->GetLength()}, {"data", HttpUtils::SeqToJson(state.listSeq)}};
            } catch (const SequenceException& e) { j["error"] = e.what(); }
            HttpUtils::SendJson(res, j);
        });

        svr.Get("/list/append", [&](const httplib::Request& req, httplib::Response& res) {
            json j;
            try {
                if (!state.listSeq) throw HttpException("Создайте список!");
                state.UpdateList(state.listSeq->Append(HttpUtils::GetIntParam(req, "val")));
                j = {{"msg", "Добавлено в список"}};
            } catch (const SequenceException& e) { j["error"] = e.what(); }
            HttpUtils::SendJson(res, j);
        });

        svr.Get("/list/prepend", [&](const httplib::Request& req, httplib::Response& res) {
            json j;
            try {
                if (!state.listSeq) throw HttpException("Создайте список!");
                state.UpdateList(state.listSeq->Prepend(HttpUtils::GetIntParam(req, "val")));
                j = {{"msg", "Добавлено в начало списка"}};
            } catch (const SequenceException& e) { j["error"] = e.what(); }
            HttpUtils::SendJson(res, j);
        });

        svr.Get("/list/insert", [&](const httplib::Request& req, httplib::Response& res) {
            json j;
            try {
                if (!state.listSeq) throw HttpException("Создайте список!");
                int val = HttpUtils::GetIntParam(req, "val");
                int idx = HttpUtils::GetIntParam(req, "idx");
                state.UpdateList(state.listSeq->InsertAt(val, idx));
                j = {{"msg", "Вставлено по индексу"}};
            } catch (const SequenceException& e) { j["error"] = e.what(); }
            HttpUtils::SendJson(res, j);
        });

        svr.Get("/list/concat", [&](const httplib::Request& req, httplib::Response& res) {
            json j;
            try {
                if (!state.listSeq) throw HttpException("List not created");
                std::string vals = req.get_param_value("vals");
                if (vals.empty()) throw HttpException("Введите числа через запятую");

                ListSequence<int> tempSeq;
                std::stringstream ss(vals);
                std::string item;
                while (std::getline(ss, item, ',')) {
                    tempSeq.Append(std::stoi(item));
                }
                state.UpdateList(state.listSeq->Concat(&tempSeq));
                j = {{"msg", "Списки успешно склеены"}};
            } catch (const SequenceException& e) { j["error"] = e.what(); }
            HttpUtils::SendJson(res, j);
        });

        svr.Get("/bits/create", [&](const httplib::Request&, httplib::Response& res) {
            state.UpdateBits(new BitSequence());
            HttpUtils::SendJson(res, {{"msg", "BitSequence created"}});
        });

        svr.Get("/bits/print", [&](const httplib::Request&, httplib::Response& res) {
            json j;
            try {
                if (!state.bitsSeq) throw HttpException("Bits not created");
                j = {{"size", state.bitsSeq->GetLength()}, {"data", HttpUtils::BitsToJson(state.bitsSeq)}};
            } catch (const SequenceException& e) { j["error"] = e.what(); }
            HttpUtils::SendJson(res, j);
        });

        svr.Get("/bits/append", [&](const httplib::Request& req, httplib::Response& res) {
            json j;
            try {
                if (!state.bitsSeq) throw HttpException("Bits not created");
                state.bitsSeq->Append(Bit(HttpUtils::GetIntParam(req, "val")));
                j = {{"msg", "Bit appended"}};
            } catch (const SequenceException& e) { j["error"] = e.what(); }
            HttpUtils::SendJson(res, j);
        });

        svr.Get("/bits/not", [&](const httplib::Request&, httplib::Response& res) {
            json j;
            try {
                if (!state.bitsSeq) throw HttpException("Bits not created");
                state.UpdateBits(state.bitsSeq->Not());
                j = {{"msg", "Inverted"}, {"data", HttpUtils::BitsToJson(state.bitsSeq)}};
            } catch (const SequenceException& e) { j["error"] = e.what(); }
            HttpUtils::SendJson(res, j);
        });

        svr.Get("/bits/and", [&](const httplib::Request& req, httplib::Response& res) {
            json j;
            try {
                if (!state.bitsSeq) throw HttpException("Биты не созданы");
                std::string vals = req.get_param_value("vals");
                if (vals.empty()) throw HttpException("Введите маску через запятую");

                BitSequence second;
                std::stringstream ss(vals);
                std::string item;
                while (std::getline(ss, item, ',')) second.Append(Bit(std::stoi(item)));

                state.UpdateBits(state.bitsSeq->And(&second));
                j = {{"msg", "AND выполнено"}, {"data", HttpUtils::BitsToJson(state.bitsSeq)}};
            } catch (const SequenceException& e) { j["error"] = e.what(); }
            HttpUtils::SendJson(res, j);
        });

        svr.Get("/bits/or", [&](const httplib::Request& req, httplib::Response& res) {
            json j;
            try {
                if (!state.bitsSeq) throw HttpException("Биты не созданы");
                std::string vals = req.get_param_value("vals");
                if (vals.empty()) throw HttpException("Введите маску через запятую");

                BitSequence second;
                std::stringstream ss(vals);
                std::string item;
                while (std::getline(ss, item, ',')) second.Append(Bit(std::stoi(item)));

                state.UpdateBits(state.bitsSeq->Or(&second));
                j = {{"msg", "OR выполнено"}, {"data", HttpUtils::BitsToJson(state.bitsSeq)}};
            } catch (const SequenceException& e) { j["error"] = e.what(); }
            HttpUtils::SendJson(res, j);
        });

        svr.Get("/bits/xor", [&](const httplib::Request& req, httplib::Response& res) {
            json j;
            try {
                if (!state.bitsSeq) throw HttpException("Биты не созданы");
                std::string vals = req.get_param_value("vals");
                if (vals.empty()) throw HttpException("Введите маску через запятую");

                BitSequence second;
                std::stringstream ss(vals);
                std::string item;
                while (std::getline(ss, item, ',')) second.Append(Bit(std::stoi(item)));

                state.UpdateBits(state.bitsSeq->Xor(&second));
                j = {{"msg", "XOR выполнено"}, {"data", HttpUtils::BitsToJson(state.bitsSeq)}};
            } catch (const SequenceException& e) { j["error"] = e.what(); }
            HttpUtils::SendJson(res, j);
        });

        svr.Get("/mapreduce/run_array", [&](const httplib::Request&, httplib::Response& res) {
            json j;
            try {
                if (!state.arraySeq || state.arraySeq->GetLength() == 0) throw HttpException("Empty array");

                Sequence<int>* mapped = Map<int, int>(state.arraySeq, MapDouble);
                Sequence<int>* filtered = Where<int>(state.arraySeq, FilterEven);
                int sum = Reduce<int, int>(state.arraySeq, ReduceSum, 0);

                j = {
                    {"target", "ArraySequence"},
                    {"0_Original", HttpUtils::SeqToJson(state.arraySeq)},
                    {"1_Map_x2", HttpUtils::SeqToJson(mapped)},
                    {"2_Where_Even", HttpUtils::SeqToJson(filtered)},
                    {"3_Reduce_Sum", sum}
                };

                delete mapped; delete filtered;
            } catch (const SequenceException& e) { j["error"] = e.what(); }
            HttpUtils::SendJson(res, j);
        });

        svr.Get("/mapreduce/run_list", [&](const httplib::Request&, httplib::Response& res) {
            json j;
            try {
                if (!state.listSeq || state.listSeq->GetLength() == 0) throw HttpException("Список пуст");

                Sequence<int>* mapped = Map<int, int>(state.listSeq, MapDouble);
                Sequence<int>* filtered = Where<int>(state.listSeq, FilterEven);
                int sum = Reduce<int, int>(state.listSeq, ReduceSum, 0);

                j = {
                    {"target", "ListSequence"},
                    {"0_Original", HttpUtils::SeqToJson(state.listSeq)},
                    {"1_Map_x2", HttpUtils::SeqToJson(mapped)},
                    {"2_Where_Even", HttpUtils::SeqToJson(filtered)},
                    {"3_Reduce_Sum", sum}
                };

                delete mapped; delete filtered;
            } catch (const SequenceException& e) { j["error"] = e.what(); }
            HttpUtils::SendJson(res, j);
        });
    }
};

int main() {
    httplib::Server svr;
    svr.set_mount_point("/", "./");
    svr.set_default_headers({{"Access-Control-Allow-Origin", "*"}});

    AppState appState;
    ApiController api(appState);
    api.RegisterRoutes(svr);

    std::cout << "==========================================" << std::endl;
    std::cout << "СЕРВЕР УСПЕШНО ЗАПУЩЕН!" << std::endl;
    std::cout << "Открой в браузере: http://127.0.0.1:8081/index.html" << std::endl;
    std::cout << "==========================================" << std::endl;
    
    svr.listen("127.0.0.1", 8081);
    return 0;
}