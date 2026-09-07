#vertex shader
#version 460 core
layout(location = 0) in vec3 aPos;

out vec3 FragPos;

layout (std140, binding = 0) uniform CameraMatrices {
    mat4 u_ViewMatrix;
    mat4 u_ProjectionMatrix;
};

void main()
{
    FragPos = aPos;

    mat4 staticView = mat4(mat3(u_ViewMatrix)); 

    vec4 pos = u_ProjectionMatrix * staticView * vec4(aPos, 1.0);
    gl_Position = pos.xyww;
}

#fragment shader
#version 460 core
out vec4 FragColor;
in vec3 FragPos;

uniform vec3 u_BelowHorizonColor; // E.g., Dark brown/ground color
uniform vec3 u_HorizonColor;      // E.g., Bright white/light blue haze
uniform vec3 u_AboveHorizonColor; // E.g., Deep sky blue

void main() {
    // 1. Normalize FragPos to ensure uniform height tracking regardless of cube size
    vec3 viewDir = normalize(FragPos);
    
    // 2. Extract the vertical component (-1.0 at bottom to 1.0 at top)
    float height = viewDir.y;
    
    vec3 finalColor;

    if (height >= 0.0) {
        // --- ABOVE THE HORIZON ---
        // Blend from the horizon color to the sky color over the bottom 30% of the upper hemisphere
        float t = smoothstep(0.0, 0.3, height);
        finalColor = mix(u_HorizonColor, u_AboveHorizonColor, t);
    } else {
        // --- BELOW THE HORIZON ---
        // Blend from the horizon color to the ground color over the top 10% of the lower hemisphere
        float t = smoothstep(0.0, -0.1, height);
        finalColor = mix(u_HorizonColor, u_BelowHorizonColor, t);
    }
    
    FragColor = vec4(finalColor, 1.0);
}
