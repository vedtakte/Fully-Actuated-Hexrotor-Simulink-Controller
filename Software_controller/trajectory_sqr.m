% Time vector from 0 to 50 seconds
t = 0:0.1:50;

% Preallocate position array
pos = zeros(length(t), 3);

% Evaluate the trajectory at each time step
for i = 1:length(t)
    pos(i,:) = square_setpoint_trajectory(t(i))';
end

% Plot the 3D trajectory
figure;
plot3(pos(:,1), pos(:,2), pos(:,3), 'b-', 'LineWidth', 2);
grid on; axis equal; view(3);
xlabel('X [m]'); ylabel('Y [m]'); zlabel('Z [m]');
title('3D Square Trajectory via Setpoints');
