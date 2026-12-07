import { initializeApp } from "https://www.gstatic.com/firebasejs/10.12.0/firebase-app.js";
import {getDatabase,ref,onValue,update,push} from "https://www.gstatic.com/firebasejs/10.12.0/firebase-database.js";

const firebaseConfig = {
  apiKey: "AIzaSyBzI9l1vOoIpTzsYSbjZFPBwonYhBmg7Co",
  authDomain: "transitguard-aa784.firebaseapp.com",
  databaseURL: "https://transitguard-aa784-default-rtdb.asia-southeast1.firebasedatabase.app",
  projectId: "transitguard-aa784"
};

const app = initializeApp(firebaseConfig);
const db = getDatabase(app);

const homeRef = ref(db, "home");
const securityRef = ref(db, "home/security");
const logsRef = ref(db, "home/logs");

const securityBanner = document.getElementById("securityBanner");
const entryStatusText = document.getElementById("entryStatusText");
const resetAlertBtn = document.getElementById("resetAlertBtn");

const tempCard = document.getElementById("tempCard");
const tempValue = document.getElementById("tempValue");
const humValue = document.getElementById("humValue");
const doorValue = document.getElementById("doorValue");
const outsideMotionValue = document.getElementById("outsideMotionValue");
const insideMotionValue = document.getElementById("insideMotionValue");
const logsList = document.getElementById("logsList");

const TEMP_THRESHOLD = 31;
let previousEnteredState = false;
let previousOutsideState = false;
let previousHighTempState = false;

function speakAlert(text) {
  if (!("speechSynthesis" in window)) return;
  window.speechSynthesis.cancel();
  const utterance = new SpeechSynthesisUtterance(text);
  utterance.rate = 1;
  utterance.pitch = 1;
  window.speechSynthesis.speak(utterance);
}

function showBrowserNotification(title, body) {
  if ("Notification" in window && Notification.permission === "granted") {
    new Notification(title, { body });
  }
}

document.addEventListener(
  "click",
  () => {
    if ("Notification" in window && Notification.permission === "default") {
      Notification.requestPermission();
    }
  },
  { once: true }
);

resetAlertBtn.addEventListener("click", () => {
  update(securityRef, { entered: false });
  push(logsRef, {
    message: "Entry alert acknowledged and reset",
    type: "info",
    timestamp: new Date().toLocaleString()
  });
});

onValue(homeRef, (snapshot) => {
  const data = snapshot.val();
  if (!data) return;

  const security = data.security || {};
  const env = (data.environment && data.environment.livingRoom) || {};
  const logs = data.logs || {};

  const isEntered = Boolean(security.entered);
  const isOutsideMotion = Boolean(security.outsideMotion);

  if (isEntered) {
    securityBanner.className = "banner banner-alert";
    entryStatusText.textContent = "WARNING — Someone Entered the House!";
    resetAlertBtn.style.display = "inline-block";

    if (!previousEnteredState) {
      speakAlert("Alert! Someone entered the house.");
      showBrowserNotification("Security Alert", "Someone entered the house!");
    }
  } else if (isOutsideMotion) {
    securityBanner.className = "banner banner-outside";
    entryStatusText.textContent = "NOTICE — Outside Movement Detected in Premises";
    resetAlertBtn.style.display = "none";

    if (!previousOutsideState) {
      showBrowserNotification("Premises Notice", "Outside movement detected in the premises.");
    }
  } else {
    securityBanner.className = "banner banner-secure";
    entryStatusText.textContent = "SECURE — No Entry Detected";
    resetAlertBtn.style.display = "none";
  }
  previousEnteredState = isEntered;
  previousOutsideState = isOutsideMotion;

  const doorOpen = Boolean(security.doorOpen);
  doorValue.textContent = doorOpen ? "OPEN" : "CLOSED";
  doorValue.className = doorOpen ? "card-value status-text text-danger" : "card-value status-text text-safe";

  outsideMotionValue.textContent = isOutsideMotion ? "DETECTED" : "CLEAR";
  outsideMotionValue.className = isOutsideMotion ? "card-value status-text text-warning" : "card-value status-text text-safe";

  const isOccupied = Boolean(security.insideMotion);
  insideMotionValue.textContent = isOccupied ? "OCCUPIED" : "EMPTY";
  insideMotionValue.className = isOccupied ? "card-value status-text text-danger" : "card-value status-text text-safe";

  if (typeof env.temperature === "number") {
    tempValue.textContent = env.temperature.toFixed(1);
    const isHighTemp = env.temperature >= TEMP_THRESHOLD;
    if (isHighTemp) {
      tempCard.classList.add("card-warning");
      if (!previousHighTempState) {
        showBrowserNotification("Temperature Warning", `Indoor temperature reached ${env.temperature.toFixed(1)}°C`);
      }
    } else {
      tempCard.classList.remove("card-warning");
    }
    previousHighTempState = isHighTemp;
  }

  if (typeof env.humidity === "number") {
    humValue.textContent = env.humidity.toFixed(0);
  }

  const logEntries = Object.values(logs).slice(-15).reverse();
  if (logEntries.length === 0) {
    logsList.innerHTML = '<li class="muted">No activity recorded yet.</li>';
  } else {
    logsList.innerHTML = logEntries
      .map((item) => {
        const cls =
          item.type === "security"
            ? "log-security"
            : item.type === "outside"
            ? "log-outside"
            : item.type === "temp"
            ? "log-temp"
            : "";
        return `<li class="${cls}"><span>${item.message}</span><span class="muted">${item.timestamp || ""}</span></li>`;
      })
      .join("");
  }
});
