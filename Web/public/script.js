// Récupération des éléments du formulaire pour l'authentification

const userLogin = document.querySelector(".login");
const userPassword = document.querySelector(".password");


// Fonction d'authentification de l'utilisateur
// Envoie le formulaire en POST, puis redirige après validation par le serveur.
// Si la réponse est positive (code 200), l'utilisateur est redirigé vers la page "head.html".
// Si la réponse est négative, un message d'erreur est affiché à l'utilisateur.
// La fonction gère également les erreurs de connexion au serveur.
function authentification(){
  const req = new XMLHttpRequest();
  const params = new URLSearchParams({
    login: userLogin.value,
    password: userPassword.value
  });

  req.open("POST", "/api/authentification");
  req.setRequestHeader("Content-Type", "application/x-www-form-urlencoded");

  req.onload = function(){
    if (req.status === 200) {
      window.location.assign("/head.html");
      return;
    }

    alert(req.responseText || "Erreur du serveur (" + req.status + ")");
  };
  req.onerror = function(){
    alert("Impossible de contacter le serveur.");
  };
  req.send(params.toString());
}
