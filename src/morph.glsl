uniform sampler2D letters;
in vec2 uv;
flat in vec4 tint;
flat in int symbol;
out vec4 pixel;
void main(){
    float ink=texture(letters,(vec2(symbol%16,symbol/16)+uv)/vec2(16,8)).r;
    pixel=vec4(tint.rgb,tint.a*(.055+.945*ink));
}
