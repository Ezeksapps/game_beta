layout(binding = 0) uniform Constants {
    mat4 g_projMatrix; // Not the main projection matrix, this is an ortho proj specifically for UI
    mat4 g_viewMatrix; // same view matrix from frame constants
};

layout(location = 0) in vec2 pos;
layout(location = 1) in vec2 uv;
layout(location = 2) in vec4 color;

out VertexData {
    vec4 color;
    vec2 uv;
} VS_out;

void main() {
    gl_Position = g_projMatrix * g_viewMatrix * vec4(pos.xy, 0.0f, 1.0f);
    VS_out.color = color;
    VS_out.uv    = uv;
}


