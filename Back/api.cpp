#include "api.hpp"

API::API(){
}


void API::page(httplib::Response& res) const{
    std::ifstream file("index.html");       // Creer juste une variable qui lit le fichier
    
        if (!file.is_open()) {      // Si le fichier "index.html" n'est pas ouvert ont affiche une erreur dans le navigateur
            res.status = 404;
            res.set_content("index.html introuvable", "text/plain");
            return;
        }

        std::string content(        // Permet de mettre le fichier lu sous forme de string et le lit entierement
            (std::istreambuf_iterator<char>(file)),
            std::istreambuf_iterator<char>()
        );
        res.set_content(content, "text/html");      // "set_content" envoie au navigateur, "text/html" dit au navigateur le type de "content"
}

void API::button(const httplib::Request& req, httplib::Response& res){
    if (!isAuthenticated(req)) {
        res.status = 401;
        res.set_content("Authentification requise", "text/plain");
        return;
    }

    std::cout<<"Bouton clique, let's Gooo !!!"<<std::endl;      // Lorsque le serveur recois la requette il affiche un message dans la console
    res.set_content("OK action executée", "text/plain");
}

void API::log(const httplib::Request& req, httplib::Response& res){
        std::string login = req.get_param_value("login");
        std::string password = req.get_param_value("password");
        
        if(checkLog(login, password) == true){
            // Génère une clé de session difficile à deviner.
            unsigned char sessionBytes[crypto_secretbox_KEYBYTES];
            char sessionId[crypto_secretbox_KEYBYTES * 2 + 1];
            randombytes_buf(sessionBytes, sizeof(sessionBytes));
            sodium_bin2hex(sessionId, sizeof(sessionId), sessionBytes, sizeof(sessionBytes));

            {
                std::lock_guard<std::mutex> verrou(verrouSessions);
                sessionsActives.insert(sessionId);
            }

            // Sans Max-Age ni Expires, le navigateur traite ce cookie comme une session.
            res.set_header(
                "Set-Cookie",
                std::string("LOGIN_SESSION=") + sessionId +
                    "; Path=/; HttpOnly; Secure; SameSite=Strict"
            );
            res.set_content("OK action executée", "text/plain");
        }else{
            res.status = 401;
            res.set_content("Login ou mot de passe incorrect", "text/plain");
        }
}

bool API::isAuthenticated(const httplib::Request& req){
    const std::string cookies = req.get_header_value("Cookie"); // Cookies envoyés par le navigateur.
    const std::string cookieName = "LOGIN_SESSION=";             // Nom du cookie de connexion.
    std::string sessionId;                                       // Valeur du cookie trouvée.
    std::size_t start = 0;                                       // Position du cookie à lire.

    while (start < cookies.size()) {                             // Parcourt les cookies reçus.
        start = cookies.find_first_not_of(" \t;", start);        // Ignore espaces et séparateurs.
        if (start == std::string::npos) {                        // Plus aucun cookie à lire.
            break;
        }

        const std::size_t end = cookies.find(';', start);        // Fin du cookie actuel.
        const std::string cookie = cookies.substr(               // Texte du cookie actuel.
            start,
            end == std::string::npos ? std::string::npos : end - start
        );

        if (cookie.compare(0, cookieName.size(), cookieName) == 0) { // Est-ce le cookie recherché ?
            sessionId = cookie.substr(cookieName.size());           // Garde sa valeur.
            break;
        }

        if (end == std::string::npos) {                           // C'était le dernier cookie.
            break;
        }
        start = end + 1;                                         // Passe au cookie suivant.
    }

    if (sessionId.empty()) {                                     // Cookie absent : pas connecté.
        return false;
    }

    std::lock_guard<std::mutex> verrou(verrouSessions);          // Verrouille la liste des sessions.
    return sessionsActives.find(sessionId) != sessionsActives.end(); // Vrai si la session existe.
}

API::~API(){
}