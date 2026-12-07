data = readtable('fourier_output.csv');

freq = data.freq;
mag = data.magnitude;
ph  = data.phase;

figure('Color','white','Position',[100 100 900 500]);

tiledlayout(2,1,'TileSpacing','compact','Padding','compact');

% Magnitude plot
nexttile;
plot(freq, mag, 'LineWidth', 1.4);
xlabel('Frequency (Hz)');
ylabel('Magnitude');
title('FFT Magnitude Spectrum');
grid on;
xlim([0 max(freq)]);

% Phase plot
nexttile;
plot(freq, ph, 'LineWidth', 1.2);
xlabel('Frequency (Hz)');
ylabel('Phase (rad)');
title('FFT Phase Spectrum');
grid on;
xlim([0 max(freq)]);

saveas(gcf,'fft_spectrum.png');
