uniform sampler2D alphabet;
in vec2 atlas;
flat in float pulse;
out vec4 pixel;
void main(){pixel=vec4(texture(alphabet,atlas).r*pulse);}
