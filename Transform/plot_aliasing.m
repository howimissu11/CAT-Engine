% plot_aliasing.m
% Show aliasing: two sinusoids sampled at different fs

fs1 = 200; t = (0:1/1000:1-1/1000)'; % high-res ground truth
x = sin(2*pi*90*t) + 0.5*sin(2*pi*130*t); % 90 Hz + 130 Hz

% sample at fs = 200
fs = fs1;
n = 0:1/fs:0.99;
xs = sin(2*pi*90*n) + 0.5*sin(2*pi*130*n);

figure('Position',[100 100 900 500]);
subplot(2,1,1); plot(t, x); title('High-resolution signal (truth)');
subplot(2,1,2); stem(n, xs); title(sprintf('Sampled at %d Hz (aliasing visible)', fs));
exportgraphics(gcf,'aliasing_demo.png','Resolution',300);
