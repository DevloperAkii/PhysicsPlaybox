#vertex shader
#version 450 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec4 aColor;

layout (std140, binding = 0) uniform CameraData {
    mat4 view;
    mat4 projection;
}; // Ensure this matches your layout offset indexing in GlobalUniform

out vec4 VertColor;

void main() {
    VertColor = aColor;
    gl_Position = projection * view * vec4(aPos, 1.0);
}

#fragment shader
#version 450 core

in vec4 VertColor;
out vec4 FragColor;

void main() {
    FragColor = VertColor;
}
