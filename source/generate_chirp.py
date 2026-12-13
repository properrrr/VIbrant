# Convert the Luxart ST300 confirmation clip to embedded PCM.
# Requires ffmpeg. No volume, pitch, speed, or timing effects are applied.
from pathlib import Path
import subprocess, tempfile, wave, io
root=Path(__file__).resolve().parent
with tempfile.TemporaryDirectory() as tmp:
    wav=Path(tmp)/'On.wav'
    subprocess.run(['ffmpeg','-nostdin','-v','error','-y','-i',str(root/'On.ogg'),'-map_metadata','-1','-ac','1','-ar','44100','-c:a','pcm_s16le',str(wav)],check=True)
    with wave.open(str(wav),'rb') as r:
        params=r.getparams(); frames=r.readframes(r.getnframes())
    b=io.BytesIO()
    with wave.open(b,'wb') as w:
        w.setparams(params); w.writeframes(frames)
    data=b.getvalue()
(root/'chirp_wav.hpp').write_text('#pragma once\n// Luxart ST300 On.ogg converted to PCM by generate_chirp.py.\ninline constexpr unsigned char chirp_wav[]={\n'+''.join(' '+','.join('0x%02x'%x for x in data[i:i+16])+',\n' for i in range(0,len(data),16))+'};\n')
print(f'Embedded {params.nframes} samples, {params.nframes/params.framerate:.3f} s, {len(data)} bytes')
