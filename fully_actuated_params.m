%% Position controller params
Kp_pos = [5; 0.8; 0.8];
Ki_pos = [1; 0.01; 0.12];
Kd_pos = [1.5; 1.5; 0.4];

%% Velocity controller params
Kp_vel = [0.1; 1.2; 1.55];
Ki_vel = [0.01; 0.01; 0.01];
Kd_vel = [100; 0.6; 0.6];

%% Attitude controller params
Kp_att = [0.5; 0.5; 0.5];
Ki_att = [0.01; 0.01; 0.01];
Kd_att = [0.8; 0.8; 0.8];

%% Angular rate controller params
Kp_rate = [0.4; 0.4; 0.4];
Ki_rate = [0.02; 0.02; 0.02];
Kd_rate = [0.6; 0.6; 0.6];

%% Desired position
pos_sp = [0; 0; -1.96];

%% Limits
% Velocity limits
v_lim = [7; 7; 7];
% Angular velocity limits
pqr_lim = [1; 1; 1];
% Acceleration limits
a_lim = [1.5; 1.5; 3];
% Angular acceleration limits
pqr_dot_lim = [2; 2; 2];
% Control input in FLU flame limits
U_sat = [1; 1; 4; 1; 1; 1];
% Maximum omega square (for motor safety)
omega_sq_max = 2e8;
% Maximum omega square (for normalisation purpose)
w_sq_max = 1e6;

%% Initial conditions
Vm_0 = [0 0 0];
xme_0 = [0 0 0];
mass_0 = 2.02;
inertia = diag([0.011, 0.015, 0.021]);
pm_0 = [0 0 0];
eul_0 = [0 0 0];
snr_ratio = 50;
noise_variance = 1e-4;