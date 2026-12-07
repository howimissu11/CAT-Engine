% quick create in MATLAB:
fs = 1000; t = (0:999)'/fs; x = sin(2*pi*100* t); % 100 Hz tone
data = [x, zeros(size(x))];
writematrix(data, 'test_sin.txt', 'Delimiter',' ');
