#ifndef __API__
    #define __API__

      #define CPPHTTPLIB_OPENSSL_SUPPORT
      #include "httplib.h"
      #include "secu.hpp"
      #include <mutex>
      #include <string>
      #include <unordered_set>

      class API : public SECU{
        public:
          API();
          void page(httplib::Response& res) const;
          void button(const httplib::Request& req, httplib::Response& res);
          void log(const httplib::Request& req, httplib::Response& res);
          bool isAuthenticated(const httplib::Request& req);

          ~API();
        private:
          // Identifiants des sessions actuellement connectées, gardés en mémoire.
          std::unordered_set<std::string> sessionsActives;
          // Empêche plusieurs requêtes de modifier cette liste en même temps.
          std::mutex verrouSessions;

      };  

#endif