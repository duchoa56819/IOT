const robot = document.getElementById('the-robot');
const robotStateLabel = document.getElementById('robot-state');
const taskDesc = document.getElementById('task-desc');
const progressFill = document.getElementById('progress-fill');
const destBtns = document.querySelectorAll('.dest-btn');

// Coordinate map for nodes (bottom %, left %)
const nodes = {
    'base': { bottom: 10, left: 10 },
    'a': { bottom: 50, left: 10 },
    'b': { bottom: 50, left: 50 },
    'c': { bottom: 90, left: 50 }, // mapped to top 10 = bottom 90
    'd': { bottom: 90, left: 90 }
};

let isMoving = false;

destBtns.forEach(btn => {
    btn.addEventListener('click', () => {
        if (isMoving) {
            alert("Robot is currently executing a task. Please wait.");
            return;
        }

        const targetId = btn.getAttribute('data-target');
        const coords = nodes[targetId];
        const destName = btn.innerText.trim();

        // UI Updates
        destBtns.forEach(b => b.classList.remove('active'));
        btn.classList.add('active');
        
        isMoving = true;
        robotStateLabel.textContent = `Moving to ${destName}`;
        robotStateLabel.className = 'value text-warning';
        taskDesc.textContent = `Delivering to: ${destName}`;
        progressFill.style.width = '0%';
        progressFill.style.transition = 'width 0s';
        
        // Simulate progress bar
        setTimeout(() => {
            progressFill.style.transition = 'width 2s linear';
            progressFill.style.width = '100%';
        }, 50);

        // Move Robot SVG/Div
        // In a real app, the robot would send its current coordinates via MQTT/WebSocket.
        // Here we simulate the movement visually.
        robot.style.bottom = coords.bottom + '%';
        robot.style.left = coords.left + '%';

        // Finish movement simulation
        setTimeout(() => {
            isMoving = false;
            robotStateLabel.textContent = `Arrived at ${destName}`;
            robotStateLabel.className = 'value text-success';
            btn.classList.remove('active');
            
            if(targetId === 'base') {
                robotStateLabel.textContent = `Idle - Charging Station`;
                taskDesc.textContent = `Charging...`;
            } else {
                taskDesc.textContent = `Waiting for payload removal at ${destName}`;
            }
        }, 2000); // 2s matches CSS transition duration
    });
});
