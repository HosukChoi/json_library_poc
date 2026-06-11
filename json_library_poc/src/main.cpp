#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

// ----------------------------------------------------------------
// 1. JSON 문자열 -> string 값 접근
// ----------------------------------------------------------------
static void demo_string_access(const json& j)
{
    std::cout << "\n=== [1] String Access ===\n";

    std::string app_name = j["app_name"].get<std::string>();
    std::string version  = j["version"].get<std::string>();
    int         port     = j["server"]["port"].get<int>();
    bool        debug    = j["debug"].get<bool>();

    std::cout << "app_name : " << app_name << "\n";
    std::cout << "version  : " << version  << "\n";
    std::cout << "port     : " << port     << "\n";
    std::cout << "debug    : " << std::boolalpha << debug << "\n";

    // 전체를 다시 JSON 문자열로 직렬화
    std::cout << "\n-- 전체 직렬화(pretty) --\n";
    std::cout << j.dump(2) << "\n";
}

// ----------------------------------------------------------------
// 2. 플랫 오브젝트 -> unordered_map<string, string>
// ----------------------------------------------------------------
static void demo_flat_to_map(const json& j)
{
    std::cout << "\n=== [2] Flat Object -> unordered_map ===\n";

    // server 섹션: 모든 값을 문자열로 변환해 맵에 저장
    const json& server = j["server"];
    std::unordered_map<std::string, std::string> server_map;

    for (auto& [key, val] : server.items())
    {
        if (val.is_string())
            server_map[key] = val.get<std::string>();
        else
            server_map[key] = val.dump(); // 숫자·bool 등은 dump()로 문자열화
    }

    for (const auto& [k, v] : server_map)
        std::cout << "  server[" << k << "] = " << v << "\n";
}

// ----------------------------------------------------------------
// 3. 중첩 오브젝트 전체를 unordered_map<string, json>으로
// ----------------------------------------------------------------
static void demo_nested_to_map(const json& j)
{
    std::cout << "\n=== [3] Nested Object -> unordered_map<string,json> ===\n";

    std::unordered_map<std::string, json> top_map = j.get<std::unordered_map<std::string, json>>();

    for (const auto& [k, v] : top_map)
    {
        std::string type_tag;
        if (v.is_object())      type_tag = "[object]";
        else if (v.is_array())  type_tag = "[array]";
        else if (v.is_string()) type_tag = "[string]";
        else if (v.is_number()) type_tag = "[number]";
        else if (v.is_boolean())type_tag = "[bool]";
        else                    type_tag = "[other]";

        std::cout << "  " << type_tag << " " << k << " = " << v.dump() << "\n";
    }
}

// ----------------------------------------------------------------
// 4. 배열 순회
// ----------------------------------------------------------------
static void demo_array(const json& j)
{
    std::cout << "\n=== [4] Array Iteration ===\n";

    // string 배열
    std::cout << "-- tags --\n";
    for (const auto& tag : j["tags"])
        std::cout << "  tag: " << tag.get<std::string>() << "\n";

    // object 배열
    std::cout << "-- users --\n";
    for (const auto& user : j["users"])
    {
        int         id   = user["id"].get<int>();
        std::string name = user["name"].get<std::string>();
        std::string role = user["role"].get<std::string>();
        std::cout << "  id=" << id << "  name=" << name << "  role=" << role << "\n";
    }
}

// ----------------------------------------------------------------
// 5. 안전한 값 조회 (value_or 패턴)
// ----------------------------------------------------------------
static void demo_safe_access(const json& j)
{
    std::cout << "\n=== [5] Safe Access (value / contains) ===\n";

    // value()는 키가 없을 때 기본값 반환
    std::string missing = j.value("nonexistent_key", std::string("DEFAULT"));
    int timeout         = j.value("timeout_ms", 0);

    std::cout << "missing_key   : " << missing  << "\n";
    std::cout << "timeout_ms    : " << timeout  << "\n";

    // contains() 로 존재 확인 후 접근
    if (j.contains("database"))
    {
        const json& db = j["database"];
        std::cout << "db.host       : " << db.value("host", "") << "\n";
        std::cout << "db.port       : " << db.value("port", 0)  << "\n";
    }
}

// ----------------------------------------------------------------
// 6. JSON 직접 빌드 후 직렬화
// ----------------------------------------------------------------
static void demo_build_json()
{
    std::cout << "\n=== [6] Build & Serialize ===\n";

    json output;
    output["status"]  = "ok";
    output["code"]    = 200;
    output["message"] = "hello from C++";

    // unordered_map으로 만들어서 삽입
    std::unordered_map<std::string, std::string> headers = {
        {"Content-Type", "application/json"},
        {"X-Request-Id", "abc-123"},
    };
    output["headers"] = headers;

    output["items"] = json::array({"apple", "banana", "cherry"});

    std::cout << output.dump(2) << "\n";
}

// ----------------------------------------------------------------
// main
// ----------------------------------------------------------------
int main()
{
    // 파일에서 읽기
    const std::string json_path = "data/sample.json";
    std::ifstream ifs(json_path);
    if (!ifs.is_open())
    {
        std::cerr << "Failed to open: " << json_path << "\n";
        std::cerr << "Working directory를 json_library_poc 프로젝트 폴더로 설정하세요.\n";
        return 1;
    }

    json j;
    try
    {
        ifs >> j;
    }
    catch (const json::parse_error& e)
    {
        std::cerr << "Parse error: " << e.what() << "\n";
        return 1;
    }

    demo_string_access(j);
    demo_flat_to_map(j);
    demo_nested_to_map(j);
    demo_array(j);
    demo_safe_access(j);
    demo_build_json();

    std::cout << "\n[Done]\n";
    return 0;
}
