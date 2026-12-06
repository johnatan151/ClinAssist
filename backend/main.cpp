#include <drogon/HttpAppFramework.h>
#include <json/json.h>
#include <iostream>
#include <functional>
#include <string>
#include <vector> 
/* NOTES

 & (Address-of) and * (Pointer & Dereference)
 
 */
struct Passage{
    std::string text;
    int documentId = 0 ;
    int page = 0 ;
    int uniqueId = 0;
};




int main(){

    std::vector<Passage> passages = {
        {"fake test0", 1, 1, 1},
        {"fake test1", 2, 2, 2},
        {"fake test2", 1, 2, 3}
    };
    for(const auto& passage : passages){
        std::cout << passage.text << std::endl;
        std::cout << passage.page << std::endl;
        std::cout << passage.documentId << std::endl;
    }

    drogon::app().registerHandler("/",
                                    [](const drogon::HttpRequestPtr& request,
                                        std::function<void (const drogon::HttpResponsePtr&)>&& callback){ 
                                            auto response = drogon::HttpResponse::newHttpResponse();
                                            std::cout << "Requested path: " << request->path() << '\n';
                                            response->setBody("hello world");
                                            callback(response);
                                        },{drogon::Get});


    drogon::app().registerHandler("/health",
                                            [](const drogon::HttpRequestPtr& request,
                                            std::function<void (const drogon::HttpResponsePtr&)>&& callback){
                                                Json::Value body;
                                                body["status"] = "ok";
                                                body["service"] = "ClinAssist";
                                                auto response = drogon::HttpResponse::newHttpJsonResponse(body);
                                                callback(response);
                                            },{drogon::Get});
    

    drogon::app().addListener("127.0.0.1", 8080);
    drogon::app().run();
    return 0;
}

