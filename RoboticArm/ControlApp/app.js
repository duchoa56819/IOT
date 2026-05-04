// UI Elements
const sliders = {
    base: document.getElementById('slider-base'),
    shoulder: document.getElementById('slider-shoulder'),
    elbow: document.getElementById('slider-elbow'),
    gripper: document.getElementById('slider-gripper')
};

const displays = {
    base: document.getElementById('val-base'),
    shoulder: document.getElementById('val-shoulder'),
    elbow: document.getElementById('val-elbow'),
    gripper: document.getElementById('val-gripper')
};

const btnHome = document.getElementById('btn-home');
const btnRecord = document.getElementById('btn-record');
const btnClear = document.getElementById('btn-clear');
const btnPlay = document.getElementById('btn-play');
const sequenceList = document.getElementById('sequence-list');

// Data State
let recordedSteps = [];
const homeAngles = { base: 90, shoulder: 90, elbow: 90, gripper: 45 };

// --- Slider Interactions ---
function updateDisplay(joint, value) {
    displays[joint].textContent = `${value}°`;
    // In a real app, send this value to ESP32 via WebSocket immediately for live preview
}

Object.keys(sliders).forEach(joint => {
    sliders[joint].addEventListener('input', (e) => {
        updateDisplay(joint, e.target.value);
    });
});

// --- Home Button ---
btnHome.addEventListener('click', () => {
    Object.keys(sliders).forEach(joint => {
        sliders[joint].value = homeAngles[joint];
        updateDisplay(joint, homeAngles[joint]);
    });
});

// --- Record Step ---
btnRecord.addEventListener('click', () => {
    const step = {
        base: parseInt(sliders.base.value),
        shoulder: parseInt(sliders.shoulder.value),
        elbow: parseInt(sliders.elbow.value),
        gripper: parseInt(sliders.gripper.value)
    };
    
    recordedSteps.push(step);
    renderSequence();
});

// --- Clear Memory ---
btnClear.addEventListener('click', () => {
    recordedSteps = [];
    renderSequence();
});

// --- Play Sequence ---
btnPlay.addEventListener('click', () => {
    if (recordedSteps.length === 0) return;
    
    btnPlay.disabled = true;
    btnPlay.innerHTML = '<i class="fa-solid fa-spinner fa-spin"></i> Playing...';
    
    const statusText = document.getElementById('conn-text');
    statusText.textContent = "Executing Sequence...";
    
    // Simulate playback (in reality, send the entire array to ESP32)
    let currentStep = 0;
    
    const interval = setInterval(() => {
        if (currentStep >= recordedSteps.length) {
            clearInterval(interval);
            btnPlay.disabled = false;
            btnPlay.innerHTML = '<i class="fa-solid fa-play"></i> Play Sequence';
            statusText.textContent = "System Ready";
            
            // Remove active highlights
            document.querySelectorAll('.seq-item').forEach(el => el.style.background = '#1e1e24');
            return;
        }
        
        // Highlight active step
        document.querySelectorAll('.seq-item').forEach(el => el.style.background = '#1e1e24');
        document.getElementById(`step-${currentStep}`).style.background = '#374151';
        
        // Move sliders visually to represent robot moving
        const stepData = recordedSteps[currentStep];
        Object.keys(sliders).forEach(joint => {
            sliders[joint].value = stepData[joint];
            updateDisplay(joint, stepData[joint]);
        });
        
        currentStep++;
    }, 1000); // 1 second per step
});

// --- Render UI ---
function renderSequence() {
    sequenceList.innerHTML = '';
    
    if (recordedSteps.length === 0) {
        sequenceList.innerHTML = `<li class="empty-state">No steps recorded. Move the sliders and click 'Record Step'.</li>`;
        btnPlay.disabled = true;
        return;
    }
    
    btnPlay.disabled = false;
    
    recordedSteps.forEach((step, index) => {
        const li = document.createElement('li');
        li.className = 'seq-item';
        li.id = `step-${index}`;
        li.innerHTML = `
            <div>
                <span class="seq-num">#${index + 1}</span>
                <span class="seq-data">
                    <span>B:${step.base}°</span>
                    <span>S:${step.shoulder}°</span>
                    <span>E:${step.elbow}°</span>
                    <span>G:${step.gripper}°</span>
                </span>
            </div>
            <i class="fa-solid fa-check" style="color: var(--success); font-size: 0.8rem;"></i>
        `;
        sequenceList.appendChild(li);
    });
    
    // Auto scroll to bottom
    const container = document.querySelector('.sequence-list-container');
    container.scrollTop = container.scrollHeight;
}
