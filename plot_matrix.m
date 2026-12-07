%% Read matrix
M = readmatrix('RtR.csv');
Err = M - eye(size(M,1));

%% Create figure
figure('Color','w'); % White background
imagesc(Err);
axis equal; 
axis tight;
colorbar;
title('Orthogonality Error Heatmap: R^T R - I','FontSize',14,'FontWeight','bold');

%% Paper-style colormap (compatible with all versions)
colors = [0.0 0.2 0.6;   % Dark blue
          0.3 0.6 0.9;   % Light blue
          1.0 1.0 0.8;   % Light yellow
          1.0 0.6 0.0;   % Orange
          0.6 0.0 0.0];  % Dark red
colormap(interp1(linspace(0,1,size(colors,1)), colors, linspace(0,1,256)));

%% Grid customization
grid on;
ax = gca;
ax.GridColor = [0.8 0.8 0.8];  % Light gray grid
ax.GridAlpha = 0.3;            % Semi-transparent

%% Add numeric values to each cell
for i = 1:size(Err,1)
    for j = 1:size(Err,2)
        text(j, i, sprintf('%.2e', Err(i,j)), ...
            'HorizontalAlignment','center', ...
            'Color','white', ...
            'FontSize',12, ...
            'FontWeight','bold');
    end
end

%% Customize axis labels
ax.XTick = 1:size(Err,2);
ax.YTick = 1:size(Err,1);
ax.XTickLabel = 1:size(Err,2);
ax.YTickLabel = 1:size(Err,1);
ax.FontSize = 12;
ax.LineWidth = 1;

%% Automatically save high-resolution figure
saveas(gcf,'Orthogonality_Error_Heatmap.png');  % PNG
print(gcf,'Orthogonality_Error_Heatmap.pdf','-dpdf','-r300');  % PDF, 300 dpi
