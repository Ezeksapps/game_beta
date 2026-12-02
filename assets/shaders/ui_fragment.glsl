uniform sampler2D g_texture;

in VertexData {
    vec4 color;
    vec2 uv;
} FS_in;

out vec4 outColor;

void main() {
    outColor = FS_in.color * texture(g_texture, FS_in.uv);
}
