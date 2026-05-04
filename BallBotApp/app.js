// --- UI Elements ---
const connectBtn = document.getElementById('connect-btn');
const connectionStatus = document.getElementById('connection-status');
const connectionText = document.getElementById('connection-text');

// Telemetry
const valPitch = document.getElementById('val-pitch');
const valRoll = document.getElementById('val-roll');
const barPitch = document.getElementById('bar-pitch');
const barRoll = document.getElementById('bar-roll');

// PID
const sliders = {
    kp: document.getElementById('kp-slider'),
    ki: document.getElementById('ki-slider'),
    kd: document.getElementById('kd-slider')
};
const vals = {
    kp: document.getElementById('kp-val'),
    ki: document.getElementById('ki-val'),
    kd: document.getElementById('kd-val')
};

// Joystick
const joystickBase = document.getElementById('joystick-base');
const joystickStick = document.getElementById('joystick-stick');
const valSpeed = document.getElementById('val-speed');
const valHeading = document.getElementById('val-heading');

// --- State ---
let isConnected = false;
let telemetryInterval = null;

// --- Event Listeners ---

// Update PID Values Display
Object.keys(sliders).forEach(key => {
    sliders[key].addEventListener('input', (e) => {
        vals[key].textContent = parseFloat(e.target.value).toFixed(2);
    });
});

document.getElementById('update-pid-btn').addEventListener('click', () => {
    if (!isConnected) {
        alert("Please connect to the BallBot first!");
        return;
    }
    // Simulate sending data
    const btn = document.getElementById('update-pid-btn');
    const originalText = btn.textContent;
    btn.textContent = "Updating...";
    btn.style.backgroundColor = "var(--success-color)";
    
    setTimeout(() => {
        btn.textContent = "Updated Successfully!";
        setTimeout(() => {
            btn.textContent = originalText;
            btn.style.backgroundColor = "";
        }, 1500);
    }, 500);
});

// Simulate Connection
connectBtn.addEventListener('click', () => {
    if (!isConnected) {
        // Connect
        connectBtn.innerHTML = '<i class="fa-solid fa-spinner fa-spin"></i> Connecting...';
        
        setTimeout(() => {
            isConnected = true;
            connectionStatus.classList.replace('disconnected', 'connected');
            connectionText.textContent = "Connected to BallBot (WebBLE)";
            connectBtn.innerHTML = '<i class="fa-brands fa-bluetooth-b"></i> Disconnect';
            connectBtn.style.background = "var(--danger-color)";
            connectBtn.style.boxShadow = "0 4px 15px rgba(239, 68, 68, 0.4)";
            
            startSimulatedTelemetry();
        }, 1500);
    } else {
        // Disconnect
        isConnected = false;
        connectionStatus.classList.replace('connected', 'disconnected');
        connectionText.textContent = "Disconnected";
        connectBtn.innerHTML = '<i class="fa-brands fa-bluetooth-b"></i> Connect';
        connectBtn.style.background = "";
        connectBtn.style.boxShadow = "";
        
        stopSimulatedTelemetry();
    }
});

// Telemetry Simulation (Since we don't have real hardware hooked up yet)
let simAnglePitch = 0;
let simAngleRoll = 0;

function startSimulatedTelemetry() {
    telemetryInterval = setInterval(() => {
        // Generate a random slight wobble to simulate balancing
        simAnglePitch += (Math.random() - 0.5) * 2; 
        simAngleRoll += (Math.random() - 0.5) * 2;
        
        // Clamp values to realistic limits
        if(simAnglePitch > 15) simAnglePitch = 15;
        if(simAnglePitch < -15) simAnglePitch = -15;
        if(simAngleRoll > 15) simAngleRoll = 15;
        if(simAngleRoll < -15) simAngleRoll = -15;

        valPitch.textContent = simAnglePitch.toFixed(2) + '°';
        valRoll.textContent = simAngleRoll.toFixed(2) + '°';
        
        // Map -20 to 20 range to 0% to 100% for the bars
        const pitchPercentage = ((simAnglePitch + 20) / 40) * 100;
        const rollPercentage = ((simAngleRoll + 20) / 40) * 100;
        
        barPitch.style.width = Math.min(Math.max(pitchPercentage, 0), 100) + '%';
        barRoll.style.width = Math.min(Math.max(rollPercentage, 0), 100) + '%';
        
        // Change color if tilted too far (warning)
        barPitch.style.backgroundColor = Math.abs(simAnglePitch) > 10 ? 'var(--danger-color)' : 'var(--primary-color)';
        barRoll.style.backgroundColor = Math.abs(simAngleRoll) > 10 ? 'var(--danger-color)' : 'var(--secondary-color)';

    }, 100);
}

function stopSimulatedTelemetry() {
    clearInterval(telemetryInterval);
    valPitch.textContent = '0.00°';
    valRoll.textContent = '0.00°';
    barPitch.style.width = '50%';
    barRoll.style.width = '50%';
    barPitch.style.backgroundColor = 'var(--primary-color)';
    barRoll.style.backgroundColor = 'var(--secondary-color)';
}

// --- Joystick Logic ---
let isDragging = false;
const maxDistance = 50; // max radius the stick can move

joystickBase.addEventListener('mousedown', startDrag);
document.addEventListener('mousemove', drag);
document.addEventListener('mouseup', endDrag);

// Touch support
joystickBase.addEventListener('touchstart', (e) => {
    e.preventDefault();
    startDrag(e.touches[0]);
}, {passive: false});
document.addEventListener('touchmove', (e) => {
    if(isDragging) e.preventDefault();
    drag(e.touches[0]);
}, {passive: false});
document.addEventListener('touchend', endDrag);

function startDrag(e) {
    isDragging = true;
    joystickStick.style.transition = 'none';
    updateJoystick(e);
}

function drag(e) {
    if (!isDragging) return;
    updateJoystick(e);
}

function updateJoystick(e) {
    const rect = joystickBase.getBoundingClientRect();
    const centerX = rect.left + rect.width / 2;
    const centerY = rect.top + rect.height / 2;
    
    let x = e.clientX - centerX;
    let y = e.clientY - centerY;
    
    const distance = Math.sqrt(x*x + y*y);
    
    if (distance > maxDistance) {
        x = (x / distance) * maxDistance;
        y = (y / distance) * maxDistance;
    }
    
    joystickStick.style.transform = `translate(${x}px, ${y}px)`;
    
    // Calculate Speed (0-100) and Heading (0-360)
    const speed = Math.round((Math.sqrt(x*x + y*y) / maxDistance) * 100);
    let heading = Math.round(Math.atan2(y, x) * (180 / Math.PI)) + 90;
    if (heading < 0) heading += 360;
    
    valSpeed.textContent = speed;
    valHeading.textContent = heading + '°';
}

function endDrag() {
    if (!isDragging) return;
    isDragging = false;
    joystickStick.style.transition = 'transform 0.2s ease';
    joystickStick.style.transform = `translate(0px, 0px)`;
    valSpeed.textContent = '0';
    valHeading.textContent = '0°';
}
