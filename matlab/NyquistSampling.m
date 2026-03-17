%%
clear; close all; clc;

%Ts = 0.01; 
Ts = 0.1;
Fs = 1/Ts; 
Nfft = 1024;
Tfinal = (Nfft-1)*Ts; 
sampled_time = 0:Ts:Tfinal;
dt = 0.001; time = 0:dt:Tfinal;

w0 = 51.5*pi;
w0 = 5.15*pi;
xt = sin(w0*time);
xn = sin(w0*sampled_time);

figure(1);
plot(time, xt, 'b:', 'LineWidth', 2);
hold on;
stem(sampled_time, xn, 'r');
grid on;
xlabel('time [sec]');
ylabel('signal [-]');
xlim([0, 1]);

Xw = fftshift(fft(xn, Nfft));
FreqRange = (-Nfft/2:Nfft/2-1)*(Fs/Nfft);
magXw2 = abs(Xw).^2/Nfft;
figure(2);
plot(FreqRange,magXw2);
grid on;
xlabel('freq [Hz]'); ylabel('|X(Womega)|^2');
