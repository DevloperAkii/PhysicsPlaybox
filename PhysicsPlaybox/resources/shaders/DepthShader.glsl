#vertex shader
#version 460 core
layout (location = 0) in vec3 aPos;

uniform mat4 lightSpaceMatrix;

layout (std140, binding = 0) uniform CameraMatrices {
    mat4 u_ViewMatrix;
    mat4 u_ProjectionMatrix;
};

void main()
{
    gl_Position = lightSpaceMatrix * u_ViewMatrix * vec4(aPos, 1.0);
}
#fragment shader
#version 460 core

void main()
{             
    // gl_FragDepth = gl_FragCoord.z;
}