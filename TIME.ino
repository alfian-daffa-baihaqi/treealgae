/**************************************************************************
 *                        DECLARATION
 **************************************************************************/
uint32_t sync_time = 0;
unsigned int i_tahun = 2024;
unsigned int i_bulan = 12;
unsigned int i_tanggal = 3;
unsigned int i_jam = 14;
unsigned int i_menit = 5;
unsigned int i_detik = 1;
/**************************************************************************
 *                        MAIN FUNCTION
 **************************************************************************/
void handle_time() {
  // Uptime
  uint32_t kabisat = i_tahun / 4;
  if (i_detik < 59) {
    i_detik++;
  } else if (i_menit < 59) {
    i_detik = 0;
    i_menit++;
  } else if (i_jam < 23) {
    i_detik = 0;
    i_menit = 0;
    i_jam++;
  } else if ((i_tanggal < 31) && ((i_bulan == 1) || (i_bulan == 3) || (i_bulan == 5) || (i_bulan == 7) || (i_bulan == 8) || (i_bulan == 10) || (i_bulan == 12))) {
    i_detik = 0;
    i_menit = 0;
    i_jam = 0;
    i_tanggal++;
  } else if ((i_tanggal < 30) && ((i_bulan == 4) || (i_bulan == 6) || (i_bulan == 9) || (i_bulan == 11))) {
    i_detik = 0;
    i_menit = 0;
    i_jam = 0;
    i_tanggal++;
  } else if ((i_tanggal < 29) && (i_bulan == 2) && (i_tahun == (kabisat * 4))) {
    i_detik = 0;
    i_menit = 0;
    i_jam = 0;
    i_tanggal++;
  } else if ((i_tanggal < 28) && (i_bulan == 2) && (i_tahun != (kabisat * 4))) {
    i_detik = 0;
    i_menit = 0;
    i_jam = 0;
    i_tanggal++;
  } else if (i_bulan < 12) {
    i_detik = 0;
    i_menit = 0;
    i_jam = 0;
    i_tanggal = 1;
    i_bulan++;
  } else {
    i_detik = 0;
    i_menit = 0;
    i_jam = 0;
    i_tanggal = 1;
    i_bulan = 1;
    i_tahun++;
  }
  // Sync Time
  if (get_status_wifi() == "connected") {
    if (sync_time == 0) {
      sync_time = 60;
      add_list_http("http://" + s_server_host + s_link_waktu);
    } else {
      sync_time--;
    }
  }
}
/**************************************************************************
 *                        HELPER FUNCTION
 **************************************************************************/
/*********************** SETTER FUNCTION ***********************/
void set_detik(String _value)
{
  i_detik = _value.toInt();
}

void set_menit(String _value)
{
  i_menit = _value.toInt();
}

void set_jam(String _value)
{
  i_jam = _value.toInt();
}

void set_tanggal(String _value)
{
  i_tanggal = _value.toInt();
}

void set_bulan(String _value)
{
  i_bulan = _value.toInt();
}

void set_tahun(String _value)
{
  i_tahun = _value.toInt();
}
/*********************** GET FUNCTION ***********************/
/***********************************************************************/
// Returns the date in "DD/MM/YYYY" format. 
String get_tanggal()
{
  String s_tanggal = "";
  if(i_tanggal < 10) s_tanggal += "0";
  s_tanggal += String(i_tanggal);
  s_tanggal += "/";
  if(i_bulan < 10) s_tanggal += "0";
  s_tanggal += String(i_bulan);
  s_tanggal += "/";
  s_tanggal += String(i_tahun);
  return s_tanggal;
}
/***********************************************************************/
// Returns a full timestamp in "YYYY-MM-DD HH:MM:SS" format
String getTimeStamp()
{
  String s="";
  String t=String(i_tanggal); if(t.length()==1) t="0"+t;
  String b=String(i_bulan); if(b.length()==1) b="0"+b;
  String th=String(i_tahun); //if(th.length()==2) th="20"+th;
  String j=String(i_jam); if(j.length()==1) j="0"+j;
  String m=String(i_menit); if(m.length()==1) m="0"+m;
  String d=String(i_detik); if(d.length()==1) d="0"+d;
  s = th+"-"+b+"-"+t+" "+j+":"+m+":"+d;
  return s;
}
/***********************************************************************/
// Returns only the time in "HH:MM:SS" format
String get_jam()
{
  String s_jam = "";
  if(i_jam < 10) s_jam += "0";
  s_jam += String(i_jam);
  s_jam += ":";
  if(i_menit < 10) s_jam += "0";
  s_jam += String(i_menit);
  s_jam += ":";
  if(i_detik < 10) s_jam += "0";
  s_jam += String(i_detik);
  return s_jam;
}
