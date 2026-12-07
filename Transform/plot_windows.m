% plot_windows.m
% Show effect of window on one example signal file "test_signal.txt" (1-col: samples)
% Usage: put a time-domain file 'test_signal.txt' in same folder.

x = load('test_sin.txt');N = length(x);
t = (0:N-1)';

w_none = ones(N,1);
w_hann = 0.5*(1-cos(2*pi*(0:N-1)'/(N-1)));
w_ham = 0.54 - 0.46*cos(2*pi*(0:N-1)'/(N-1));

figure('Position',[100 100 1000 600]);
subplot(3,1,1); plot(t, x.*w_none); title('No Window');
subplot(3,1,2); plot(t, x.*w_hann); title('Hann Window');
subplot(3,1,3); plot(t, x.*w_ham); title('Hamming Window');
sgtitle('Time-domain Windowing (Example)');
exportgraphics(gcf,'window_comparison.png','Resolution',300);
