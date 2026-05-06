#include <algorithm>
#include <curl/curl.h>
#include <string>
#include <vector>
#include <nlohmann/json.hpp>

using json = nlohmann::json;
using namespace std;

namespace {
size_t writeBody(void* data, size_t size, size_t chunks, void* outBuffer) {
    size_t bytes = size * chunks;
    string* body = static_cast<string*>(outBuffer);
    body->append(static_cast<char*>(data), bytes);
    return bytes;
}

bool loadPage(int pageNo, json& pageJson) {
    CURL* handle = curl_easy_init();
    if (handle == nullptr) {
        return false;
    }

    string body;
    string url = "https://jsonmock.hackerrank.com/api/articles?page=" +
                 to_string(pageNo);

    curl_easy_setopt(handle, CURLOPT_URL, url.c_str());
    curl_easy_setopt(handle, CURLOPT_WRITEFUNCTION, writeBody);
    curl_easy_setopt(handle, CURLOPT_WRITEDATA, &body);
    curl_easy_setopt(handle, CURLOPT_FOLLOWLOCATION, 1L);

    CURLcode curlCode = curl_easy_perform(handle);
    long status = 0;
    curl_easy_getinfo(handle, CURLINFO_RESPONSE_CODE, &status);
    curl_easy_cleanup(handle);

    if (curlCode != CURLE_OK || status != 200) {
        return false;
    }

    pageJson = json::parse(body);
    return true;
}
}  

vector<string> topArticles(int limit) {
    struct Row {
        string articleName;
        int commentCount;
    };

    vector<Row> rows;
    json first;

    if (!loadPage(1, first)) {
        return {};
    }

    int pageCount = first.value("total_pages", 0);

    auto addRowsFromPage = [&](const json& pageJson) {
        if (!pageJson.contains("data") || !pageJson["data"].is_array()) {
            return;
        }

        for (const auto& entry : pageJson["data"]) {
            string articleName;

            if (entry.contains("title") && !entry["title"].is_null()) {
                articleName = entry["title"].get<string>();
            } else if (entry.contains("story_title") &&
                       !entry["story_title"].is_null()) {
                articleName = entry["story_title"].get<string>();
            } else {
                continue;
            }

            int commentCount = 0;
            if (entry.contains("num_comments") && !entry["num_comments"].is_null()) {
                commentCount = entry["num_comments"].get<int>();
            }

            rows.push_back({articleName, commentCount});
        }
    };

    addRowsFromPage(first);

    for (int pageNo = 2; pageNo <= pageCount; ++pageNo) {
        json pageJson;
        if (loadPage(pageNo, pageJson)) {
            addRowsFromPage(pageJson);
        }
    }

    sort(rows.begin(), rows.end(),
         [](const Row& left, const Row& right) {
             if (left.commentCount != right.commentCount) {
                 return left.commentCount > right.commentCount;
             }
             return left.articleName > right.articleName;
         });

    vector<string> topNames;
    for (int i = 0; i < limit && i < static_cast<int>(rows.size()); ++i) {
        topNames.push_back(rows[i].articleName);
    }

    return topNames;
}
