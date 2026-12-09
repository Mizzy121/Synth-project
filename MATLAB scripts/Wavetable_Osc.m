%%
Fs = 48000;
N = 1024;
knobPos = 0:255;
note = round((60/255)*knobPos+24); %%vector for all notes based on knob position, c1-c6 60 notes, 255 knob positions, 24 is note of c1
freq = 440*2.^((note-69)/12); %%frequency of each note
f = freq(129); %%testing the knob position 

k = 0:N-1;           % table entry numbers 0, 1, 2 ... 1023
sineTable = sin(2*pi*k/N);            % one cycle, amplitude values from -1 to 1

plot(sineTable)
title('One sine cycle, 1024 entries')
xlabel('Table index'); 
ylabel('Value');

phaseStep = f * N / Fs;  %table entries per sample 
y = zeros(1, Fs); %creates one second of output ready to fill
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
sound(y, Fs)

figure
stairs(knobPos,freq);
title('Knob Position vs frequency')
xlabel('Knob Position')
ylabel('Frequency (Hz)')
exportgraphics(gcf, 'KnobPosVsFreq.png', 'Resolution', 300)

figure
semilogy(knobPos, freq)
title('Knob position vs frequency (log scale)')
xlabel('Knob Position')
ylabel('Frequency (Hz)')
exportgraphics(gcf, 'SemKnobPosVsFreq.png', 'Resolution', 300)