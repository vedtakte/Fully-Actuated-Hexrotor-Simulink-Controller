% Extract from Simulink output struct
% Fix 3D shape: Convert [3×1×N] → [N×3]
temp = squeeze(out.pos_des.signals.values);   % Now [3 × N]
pos_des_mat = temp.';                         % Transpose to [N × 3]

% Already correct shape for pos_current
pos_current_mat = squeeze(out.pos_current.signals.values);

pos_current_mat = out.pos_current.signals.values;

% ✅ Fix shape if needed
if size(pos_des_mat, 2) > size(pos_des_mat, 1)
    pos_des_mat = pos_des_mat';
end

% ✅ 3D Plot
figure;
grid on; axis equal;
xlabel('X'); ylabel('Y'); zlabel('Z');
title('Hexrotor 3D Trajectory: Desired vs Actual');
view(3);
hold on;

h_des = animatedline('Color','b','LineWidth',1.5);
h_act = animatedline('Color','r','LineWidth',1.5);
h_des_dot = plot3(0,0,0,'bo','MarkerFaceColor','b');
h_act_dot = plot3(0,0,0,'ro','MarkerFaceColor','r');
legend('Desired', 'Actual');

N = size(pos_des_mat, 1);
for i = 1:N
    addpoints(h_des, pos_des_mat(i,1), pos_des_mat(i,2), pos_des_mat(i,3));
    addpoints(h_act, pos_current_mat(i,1), pos_current_mat(i,2), pos_current_mat(i,3));
    
    set(h_des_dot, 'XData', pos_des_mat(i,1), 'YData', pos_des_mat(i,2), 'ZData', pos_des_mat(i,3));
    set(h_act_dot, 'XData', pos_current_mat(i,1), 'YData', pos_current_mat(i,2), 'ZData', pos_current_mat(i,3));
    
    drawnow limitrate;
end
