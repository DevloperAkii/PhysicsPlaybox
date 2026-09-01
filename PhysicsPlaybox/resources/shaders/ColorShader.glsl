#vertex shader
#version 460
layout(location = 0) in vec3 aPos; 
layout(location = 1) in vec3 aNormal; 

layout (std140, binding = 0) uniform CameraMatrices {
    mat4 u_ViewMatrix;
    mat4 u_ProjectionMatrix;
};

uniform mat4 u_ModelMatrix;

out vec3 Normal;

void main()
{
    Normal = mat3(transpose(inverse(u_ModelMatrix))) * aNormal;  

    gl_Position = u_ProjectionMatrix * u_ViewMatrix * u_ModelMatrix * vec4(aPos, 1.0);
}

#fragment shader
#version 460

out vec4 FragColor;

in vec3 Normal;  

uniform vec3 u_Color;

struct DirectionalLight {
    vec3 direction;
    // std140 layout automatically pads vec3 to a vec4 structure (16 bytes)
};

layout (std140, binding = 1) uniform Lights {
    DirectionalLight u_Light; // Fixed typo from 'Directional' to 'DirectionalLight'
};

void main()
{
    vec3 lightAmbient = vec3(0.2);
    vec4 color = vec4(u_Color, 1.0);

    // ambient
    vec3 ambient = lightAmbient * color.rgb;

    // diffuse 
    vec3 norm = normalize(Normal);
    float diff = max(dot(norm, normalize(u_Light.direction)), 0.0);
    vec3 diffuse = diff * color.rgb;  

    vec3 result = ambient + diffuse;
    FragColor = vec4(result, 1.0);
}