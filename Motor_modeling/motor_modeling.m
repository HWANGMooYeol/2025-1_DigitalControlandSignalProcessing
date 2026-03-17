%%
clear; close all; clc;

Tstart = 0.0;
Tend = 5.0;
Tsim = 0.001;  %1ms
Ts = 0.005;

Time = Tstart:Tsim:Tend;

DATA = sim('Gcl.slx');

figure(), 
hold on, plot(DATA.simout);















%%
clear; close all; clc;

% 전달함수 정의
Gm = tf([5.538], [1 12.55]);                 % 플랜트
Gc = tf([2.331 58.536], [1]);                % 컨트롤러
Integrator = tf([1], [1 0]);                 % 적분기 (1/s)

% 전체 개루프 전달함수
G_open = Gc * Gm * Integrator;

% 폐루프 전달함수 (단위 피드백)
Gcl = feedback(G_open, 1);

% Step 응답 정보
info = stepinfo(Gcl)

% Step 응답 그래프
step(Gcl)
title('Closed-Loop Step Response with Integrator')
grid on

% Step 응답 정보 출력
stepinfo(Gcl)

% Step 응답 그래프
step(Gcl)
title('Closed-Loop Step Response')
grid on
