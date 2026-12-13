/*    PacoVision -- F. Cañada 2026 --  https://usuaris.tinet.cat/fmco/
*/

// General HHTP header & ending

const char HTTP_HEADER[] = R"=====(
<!DOCTYPE html><html>
<head><meta name="viewport" content="width=device-width, initial-scale=1.0, user-scalable=no">
<title>PacoVision</title>
<style>html{font-family:Helvetica; display:inline-block; margin:0px auto; text-align:center;}
body{margin-top: 50px;} h1{color: #444444; margin: 50px auto 30px;} h3{color:#444444; margin-bottom: 50px;}
.button{background-color:#f48100; border:none; color:white; padding: 13px 35px; text-decoration:none; text-align:center; font-size:30px; cursor:pointer; border-radius:4px;}
.buttonfile{background-color:#808080; border:none; color:white; padding: 13px 35px; text-decoration:none; text-align:center; font-size:25px; cursor:pointer; border-radius:4px;}
input{font-size: 20px;text-align: center;}
table {font-family: helvetica; font-size: 25px; border-collapse: collapse; }
td, th {text-align: left; padding: 8px; }
tr:hover {background-color: #D6EEEE;}
td, th {text-align: left; padding: 8px; }
tr:hover {background-color: #D6EEEE;}
.slider-pic {-webkit-appearance: none; width: 70%; height: 40px; border-radius: 20px; background: #d0d0d0; outline: none; opacity:0.7; -webkit-transition: opacity .15s ease-in-out; transition: opacity .15s ease-in-out;}
.slider-pic:hover {opacity:1;}
.slider-pic::-webkit-slider-thumb {-webkit-appearance: none; appearance: none; width: 64px; height: 64px; border-radius: 50%; background-color:#26282d; cursor: pointer;}
.slider-pic::-moz-range-thumb {width: 64px; height: 64px; border: 0; border-radius: 50%; background-color:#26282d; cursor: pointer;}
#confirmModal {display: none; position: fixed; z-index: 1; left: 0; top: 0; width: 100%; height: 100%; overflow: auto; background-color: rgba(0, 0, 0, 0.5);} 
.modal-content {background-color: #fefefe; margin: 15% auto; padding: 20px; border: 1px solid #888; width: 80%; max-width: 400px; border-radius: 8px; text-align: center; } 
)=====";

const char HTTP_ENDHEAD[] = R"=====(
</style></head><body>
)=====";

const char SCRIPT_START[] = R"=====(
<script type="text/javascript">
)=====";

const char SCRIPT_END[] = R"=====(
</script>
)=====";

const char HTTP_END[] = R"=====(
<br><br><p>Design by Paco<br>%VERSION%</p>
</body>
</html>
)=====";

const char MAIN_PAGE[] = R"=====(
<h1>PacoVision</h1>
<center>
<table id="rotation"><tr>
<td><img class="landscape"></td>
<td><input type="range" min="0" max="1" value="%ROTATION%" class="slider-pic" id="myRotation" onchange="myfunction(2)"></td>
<td><img class="portrait"></td>
</tr></table>
<table width="100%"  id="bright"><tr>
<td width="15%"><img class="brightness"></td>
<td width="75%"><input type="range" min="10" max="255" value="%BACKLIGHT%" class="slider-pic" id="myBright" onchange="myfunction(0)"></td>
<td width="10%">?</td>
</tr></table>
<table width="100%" id="timeslide"><tr>
<td width="15%"><img class="slidedur"></td>
<td width="75%"><input type="range" min="0" max="255" value="%SLIDEDUR%" class="slider-pic" id="myTimeSlide" onchange="myfunction(1)"></td>
<td width="10%">?</td>
</tr></table>
<table width="100%" id="slidefps"><tr>
<td width="15%"><img class="fps"></td>
<td width="75%"><input type="range" min="15" max="50" value="%FPS%" class="slider-pic" id="myFpsSlide" onchange="myfunction(3)"></td>
<td width="10%">?</td>
</tr></table>
</center>
<br>
<a class = "button" onclick="setValues();" id="myButton">&#10004;</a>
<br><br><hr><br>
<a class = "button" href="/sdcard">SD Card</a>
)=====";

const char SD_MANAGER_PAGE[] = R"=====(
<h1>PacoVision SD Card</h1>
<div id="confirmModal" class="modal"><div class="modal-content"> 
  <h1 style="color:darkcyan;">&#9851;</h1><h3 id="delfile">!</h3> 
  <button class="button" id="confirmYes" onclick="deleteFileYes();">&#10004;</button> 
  <button class="button" id="confirmNo"  onclick="deleteFileNo();">&#10008;</button> 
</div></div> 
<form method="POST" enctype="multipart/form-data">
  <input class="buttonfile" type="file" name="name"  accept=".png, .jpg, .mpeg" required>
  <input class="button" type="submit" value="Upload">
</form>
<hr><br>
<p><img class="folder">&nbsp;&nbsp;%FOLDER%<p>
)=====";

const char NO_SD_PAGE[] = R"=====(
<h1>PacoVision SD Card</h1>
<br><img class="no_sd"><br><br><br>
<a class = "button" href="/">&#10004;</a>
)=====";


const char SCRIPT_MAIN[] = R"=====(
var rot;
var bri;
var tim;
var vfps;
myfunction(0);
myfunction(1);
myfunction(2);
myfunction(3);
function myfunction(a) {
  if (a == 0) {
    var myTable =  document.getElementById('bright');
    var mySlide =  document.getElementById('myBright');
  }
  if (a == 1) {
    var myTable =  document.getElementById('timeslide');
    var mySlide =  document.getElementById('myTimeSlide');
  }
  if (a == 2) {
    var myTable =  document.getElementById('rotation');
    var mySlide =  document.getElementById('myRotation');
  }
  if (a == 3) {
    var myTable =  document.getElementById('slidefps');
    var mySlide =  document.getElementById('myFpsSlide');
  }
  var b = mySlide.value;
  var myRows = myTable.rows;
  var myCells = myRows[0].cells;
  if (a == 0) {
    bri = parseInt(b);
    myCells[2].innerHTML = parseInt(b * 100 / 255) + '%';
    if (mySlide.value > 128)
      mySlide.style.background = "red";
    else
      mySlide.style.background = "#d0d0d0";
  }
  if (a == 1) {
    tim = parseInt(b);
    if (tim % 60 < 10)
       myCells[2].innerHTML = parseInt(b / 60) +':0' + parseInt(b % 60);
    else
       myCells[2].innerHTML = parseInt(b / 60) +':' + parseInt(b % 60);
    }
   if (a == 2) {
    rot = parseInt(b);
  }
  if (a == 3) {
    vfps = parseInt(b);
    myCells[2].innerHTML = parseInt(b) + ' FPS';
  }
}
function setValues() {
  var server = "setval?rotation=" + rot + "&backlight=" + bri + "&tslide=" + tim + "&fps=" + vfps;
  request = new XMLHttpRequest();
  request.onreadystatechange = updateasyncstatus;
  request.open("GET", server, true);
  request.send(null);
}
function updateasyncstatus(){
  if ((request.readyState == 4) && (request.status == 200)) {
    var result = request.responseText;
    var fullset = result.split("#");
    for(i = 1; i < fullset.length; i++){
      Conceptset = fullset[i];
      singleset = Conceptset.split("=");
      Concept = singleset[0];
      ConceptVal = singleset[1];
      switch (Concept){
        case "rotation":
          document.getElementById("myRotation").value = ConceptVal;
          myfunction(2);
        break;
        case "backlight":
          document.getElementById("myBright").value = ConceptVal;
          myfunction(0);
        break;
        case "tslide":
          document.getElementById("myTimeSlide").value = ConceptVal;
          myfunction(1);
        break;
        case "fps":
          document.getElementById("myFpsSlide").value = ConceptVal;
          myfunction(3);
        break;
      }
    }
    document.getElementById("myButton").innerHTML = "&#9745;";
  }
}
)=====";

const char SCRIPT_SD_MANAGER[] = R"=====(
var rowFileDelete;
function openFolderSD (a) {
  var myTable =  document.getElementById('filelist');
  var myRows = myTable.rows;
  var myCells = myRows[a].cells;
  var newLocation = "sdcard?dir=" + myCells[0].innerHTML;
  window.location = newLocation;
}
function deleteFileSD (a) {
  rowFileDelete = a;
  var myTable =  document.getElementById('filelist');
  var myRows = myTable.rows;
  var myCells = myRows[a].cells;
  var txt = myCells[0].innerHTML + "?";
  document.getElementById('delfile').innerHTML = txt;
  document.getElementById('confirmModal').style.display = 'block'; 
}

function deleteFileNo() {
  document.getElementById('confirmModal').style.display = 'none'; 
}
function deleteFileYes() {
  var myTable =  document.getElementById('filelist');
  var myRows = myTable.rows;
  var myCells = myRows[rowFileDelete].cells;
  document.getElementById('confirmModal').style.display = 'none'; 
  var newLocation = "sdcard?delete=" + myCells[0].innerHTML;
  window.location = newLocation;
}
window.onclick = function(event) { 
  const modal = document.getElementById('confirmModal'); 
  if (event.target == modal) { 
    modal.style.display = 'none'; 
  } 
};
)=====";

// icon brightness
const char IMG_BRIGHT[] = R"=====(             
img.brightness {    
  content: url(data:image/png;base64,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);
  width: 64px;   height: 64px;} 
 )=====";

// icon slide duration
const char IMG_SLIDE_DUR[] = R"=====(
img.slidedur {    
  content: url(data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAAEAAAABACAYAAACqaXHeAAAAAXNSR0IArs4c6QAAAARnQU1BAACxjwv8YQUAAAAJcEhZcwAADsQAAA7EAZUrDhsAAAy4SURBVHhe7ZsLcFNVGsf/N++mKUn6flBbLPShdEtL5dGKuCCIgNBBd9RxfK3i6szKjojSdVedFR/QYdCRUceFXZcd1gVWsSBUhFVXkFK1VGxp0/Lok6Yv2qRt2ibNa885uSWUpG2SJlXB30wm93735t77fec73/nOd084OwHXMAL++5rlFwPw39csAY8BA62NOFh1AeUmOU62GVDS2AmDJAQSdSQEMjk5g4PN2IfBrnYoLL2YmxiNrEgZMoIGsTQ5CkHR1zkuFCACYgBjWyP2nO/DW9/WQxMUD6UqFCLYIBZykAgERGVyS5uNnDl0a474ooDscRi02mC22WEhztmt1yFtUIs12ZNxz9RJkEbE8ef7D78aoOLbE9hQ3oPCXjUi4iZDLgTERHH4eguOg9kuQL8V6GhtRl5wF17MCsP0rGz+hPHjHwMMdCN300eoSJiH8EkKyJjStIX9CCeAkXjFxZ4+pDcew/FnVwFyJX/Qd8ZtgIJdRVhfr0BSahokFhOR+M2hRoB0E5EU56s12JTYi+fuXcbLfcN3A/ReROrmQ+hOvx1qwSDfpycQEjN0NglUlUegWbsYCAnnD3iHTwYw6DoR+W4pYm/IIq1u5KXeY4CEfStADOgj1Bu0lafQ/kQmFGERvNRzvDbAvgNFyDutQGpqCjiL7w9OlV/XUci2N0fkjcsIdpEE1VVVKPzVAFYuX8pLPcMrA+w7cBB318ZgWnwsYDXzUt9o7rOg+6EpbFu5ow5xwSK27SucSIwzjVp8mNSKlcs8N4LHmeA5TSXyqpR+UT4Q2C1m9mx5FQoYOtt56dh4ZgAS8DIKtUhNnvaTVP4S5Nlo14x8p5T0sU5eODoeGYBG+5i0GePq8xMFfca49JuQ8vp+XjI6YxqgYHcRG+rGE+0nGjF51p6s5Sj49ye8ZGRGNwDJ8GiSw8b5nxlqzoz1dQqgX89L3DOqAXIL9iIpJW3ikxx/YLNi6g3TkbPxP7zAPSMaoOK7ElTE38yntz9PxFYTTifMx+nSb3iJKyMaYMOpboQriQsFPLcPICTFCVeF4GWiy0i4NYCprQmFBrVjVvczh+qwr08NU0czLxmOWwPsru1l83m/T2l/DIgO4TFx2FWj4wXDcWuAt0oaWDHjaoHqsrXMQw+gNTyNPN5RyblKoLpoxDEYaKnnJU5cDHBQc4HV8HwuY/0UIbooQ8NxsKaNFzhxMUC5Uc4KmFcbVKdyo4zfc+JigJOtvax6G0hsnAC9dmeQodtUFkjEAg5lHQP8nhOXu5Y0dbHSdaCwCkToarmA16TlvARsW9fazI4FColQgJK6Vn7PiYumBskkR90+ANBW1mkbUbNMhfz7lvNSsO3qZUroW5oC5glUp15xCL/nxOVuEnWEV7k/LW3R6o4nnzO9VqwN64B6SgqbZXIFxexDK8vqxBTkx+jRZw1Q9yM60bdRV+JSElP+ow5xCs9ccaiut+bJ3/ESz6GKp027nm1rzp6H/blcnD5xFAsakhAucm0A2j2MFvrWCLCQR+ZIN7URpai5RBxH+jjJ+kQCCG0Wxw/c0Gwwo/thxz2HcPU3boKHv9EanCjWTwJk6wBRvPI4Hgm6gLdjLuDz1DbsV5ehLL0dR5Jb8HZsMx6RN8NcdQLafgv7Df3tldjdeLaLB4S8V4n4MPrGxTNDUC/o7uvn90aHRnsa8GifL9h1EOsbVUy+6To9e8Hxxt4j2GK5ESECKywCMZpa2/FoZB9WT7YiY87N7NyxaGuoxV9KtHi/S4n4qAiIbHwJjxikqUOH3ifSHfs8LgaQbvwCScmpbD7tb1gQJNG+mgRBdWIyL3Wgq69BysFuhEbHwcBJEHquGLsWROKG7Lns+J6iI/iw2UrG8iDUDnCQRcSyfm3sbEGixIIlU9SYy7XhvhV3sPM1Zd/gni8voitxFibZjcTXhThfXQnT84vY8SFcDBC+YR8ibpwFbpS+NB5oX6bR/o8x3bgtRspk/20x4fUWJVSx10Fv4bCk4VPsWPcwO7Z932dY810vlDNuQRAsEBPPFtJuOuTOJBZY7RxMVhtMAuKNp77CW9kheCxvCTv80Js7cShuEUJFdrSXl6DzpTwmH8LFAMt3lkAjjYeU83wk8BbqCTTam2yOW0tJkhIstENnE2HhyW34YOOfSX/pRErBAegz7kAo6RKeNohdKILOKoTy+wOoyV/BXpnd//xGFGU+htyBszjwoMOjhnAJglnhQez9fCARkCkq7ec02tMP3aZuv6TxU6a8/kIdZJu/hi17GcJg8sobOasFoeQ3tlkrICs4yq71r9fysVj7OZLDgvmznLgYIEM+yBYnTCQ04IWeO4EdzxC3Jy0fvb0CiVk5EJv51JUEMJOdPJObyD4S9LeJ2fMQ/d4poK8Lu3+fh9skF/mjTlw0XZociR69zqubjQsanUm0pwGPQt0+fkYOBGa+DE+O63p6cdNgA+pb2jFIjOUp9BrxxAgpr35MAocUSxct4I84cTFAUHQCbrS0sJUZE0G/TYBHwnpItJ+Dv5GAR/u82OKctBjJ8YX2Ruy6PwdNK9WIby5Dm5kEPs6zig31hO6sO7F9bxEvGY5bLe+KI1nXBBlA32/CS7Oj2fZTJNrTgHc5g2Yzbpl3C9sOi5+CL59aim2qSpibz0JvJ95AhrexUAutWFNq4PeG41bLp29ORru2ibhfYI1Ah8TQhlJEJU4l4/xhNtS5C3hmYgTK2//7AWUVVVh1x2LUrpmNddIaaDTVZPhzDKcjQQOjMutW7Nrv6gVuNRSHx2JlsI6tyQkkNLd/MDOebdMkh47zo2GNmoqZ30iR89J2YMCEtSvmw/6HGcjQFqOp1wSr0LHgwh1SkhEW26P4PScjavhipootSCL2cwgCAJ3YZExyXL/CKGdJzmgI7Va2jqAjcyW4N8uw5ZNjgEKBvSTCl+VYoP/2MHSQup1SS4UcDtW5VoZHNMD0mbOQ3niULUEJFBaSbkyd5Jh5njeSmZwn8w9yCn35mZaSgi2DKZD/aR/2Hf4C01JS0fb6A3hF8gNa68/DQqL+5dDssd7kOoKM6uPHn72Lrcai6WYg4EgGaOpyLGYIorm9N+8hyFxlkt2EBDLM/bYzFfPe/RxfFZfg0RWLoH8mF5IzxcMrTCR1loXH8DtORtdMrmRL0ehqrEBxKRP3e/Lp2p9oDeFKxmxaOk1VVnxGuoJrRXW82EnKLVY5VnaZulrpE7JtjyDDXw8nRcPJY/h7WDWOPbkQ83Pm4NVtOxG65TgGU+YOL44Q5Qc6tPyOE4/uWL1uCbSVZWw1lj+hc4KBEEcGKOtqgt2DMZ1mhmbSGBpNDdaSYbD/lZVYuXgBzp6pQVT+P/FO2BJEJiRBdMVbbTpjTApy7WKemZzMqNqfmIHqyiq2GstfSEUCfFrtaBU6n6dT2tGg2V+zYRARZR/DvjYLa5fPI6lkP3Je+Cuyi8VQzb4dStsAM+yVmEkXS5d6UBYfCUVYFAoz+nGmsRnwkxFoDW9nueOd3apY4qIYvRYpbDuHk3NMKH75cfJjKbbsPwrujZPomLkKcQoxhNaRV7LQa98d5+phLvWAsWALJSuCkZqW6pdFU9o+M2puBaISrof8hY+QkJkzLBvsGbThxZsi8fi0IF4C7C36DOvOy2GMngaVkLT2GNUrWiNoOPk16S6/4SVOvIg6DuhKzJ7VaagvLyV90flQvqKSy1gNj7I1W4Eu2/BWkojFOHaMJDyEzqY6/HprEVZ3T4c4NgkqjqTIHpTuuixCViVyh9cecAlDJ5lmFqInewVbkORzDZEEtbr2LpTNGkDazNlIeWEHK4RcqgWQ4Uxn6MN80UXs1wchNjYWkqFCpweYxUEQfHcANa84SmxX4rsBeDZ9sB/5tcGYOj0DYiuZw/twOVoQkdWVovyZ5WxRpmzzcVYQuVQTIEYwkSguFZBre3F9m1iG+rJiGNfljriafNwGYPTrkbNxD04n3opwZYhPf5jo4WRY2HgIO55+gJWxoreVIz4r9zJP8A7a8k1E+dbV6VBNdqxJdod/DMBTUVqCDad6UGhQISLW+7/MdNolWPj9+/jgtXxWxqKrPfUzliFUaGFTWk+gAa/LKoTqVBFq1hOPGuN/BH41wBB0QdKu6k5s/b4FGkkslOowx5+mSO5P39K6/GmKlt9IFmgnn1azEIu1X2D3U3msjLW98JCjLJ4536ey+FgExACX06+tQ1FNK8pNQSjrMOJEXRsMYgV7UcnJgllXsZkGYO5shcLah7mJUZgWFoxFkovDanh7Dh7Gh80WtoCjlswc2cSGGM5I0ttEqRlLEtXIEbTj3js9U3yIgBvgp47XecDVxi8G4L+vUYD/AxHAQSYs2lfZAAAAAElFTkSuQmCC);
  width: 64px;   height: 64px;} 
 )=====";

// icon landscape
const char IMG_LANDSCAPE[] = R"=====(
img.landscape {    
  content: url(data:image/png;base64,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);
  width: 64px;   height: 64px;} 
 )=====";

// icon portrait
const char IMG_PORTRAIT[] = R"=====(
img.portrait {    
  content: url(data:image/png;base64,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);
  width: 64px;   height: 64px;} 
 )=====";

// icon no SD
const char IMG_NO_SD[] = R"=====(
img.no_sd {    
  content: url(data:image/png;base64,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);
  width: 64px;   height: 64px;} 
 )=====";

// icon folder
const char IMG_FOLDER[] = R"=====(
img.folder {    
  content: url(data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAABgAAAAYCAIAAABvFaqvAAAAAXNSR0IArs4c6QAAAARnQU1BAACxjwv8YQUAAAAJcEhZcwAADsMAAA7DAcdvqGQAAAL1SURBVDhPrVS9axRBFJ+Z3fvKHQkaMZgiUQwIwVIFJQgithYWAbGyEaKV8b8Q/KgUbVJqqhT2iogpIggiKDbRpEgMkZjL7e3ufPt7sxdNNDkI8Xezs2/mvfeb9+a9Pe69Z/8DovPeNyii5aZ6+dVVIuYYQ3wUYZiNZwdL5tKJejnmhXUXENH8mpx61+op8X/NnWepEReO1y+OlDtbu4CIvqykd1+tNSq7pimtEy7ua1QoYALn3DMc61mm3a2zjZHDVSL6vJROPPveV+t2X2BwO5Wlmbkn1wZHB2v8w1L2dsHPzaddLmKHnDehjD99rDo2HPOZT83ZRdmoIlpR2HMhcDSFhzU4OtlQVMgHE4kuxAel90nuxoZrIsamMTK3MtdSGhq5VlLn2kpptXLa0DDKYSklqQpLpWAMGToTMydKnEmljbEGDppma701jrytNVobaLVWWmPpjHX44W08jLWCvZXKoHNExBGLBJSCMRhxFASLgTMLaqMxyC1sYsCQHoA88zzmXlQFy3JiyrfMeOMBIxCWJMuOWBgQCmO4lyMvKhFPU9rJMgwIHTuS8iwNOiAIpP6tDcYQZDuV1YiLnjJrJWnazqCBDnTtNgQixZznKgjwgUCbINxigGWWJO16mfPF1db4vTeHemuovhBMiJgLdAB1ghDoX4++gByqzlF0ki01gnOoCEruf2xk03fGeJLJU5MzAwfqUUStE+H2BVzhHhg6r9BD1Nz4rskZC4vqEp1bWW+/v3+FGmzg6tPB/oYAQIa+xLMJuG1FiIg40QMFi3N2aTVZeX6DiIbGH9cqyIgCYRFDitTcSJCjv/9wIQ/qckon9DVReUSXK7MwPUFE525OfVveKMf0ZWwDRURXAzFw0BdRaApAoYw7eqR39tF1upfRof7Vn631JGv+NVpps5Wtt1IMCLTcbgAXOI4O9xMpIno993Hy4YtyKQrH7A1o9Ae3L58/c5KI8EVyj1pSRfYKVMjxUhSXiKiztz90+1fcAxj7BYyhyge4bHacAAAAAElFTkSuQmCC);
  width: 24px;   height: 24px;} 
 )=====";

// icon trash
const char IMG_TRASH[] = R"=====(
img.trash {    
  content: url(data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAABgAAAAYCAIAAABvFaqvAAAAAXNSR0IArs4c6QAAAARnQU1BAACxjwv8YQUAAAAJcEhZcwAADsMAAA7DAcdvqGQAAAHvSURBVDhPrZRNT9swGMftxnHbtIVVSB1MiMJW8TbE4LA73OGwy6SJO4d9Cg5w54TEV+CLTENCqLDyMjZUoQ5YJ4RCSHHStJ5LntDIdYq09adI8c9J/nqUxzbmnKNeEIP7f9OtouJNdQ3bcULE2PG8NZ56N5DzH3XSraK5X4cLLl6ifeISA6HwQEW7Itt1jhHXfUHopUaGKqXayOylVxf6iujGxcHV8NvfDc9/QcxOIZyicV/bQTvVq8/ufQZjXwWDGrkOPhNIanG+RdMfc0O+9qxrctAtYxetorqn4xHezCaSYI/IQe8Pj4qU5gnxIrIIwuV6fb7Z2J2ehCkfERTmU+l0/UcZJILNcuXDt1OQALn9M0b6q81AIti32ZugWU/IQeNE+86aIBGUXZ7XNJCAjiBdO3t4Juin7RYSz1U0GdeaVnuxKKkwnifyh7LTF1l0x5DngCuxvELyaQsAclCLdPryrgZjJSbTM30wDlAEDYj/7UQuyJppIiMFEkIRNG3QY6u1UZWIlqGOlgkUQRNJ/cSM/Efndn0sSUFCKIJmMvTLHxekg5LpjuqKilS733Pw9tnKlLH4erCB2qcKicXOr6sbe7XicnZ2WD4q1ceIe2+t7psPiX7MQ4sTY+6wjXG9kMvCTIienUeqdfQPIPQXX5T3+oXYF8cAAAAASUVORK5CYII=);
  width: 24px;   height: 24px;} 
 )=====";

// icon fps
const char IMG_FPS[] = R"=====(
img.fps {    
  content: url(data:image/png;base64,Qk02MAAAAAAAADYAAAAoAAAAQAAAAEAAAAABABgAAAAAAAAwAAASCwAAEgsAAAAAAAAAAAAA/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////vv5/vv4/vv4/vv4/vv4/vv4/vv4/vv4/vv4/vv4/vv4/vv4/vv4/vv4/vv4/vv4/vv4/vv4/vv4/vv4/vv4/vv4/vv4/vv4/vv4/vv4/vv4/vv4/vv4/vv4/vv4/vv4/vv4/vv4/vv4/vv4/vv4/fv4/vv4/vv4/vv4/fv3/v79//////////////////////////////////////////////////////////////////////////////7++vTs7M6r6syn682q682q682q682q682q682q682q682q682q682q682q682q682q682q682q682q682q682q682q682q682q682q682q682q682q682q682q682q682q682q682q682q682q682q682q6Mym6s2n68yp68yo5sqg8eXQ//7+////////////////////////////////////////////////////////////////////////9ezj2beR3beE3biF3bmG3bmG3bmG3bmG3bmG3bmG3bmG3bmG3bmG3bmG3bmG3bmG3bmG3bmG3bmG3bmG3bmG3bmG3bmG3bmG3bmG3bmG3bmG3bmG3bmG3bmG3bmG3bmG3bmG3bmG3bmG3bmG3bmG3bmG3bmG3LmF27aB3LeE3bmF3LeC3sGR7+TO////////////////////////////////////////////////////////////////////////8ufb0KV22raB27iF27iE27iE27iE27iE27iE27iE27iE27iE27iE27iE27iE27iE27iE27iE27iE27iE27iE27iE27iE27iE27iE27iE27iE27iE27iE27iE27iE27iE27iE27iE27iE27iE27iE27iE27iE27iF2reD27iE27iF3LiF2bR96da3////////////////////////////////////////////////////////////////////////8+jd0qp927eD3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3bmG3bqH3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmF27WA69e5////////////////////////////////////////////////////////////////////////9e3j0qp927eD3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmF27WB7Ni7////////////////////////////////////////////////////////9/Dr6tnK69nL7dvP5Mu30qp927eE3LmG3LmG3LmG3LmG2riE2riF3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG27mH27mH3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmF27WB7Ne7////////////////////////////////////////////////////+fDo4sKozp960aF906OB0KJ906t+3LiG3LmG3LmG3LmG3LmG2biE2riF3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG27mH27mH3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmF2LSA6NW6////////////////////////////////////////////////////6tG71J93z5hv0Ztz0Jlx0J1006t/3LmG3LmG3LmG3LmG3LmG3LqH3LiD27aA27eD3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG27eD2reB2riE27iG3LmG3LmG3LmG3LmG3LmG3LmG3LmG27eC27aA27aB27aB27aB27aA27eC3LmG3LmG3LmG3LmG3LmG3LmG3LmG1bF+5NK4////////////////////////////////////////////////////5sm20Z120Jtz0Zx10Zt00J5206t/3LmG3LmG3LmG3LmG3LmG27eE3b2Q4MOc3r6S3LiF3LmG3LmG3LmG3LmG3LmG3LmG3LiF3r+S3sOc2b2Q2beE3LmG3LmG3LmG3LmG3LmG3LmG3LiF3r+T38Oa38KZ38KZ38KZ38Ob3sCU27eD3LmF3LmG27iG3LmG3LmG3bmG1rN+59W4////////////////////////////////////////////////////58270Z540Jpz0Zx10Zt00J5206t/3LmG3LmG3LmG3LmG3LmG2bN/4cqv6uPe486z27eA3LmG3LmG27iF3LmG3LmG3LmG27eB5M+16N/b4Mmu27eB3LmG3LmG3LmG3LmG3LmG3LmF27eD5dG66uHb6d7V6d7V6d7V6d/Y59jG3r+U3LiF3LmF2reH27iG3LmG3LiF2reA69m6/////////////////////////////////////fn3+/b0/Pb0+vb04Mayz5540Zpz0Zx10Zt00J5206t/3LmG3LmG3LmG3LmG3LmG27eB482x6uPd486027eB3LmF27iE17aD3LmG3bmG3LmF27eB5M+05uDk38q23LeA3LiG27eG3LmG3LmG3LmG3LmF27eD486y6NvO59nJ59nJ59jH59nJ6d7V5tbG3LmI27eC3LmG3LmG3LmG3LmF2reA6ti6//////////////////////////////7++vLv47ys26yW3a6a1qqazJ+Ezpt10px10Zx10Zt00J5206t/3LmG3LmG3LmG3LmG3LmG2raB4s2v6+Lb4c+417iK27iF27iG27iF3LmF3LmG3LmG27eB5M+z5d/g3smy3LZ+3LiE27iE3LiF3LmG3LmG3LmG3LmG3buK3buL3buK3buJ3LmH4MWg6d7V5tnK2rmH27eC3LmG3LmG3LmG3LmF2raA6ti6////////////////////////////+vHu3a6byYdsxoNmyIRpxoJpx41ty5h0z5x20Zx10Zt00J5206t/3LmG3LmG3LmG3LmG3LmG27aB482v6uHa4dG/1r6c2r2Y2b2Z3r+X37+O2rqF27iF27eC5M+z5ODd3Mux3LeC3LmG27qJ2rmL27mG2LaC27iF3LmG3LiD27iD3LiE27aA3cCU5NbC6d7V5djH1raE2raC3LmG3LmG3LmG3LmF2raC6ti8////////////////////////////9enky4x1xH1ixYBkxYBlw39iyI5tzJt1zpx10Zx10Zt00J5206x/3buI3LqG3LmG3LmG3LmG27aB482v6d/X59rN5NfH5dbH5dbH59jI5tXB2r2P2reC3LeB5M6z5eHb4trN5tXB5tXB5tfE49G81bqR17eC3LmF3LmG27eB4cmo59jG5tXB5tjH6N3S6d7V5djI1raG2reC3LmG3LmG3LmG3LmF2raC6ti8////////////////////////////9Onlyo55xYBlxoFmxoFoxIFly49t0Z530Z530Zx10Zt00J5206x/3buH3bqG3LmG3LmG3LmG27aB482v6d/V6d3T6uDX6uDX6uDX6uHa6N7V3b+T27eA27eB486z6N/X6N/V6eDZ6eDZ6uDa6NzS3cyz17mK27iE3LiD4cmo6NvO6uHZ6uHa6uDY6uDZ59nL3L+Y1bSC27iF3LmG3LmG3LmG3bmG1rR/5dW5////////////////////////////+fDtzpJ9xYBlxoFmxoBoxYBly45t0p530p940Zx10Zt00J5206x/3LuG3LqG3LmG3LmG3LmG27aB482v6uHa5dO94MSd4MWg4MWg4Mah4MWf3buK3LiE27eB486z6uHa5dK64MSd4MSd4cqq6N3S5tnL272T2reD27eC5dK76+Pd38qy1rmT276Z38Ka37+T17B+1bOE27iG3LmG3LmG3LmG3LmG17N859S2////////////9e/v48/K5dDJ59LO4MK6yYpzxoBlxoJnxH9lxIBlzI9uz5t20Jx20Zx10Zt00J5206x/3LyH3LuH3LmG2LaE27iF3LeB482w6uPe4syu2bF02rN62rN62rN62rR63LiE3LmH27eB486z6uLd4suq2bB02bF03LuL6N3S59vO3b6S27eC27eC5NC36+Pe3cOh0qhs1q502bBz2rJ22bN+2beG3LmG3LmG3LmG3LmG3LmG2bN86tS1////////7+PexpuQrm9ftHhltHhot3dnwX5mxoJnxoJnw35kwn9ky49uzZl0zpt10Zx10Zt00J5206x/3LuH3LqH3LmG17aE2riF3LeB482r6uDV5dXB4cim4sqp4sqp4sqq4cmo3LuM3LiE27eB486z6uHZ5dS/4cim4cmm482w6N3T6NzQ3b2P27eC2rmG5NO96uLc5dO94smn4sqq4sqq4sus4sil3buJ3LmF3LmG3LmG3LmG3LiE2bJ76tS1////////07GkoVU/nEs3oFQ+oFM/ql9MwHtjxoJnxoJnw39kvn1iyY1s0Jp0z5x10Zx10Zt00J5206t/3LmG3LmG3LmG2rmG27mG2raB482u6uHX6eDZ6uLc6uHb6uHb6uLd6N/Y3L+U27eB27eB5NC36uLc6eDY6uLc6uHc6uHd6N3T4s603LuL27iE2rqI4Mek59rK6uLb6uLc6uHb6uHb6+Tg6d3R3byN3LiD3LmG3LmG3LmG27eD2LJ66tS1////////zaaZolhBpFpGpFlEo1pHrWdUwX1kxoJmxoJnw4FlvX1gyIxr0pt10Z110Zx10Zt00J5206t/3LmG3LmG3LmG2rmG27mG2reD38ak5dO+5NG55NG65NG55NG649O+5dC43byP27iD27iD4cil5dO+5NG55NG65NG65dG+486y27qJ27iE3LmG3LmG27Z/4Mei5dS+5NG65NK65NK65dO85M+z3buK3LiE3LmG3LmG3LmG2biE1rN56tS1////////z6mco1xFpFxGpFlFolhDqWBLwHxjxoNnxoJnwn9kwX5jy41t0Zt10Z110Zx10Zt00J5206t/3LmG3LmG3LmG2rmG27mG3LmG3LiF3LiD3LiD3LiD3LiC27iF2bmK3rmE3bmG3LmG3LmG3LiE3LiD3LiD3LiD3LiD3LiD3LiE3LmF3LmG3LmG3LmG3LmG3LiE3LiD27iD27eD27eD3LiD3LiE3LmG3LmG3LmG3LmG3LmG2biE1rJ56tS1////////z6mdo1lCo1hDpFpFolhDqWBLvnxixoJoxoJnxX5kxX9kzI5u0Zt10Z110Zx10Zt00J5206t/3LmG3LmG3LmG3LmG3LmG3LmG3LmF3LmF3LmF3LmF3LmF3LmF3LmF3LmF3LmG3LmG3LmG3LmF3LmF3LmF3LmF3LmF3LmF3LmF3LmG3LmG3LmG3LmG3LmG3LmF3LmF27mF2reF2reF27iF27iF3LmG3LmG3LmG3LmG3LmG3LmG2bN96dS2////////zaieoVhDo1hDpFpFolhDqWFKvHthw39mxoJnx4Blxn9jzI1t0Zt10Z110Zx10Zt00J5206t/3LmG3LmG3LmG3LmG2riG27mG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3bmI3LmG3LmG3LmG3LmG3LmG27mF2rmE2biE2biE2riE3LmG3LmG3LiH3LiG27iE3LiF1rR/5dW5////////y6idn1hCpFhDpFpFolhDqWFLvnxjwX9lxYJnxYBlxYBjzI5t0Zt10Z110Zx10Zt00J5206t/3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmF3LmF3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3bqH3bqG1LN+49O3////////zamdoVlCo1hDpFpFolhDqWBKv3tixIJnxoJnw39kwn9iy45t0Zt10Zx10J120J120J5206x/3LuI3LqG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LqG27mF27iF2LWA6Na5////////z6mcpFtGpVtHpFpEolhDqWFLwXxiyIJnx4JnxX9kwn5jyo5t0Zt10Zx10Zx20px20Z530qt+2LeD3LmG3LmG3LmG3LmG3LmG3bmG2beE2LeE3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmF27aB7Ni7////////z6mcpVxHpFxIpFpEolhDqmFLw31iyYJnxoJnxH9kwH1iyY1s0Zt10Z110Zx10Zt20Z950al91LOB3LmG3LmG3LmG3LmG27qF27uG27mG2riF3LmG3LmG3LmG3LqF3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3bqI27iF2reF3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LmG3LiE3LV+7Ne4////////z6mco11GpF1HpFlFolhDqmFLwn1ix4NmxoJnwn9kvn5iyY5t0Jp10J110Zx10Zt10Z540qt/1bWE2biG2riF3byH3byH3LuG3LuH3buH3buH3bqH3bqH3bqH3buG3bqH3bqH3bqH3bqH3bqH3bqH3bqH3bqH3bqH3bqH3bqH3bqH3bqH3bqH3bqH3bqH3buI3LmG27mG3bqH3bqH3bqH3bqH3bqH27iE27eC27eC27eC27WA3bmD7t3B////////zqmco11GpF1HpFlFolhDqWBLwX1ix4NmxoJnwX9kv39jy45tzpl0zpt10px10Jt0zpp00qR61K+C1K+B1K+A1rKC1rOC1rKC1rGC1rGC1rGC1rGC1rGC1rGC1rGC1rGC1rGC1rGC1rGC1rGC1rGC1rGC1rGC1rGC1rGC1rGC1rGC1rGC1rGC1rGC1rGC1rGC1rGC17GC1rGC1rGC17GC1rGB17KD4sCS4sWa4sad4cSZ3MCT59S0+fPo////////zqidpF1HpV1HpFlFolhDqWBLv3tixIFmxYJnw39kwn5jy41sz5p1z5x20px10Jt0z5pz0Jx1z6J40aJ50KJ50KF50KF50KF50KF50KF50KF50KF50KF50KF50KF50KF50KF50KF50KF50KF50KF50KF50KF50KF50KF50KF50KF50KF50KF50KF50KF50KF50KF40KF40KF50KF4zqB4z6B40aJ54biV8eLQ9eze9Ora7+fV+PXw////////////zaeepVxIp11HpFlEolhDqWFLvXthwX9kxYJnxoFmxH9ky45t0Jx30Z120Zx10Zx10Zx2z512zpx00Zt00Zt00Zt00Zt00Zt00Zt00Zt00Zt00Zt00Zt00Zt00Zt00Zt00Zt00Zt00Zt00Zt00Zt00Zt00Zt00Zt00Zt00Zt00Zt00Zt00Zt00Zt00Zt00Jt10Zt00Jt00Zt00Zt0zplz0Zpz0Zpz16iK+PHt////////////////////////////zqidpV1Hp11IpFlEolhDqWFLvXxhw4BkxoJnxoJnxYBlzI9w0Zx20Zx10Zx10Zx10Zx20Z130Z120Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Jx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Jt00Jt00Jx10Jx1z5t10Zx10Zt00Jt01KiI9u/o////////////////////////////z6mdpFxGpVxGpFlFolhDqWBKv3xhxYJmxoFnxoJnxYFmzY9w0pt20Z120Z120Z120Z110Jx10Jx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx1z5tzzptz0J12zpt1zJly0Jpz0Jpyz5lwz6eE9e7n////////////////////////////z6mdo1lCo1hDpFpFolhDqmFLwX5jx4Fmxn9nxoFnxoFnyIlsz5Vz0px30p530p540Z52z5x0z5x00Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx10Zx1z5t0zpt00Jx20p540p540px306B7376l+fTv////////////////////////////z6mdo1lCo1hDpFpFolhDqmFLxH5jyYNnxoFnxoJnxoJnwYFlx4hqz5Jxz5Ryz5RyzpRxzpRxzpRxzpRxzpRxzpVxzpRxzpVxzZVyzpVyzpRxzpRxzpRxzpRxzpRxzpNwzZNwzpRxzpRxzpRxzpRxzpRxzpRxzpRxzpRxzpRxzpRxzpRxzpRxzpRxzpRxzpRxxpBsv49rzaWJ4sKr47+p5L2n6cy4+/Xx//7+////////////////////////////z6mdo1lCo1hDpFpFolhDqmFLwnxix4JmxIBkw39lxYFnxYFmxYJnx4Rox4Rox4Rox4Rox4Rox4Rox4Rox4Rox4Rox4Rox4Rox4Rox4Rox4Rox4Rox4Rox4Rox4Rox4Rox4Rox4Rox4Rox4Rox4Rox4Rox4Rox4Rox4Rox4Rox4Rox4Rox4Rox4Rox4Rox4RoxYJmwoNo2bmp/Pn2/Pj2/Pj2/fv5////////////////////////////////////z6mdo1lCo1hDpFpFolhDqWBKwHxhxYFmwn9kwX5kwn9lw4FlwoBkw4BlxoFmxoFmxoFmxoFmxoFmxoFmxoFmxoFmxoFmxoFmxoFmxoFmxoFmxoFmxoFmxoFmxoFmxoFnxoFnxoFmxoFmxoFmxoFmxoFmxoFmxoFmxoFmxoFmxoFmxoFmxoFmxoFmxoFmxoFmxX9kx4Rp4r+y////////////////////////////////////////////////////zqieolhDo1hDpFlEpFtFrWlQv31jwn9kw39jw39lxIBlxIFlw4FkxIFmxoJnxoJnxoJnxoJnxoJnxoJnxoJnxoJnxoJnxoJnxoJnxoJnxoJnxoJnxoJnxoJnxoJnxoJnxoJnxoJnxoJnxoJnxoJnxoJnxoJnxoJnxoJnxoJnxoJnxoJnxoJnxoJnxIBlw4Flw3xgxn1k47yv////////////////////////////////////////////////////zKieoFhDo1hDpFpFo1pEq2VOv3xjw4BnxYFnxoJoyIJnyIJnyIJox4Jnw4FmwX9lxYFmyINoyYNox4Nox4NoxYJowoFmwoBmxYJox4NoyYNoyYNox4Nox4Nnx4NnxoJnxoJnyIJnx4Jnx4JnxoJow4FnwoBmxIFnxoJox4NoyYRoyINoxoJnxYBlxH9jxIBkwnteyIFq5sG4////////////////////////////////////////////////////zqmdolhCo1hDpFpFolhDpl1ItXJbwH1mwn9nw39mxH9lx4Bmxn5mwH1lvX1jvntkwX1jxH9lxoBmxIBmw39kwH1lvn1lvn5kwX5lxH9nxoBnxoBmw39lwX9mxIBmyIVqyYVqyoVqyYVqyYVqyYVqx4RqxoRpyIVqx4RqxYBmxoBmw39jw4Bnx4lyyYt1xoVwx4lx3bSl9+ro////////////////////////////////////////////////////0KmcpFtDo1pEpFpFpFpFpFtGqGFLrmhSr2lTsGhSsGlSsmlTsWhSrWhRrmlSsGhSr2hSsGlSsWlTsGlTsGhRr2hSr2lTr2lSr2hSsGlTsWlTsWlTsGhSrmhTsWlTtW5WtW5WtW5WtW5WtW5WtW5WtW5Wtm5Wtm9WtG1VsWlTsGhRr2hPvYJv38G26dHJ5szF6NDJ9+/s////////////////////////////////////////////////////////0amcpl5GpF1HpFlFpFpFpFpFo1lEolhDolhDolhDolhDoldDolhDolhDolhDolhDolhDolhDoldDoldDolhDolhDolhDolhDolhDolhDoldDolhDolhDolhDoldDoVdCoVdCoVdCoVdCoVdCoVdCoVdCoVdCoVdCoVdColdDoVVBoldCu4Z09Ozp////////////////////////////////////////////////////////////////////////0Kibpl5GpV5IpFlEpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFpFo1hDpFpFuoRy8OXi////////////////////////////////////////////////////////////////////////z6WaolVAo1hEpFhEo1hDollDo1lDo1lEo1lDolhDollDollEo1lDo1lDpFlEpFlEo1hDo1hDpFlDpFlEolhEo1hEpFlEpFlDollDollEo1lEo1lEo1lDo1lEo1lEo1hEo1hEo1hEpFhEo1hEo1hEo1lDo1lEo1lEollEpFlEo1dDoVI+t4Bx8OXj////////////////////////////////////////////////////////////////////////3b+4rmlYolRCp11KpVxIpF1Ho11IpFxJpF1IpF1IpF5JpF5KpV5Jpl5IpV1Io1xJpF1Jp11JqF5Ip15JpF1KpF1KpF5Jpl9Io15Iol5Kpl5Kpl5JpV5IpV1Jol1KolxLpF1KqF1JqVxKqFxLpl1Ko15Iol5Io15JpF1LqV5KqFpFpVhFyJ+X9e/u/////////////////////////////////////////////////////////////////////////v394MW+voh6wY19wo5+wY5/v42AvIuAwY2Awo+AwY+BwY+Bwo+Bwo9/vox9uYt+vY+Cw5CCw4+Aw4+Awo+AwY+BuYx/vY1/wo+AwY+Awo+Awo+Awo+AwI6AuYuAu4yDwY+BxZCAxY+Bw4+Cwo+Bu41+uIx8v41/w46CxI5+w4x4zaGT9u3r////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////);
  width: 64px;   height: 64px;} 
 )=====";
