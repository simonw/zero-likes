set -e
node type.js
ffmpeg -loglevel error -y -i render/title%d.png -vf 'format=gbrap,premultiply=inplace=1,format=rgba' -pix_fmt rgba -f rawvideo render/text.rgba
ffmpeg -loglevel error -y -i render/title%d.png -vf "select='eq(mod(n,5),1)',scale=430:-1,tile=2x7:color=0x508698" -frames:v 1 render/test.png
du -h render/text.rgba
