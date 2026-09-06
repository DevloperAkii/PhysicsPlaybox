#vertex shader
#version 460
layout(location = 0) in vec3 aPos; 
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aTexCoords;

layout (std140, binding = 0) uniform CameraMatrices {
    mat4 u_ViewMatrix;
    mat4 u_ProjectionMatrix;
};

uniform mat4 u_ModelMatrix;

out vec2 TexCoords;
out vec3 Normal;

void main()
{
    // Pass the vertex world-space position to translate vertices properly
    vec4 worldPos = u_ModelMatrix * vec4(aPos, 1.0);
    
    Normal = mat3(transpose(inverse(u_ModelMatrix))) * aNormal;  
    TexCoords = aTexCoords;

    // Multiply world position by view and projection
    gl_Position = u_ProjectionMatrix * u_ViewMatrix * worldPos;
}

#fragment shader
#version 460

out vec4 FragColor;

in vec3 Normal;  
in vec2 TexCoords;

uniform sampler2D u_Diffuse_0;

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

    vec4 color = texture(u_Diffuse_0, TexCoords);

    // ambient
    vec3 ambient = lightAmbient * color.rgb;

    // diffuse 
    vec3 norm = normalize(Normal);
    float diff = max(dot(norm, normalize(u_Light.direction)), 0.0);
    vec3 diffuse = diff * color.rgb;  

    vec3 result = ambient + diffuse;
    FragColor = vec4(result, 1);
}
