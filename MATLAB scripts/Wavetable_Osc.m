%%
Fs = 48000;
N = 1024;
f = 110;

k = 0:N-1;           % entry numbers 0, 1, 2 ... 1023
sineTable = sin(2*pi*k/N);            % one cycle, values from -1 to 1

plot(sineTable)
title('One sine cycle, 1024 entries')
xlabel('Table index'); 
ylabel('Value');

phaseStep = f * N / Fs;  %creates one second of output ready to fill
y = zeros(1, Fs);
wraps = 0;
phase = 0;

for n = 1:Fs
    idx = floor(phase) + 1;
    y(n) = sineTable(idx);
    phase = phase + phaseStep;
    if phase >= N
        wraps = wraps + 1;
        phase = phase - N; 
    end
end
   
fprintf('%d\n',wraps)

