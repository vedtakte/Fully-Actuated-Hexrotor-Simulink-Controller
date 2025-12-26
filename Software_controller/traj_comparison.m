% Extract desired and current positions
   % Convert to [N x 3] matrix
raw = out.pos_des.signals.values;  % likely [3 x 1 x N]
pos_des_mat = squeeze(permute(raw, [3 1 2]));  % --> [N x 3]
pos_current_mat  = squeeze(out.pos_current.signals.values);   % [N x 3]










figure;
plot3(pos_des_mat(:,1), pos_des_mat(:,2), pos_des_mat(:,3), 'r--', 'LineWidth', 2); hold on;
plot3(pos_current_mat(:,1), pos_current_mat(:,2), pos_current_mat(:,3), 'b-', 'LineWidth', 2);

grid on; axis equal; view(3);
xlabel('X [m]');
ylabel('Y [m]');
zlabel('Z [m]');
title('3D Trajectory: Desired vs Actual');
legend('Desired Trajectory', 'Actual Trajectory');
