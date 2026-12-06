#include <drogon/HttpAppFramework.h>
#include <json/json.h>
#include <iostream>
#include <functional>

/* NOTES

 & (Address-of) and * (Pointer & Dereference)
 
 */

int main(){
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

