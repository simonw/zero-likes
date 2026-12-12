set -eo pipefail
g++ -O3 -march=native -ffast-math -fopenmp -std=c++17 -I. breakdown/show.cpp -o breakdown/view
OMP_NUM_THREADS=7 breakdown/view | ffmpeg -loglevel error -y -f rawvideo -pix_fmt rgb24 -s 1440x864 -r 15 -i - -vf 'scale=out_color_matrix=bt709:out_range=tv,format=yuv420p,setsar=1' -c:v libx264 -pix_fmt yuv420p -crf 17.5 -preset fast -threads 5 -colorspace bt709 -color_primaries bt709 -color_trc bt709 -g 30 -movflags +faststart -metadata title="Zero Likes • Animation breakdown" Zero-Likes-breakdown.mp4
ffprobe -v error -count_frames -show_entries stream=duration,codec_name,nb_read_frames,width,height,r_frame_rate Zero-Likes-breakdown.mp4
