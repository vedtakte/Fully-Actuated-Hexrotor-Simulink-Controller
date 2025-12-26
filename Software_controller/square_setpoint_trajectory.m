function pos_des = square_setpoint_trajectory(t)
    % Output: 3x1 desired position
    pos_des = [0; 0; 0];

    if t < 10
        z = t / 10;
        pos_des = [0; 0; z];

    elseif t < 20
        pos_des = [1; 0; 1];

    elseif t < 30
        pos_des = [1; 1; 1];

    elseif t < 40
        pos_des = [0; 1; 1];

    else
        pos_des = [0; 0; 1];
    end
end
