<?php 
if(isset($_GET["turbidity"]) && isset($_GET["ph"]))
  $turbidity = $_GET["turbidity"];
  $ph = $_GET["ph"];
  echo "Turbidity: ".$turbidity." PH: ".$ph;

  // // Database
  // $servername = "punyadaffa.my.id";
  // $username = "punyada1_admin1";
  // $password = "punyadaffa1";
  // $dbname = "punyada1_treealgae";
?>