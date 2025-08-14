#include "index.hpp"

void index_api(httplib::Server& server) {
    server.Get("/", [](auto&, auto& res) {
        res.set_content("<!DOCTYPE html><html><body><a href='/item'>Go to Items</a></body></html>", "text/html");
    }) ;
}