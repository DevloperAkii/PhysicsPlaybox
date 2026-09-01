#vertex shader
#version 460
layout(location = 0) in vec3 aPos; 

layout (std140, binding = 0) uniform CameraMatrices {
    mat4 u_ViewMatrix;
    mat4 u_ProjectionMatrix;
};

uniform mat4 u_ModelMatrix;

void main()
{
    gl_Position = u_ProjectionMatrix * u_ViewMatrix * u_ModelMatrix * vec4(aPos, 1.0);
}

#fragment shader
#version 460

out vec4 FragColor;

uniform vec3 u_Color;

void main()
{
    FragColor = vec4(u_Color, 1.0);
}