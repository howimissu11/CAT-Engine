%% ===== Load Data =====
plane = readmatrix("laplace_plane.csv"); % s_real,s_imag,L_real,L_imag
sr = plane(:,1); si = plane(:,2); Lr = plane(:,3); Li = plane(:,4);
L = complex(Lr, Li);

curve = readmatrix("laplace_curve.csv"); % omega, Re(L), Im(L)
omega = curve(:,1);
ReL = curve(:,2);
ImL = curve(:,3);

%% ===== Figure Setup =====
figure('Position',[100 100 1400 1000])
set(gcf,'DefaultAxesFontName','Arial','DefaultAxesFontSize',12)
set(gcf,'DefaultLineLineWidth',1.5)

%% ===== (1) log10(|L|) scatter =====
subplot(2,2,1);
lg = log10(abs(L)+1e-16);
p1 = prctile(lg,1);
p99 = prctile(lg,99);
lg_clip = min(max(lg,p1),p99);

scatter(sr, si, 25, lg_clip, 'filled', 'MarkerFaceAlpha',0.8, 'MarkerEdgeAlpha',0.3);
colormap(gca, parula(256));  % Nature 
colorbar;
caxis([p1 p99]);
axis equal; grid on;
xlabel('s_{real}'); ylabel('s_{imag}');
title('log_{10}|L(s)| (clipped)');

%% ===== (2) 3D scatter (phase color) =====
subplot(2,2,2);
c = angle(L); % phase color
scatter3(sr, si, lg, 20, c, 'filled', 'MarkerFaceAlpha',0.7);
colormap(gca, jet(256));  
colorbar('Ticks',[-pi 0 pi],'TickLabels',{'-\pi','0','\pi'});
xlabel('s_{real}'); ylabel('s_{imag}'); zlabel('log_{10}|L|');
title('3D log-mag with phase');
grid on; view([45 25]);

%% ===== (3) Re(L) contour =====
subplot(2,2,3);
F = scatteredInterpolant(sr, si, Lr,'natural','none');
gridx = linspace(min(sr), max(sr), 200);
gridy = linspace(min(si), max(si), 200);
[X,Y] = meshgrid(gridx, gridy);
Z = F(X(:), Y(:));
Z = reshape(Z, size(X));

% Gaussian smoothing
sigma = 0.5; sz = 11;
xk = -floor(sz/2):floor(sz/2);
G = exp(-(xk.^2)/(2*sigma^2)); G = G/sum(G);
Zf = conv2(conv2(Z,G,'same'),G','same');

% percentile clipping
p1 = prctile(Zf(:),1);
p99 = prctile(Zf(:),99);
cmax = max(abs([p1 p99]));
Zclip = min(max(Zf,-cmax),cmax);

contourf(X,Y,Zclip,40,'LineColor','none');
axis equal; grid on;
xlabel('s_{real}'); ylabel('s_{imag}');
title('Re(L) contour (clipped)');

% 红白蓝发散 colormap (兼容 MATLAB 所有版本)
n = 256;
r = [linspace(0,1,n/2) linspace(1,0,n/2)]';
g = linspace(0,1,n)';
b = [linspace(1,1,n/2) linspace(1,0,n/2)]';
colormap(gca,[r g b]);
caxis([-cmax cmax]);
colorbar;

%% ===== (4) Line slice along imaginary axis =====
subplot(2,2,4);
plot(omega, ReL, 'b', 'LineWidth',1.8); hold on;
plot(omega, ImL, 'r', 'LineWidth',1.8);
xlabel('\omega'); ylabel('Value');
title('L(s) along s = \sigma + i\omega');
legend({'Re(L)','Im(L)'}, 'Box','off');
grid on; box on;

%% ===== Save High-Resolution Figure (optional) =====
% print(gcf,'laplace_figure_nature.png','-dpng','-r300')
