#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <curl/curl.h>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

// Callback function for curl
size_t WriteCallback(void* contents, size_t size, size_t nmemb, std::string* response) {
    size_t totalSize = size * nmemb;
    response->append((char*)contents, totalSize);
    return totalSize;
}

// Struct to hold article data
struct Article {
    std::string name;
    int comments;
    
    Article(std::string n, int c) : name(n), comments(c) {}
};

// Comparison function for sorting
bool compareArticles(const Article& a, const Article& b) {
    if (a.comments != b.comments) {
        return a.comments > b.comments;  // Higher comments first
    }
    return a.name > b.name;  // Alphabetically decreasing
}

std::string fetchPage(int page) {
    CURL* curl;
    CURLcode res;
    std::string response;
    
    curl = curl_easy_init();
    if (curl) {
        std::string url = "https://jsonmock.hackerrank.com/api/articles?page=" + std::to_string(page);
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 30L);
        
        res = curl_easy_perform(curl);
        curl_easy_cleanup(curl);
    }
    return response;
}

std::vector<std::string> topArticles(int limit) {
    std::vector<Article> articles;
    int totalPages = 1;
    
    // Fetch first page to get total_pages
    std::string firstPageResponse = fetchPage(1);
    json firstPageData = json::parse(firstPageResponse);
    totalPages = firstPageData["total_pages"];
    
    // Process first page
    for (auto& article : firstPageData["data"]) {
        std::string title = article.value("title", "");
        std::string storyTitle = article.value("story_title", "");
        
        std::string name;
        if (!title.empty() && title != "null") {
            name = title;
        } else if (!storyTitle.empty() && storyTitle != "null") {
            name = storyTitle;
        } else {
            continue;  // Skip if both are null/empty
        }
        
        int comments = article.value("num_comments", 0);
        articles.push_back(Article(name, comments));
    }
    
    // Fetch remaining pages
    for (int page = 2; page <= totalPages; page++) {
        std::string response = fetchPage(page);
        json pageData = json::parse(response);
        
        for (auto& article : pageData["data"]) {
            std::string title = article.value("title", "");
            std::string storyTitle = article.value("story_title", "");
            
            std::string name;
            if (!title.empty() && title != "null") {
                name = title;
            } else if (!storyTitle.empty() && storyTitle != "null") {
                name = storyTitle;
            } else {
                continue;
            }
            
            int comments = article.value("num_comments", 0);
            articles.push_back(Article(name, comments));
        }
    }
    
    // Sort articles
    std::sort(articles.begin(), articles.end(), compareArticles);
    
    // Get top 'limit' article names
    std::vector<std::string> result;
    int takeCount = std::min(limit, (int)articles.size());
    for (int i = 0; i < takeCount; i++) {
        result.push_back(articles[i].name);
    }
    
    return result;
}

// Test function (would need to link with libcurl and nlohmann/json)
int main() {
    std::vector<std::string> result = topArticles(2);
    for (const auto& name : result) {
        std::cout << name << std::endl;
    }
    return 0;
}