#vertex shader
#version 460 core
layout (location = 0) in vec3 aPos;

uniform mat4 u_LightSpaceMatrix;
uniform mat4 u_ModelMatrix;

void main()
{
    gl_Position = u_LightSpaceMatrix * u_ModelMatrix * vec4(aPos, 1.0);
}
#fragment shader
#version 460 core

void main()
{             
    // gl_FragDepth = gl_FragCoord.z;
}