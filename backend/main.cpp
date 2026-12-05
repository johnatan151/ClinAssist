#include <drogon/HttpAppFramework.h>

#include <iostream>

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
    std::cout << "this is inside the drogon main function" << std::endl;
    drogon::app().addListener("127.0.0.1",8080);
    drogon::app().run();
    return 0;
}

