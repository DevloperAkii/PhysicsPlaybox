#vertex shader
#version 460 core

layout (location = 0) in vec3 aPos; 

out vec3 nearPoint;
out vec3 farPoint;

layout (std140, binding = 0) uniform CameraMatrices {
    mat4 u_ViewMatrix;
    mat4 u_ProjectionMatrix;
};

vec3 UnprojectPoint(float x, float y, float z, mat4 view, mat4 projection) {
    mat4 viewInverse = inverse(view);
    mat4 projInverse = inverse(projection);
    vec4 unprojectedPoint = viewInverse * projInverse * vec4(x, y, z, 1.0);
    return unprojectedPoint.xyz / unprojectedPoint.w;
}

void main() {
    nearPoint = UnprojectPoint(aPos.x, aPos.y, 0.0, u_ViewMatrix, u_ProjectionMatrix);
    farPoint = UnprojectPoint(aPos.x, aPos.y, 1.0, u_ViewMatrix, u_ProjectionMatrix);
    
    gl_Position = vec4(aPos, 1.0); 
}


#fragment shader
#version 460 core

out vec4 FragColor;

in vec3 nearPoint;
in vec3 farPoint;

layout (std140, binding = 0) uniform CameraMatrices {
    mat4 u_ViewMatrix;
    mat4 u_ProjectionMatrix;
};

vec4 grid(vec3 fragPos3D, float scale) {
    vec2 coord = fragPos3D.xz * scale; 
    vec2 derivative = fwidth(coord);
    
    // Tweak this value to change overall line thickness!
    // 1.0 = Default (1 pixel thin), 2.5 = Thicker, 4.0 = Bold
    float lineWidth = 2.0; 
    
    // Calculate the raw pixel-step value for lines
    vec2 gridLines = abs(fract(coord - 0.5) - 0.5) / (derivative * lineWidth);
    float line = min(gridLines.x, gridLines.y);
    
    // Calculate a dedicated pixel-step centered exactly on the 0.0 origin axes
    vec2 axisLines = abs(coord) / (derivative * lineWidth);
    
    // Baseline grid color: Dark gray/black lines
    vec4 color = vec4(0.2, 0.2, 0.2, 1.0 - min(line, 1.0));
    
    // Smoothly blend the colorful axes based on the identical pixel thickness rules
    // Z-axis runs along Z (X=0), so evaluate axisLines.x
    if (axisLines.x < 1.0) {
        color = mix(color, vec4(0.0, 0.0, 1.0, 1.0), 1.0 - axisLines.x); // Blue for Z-axis
    }
    // X-axis runs along X (Z=0), so evaluate axisLines.y
    if (axisLines.y < 1.0) {
        color = mix(color, vec4(1.0, 0.0, 0.0, 1.0), 1.0 - axisLines.y); // Red for X-axis
    }
        
    return color;
}



float computeDepth(vec3 pos) {
    vec4 clip_space_pos = u_ProjectionMatrix * u_ViewMatrix * vec4(pos.xyz, 1.0);
    return (clip_space_pos.z / clip_space_pos.w) * 0.5 + 0.5;
}

void main() {
    // 1. Calculate ray tracking direction
    vec3 rayDir = farPoint - nearPoint;
    
    // 2. Solve for 't' where the ray intersects the Y = 0 plane
    // Formula: nearPoint.y + t * rayDir.y = 0 -> t = -nearPoint.y / rayDir.y
    float t = -nearPoint.y / rayDir.y;
    
    // 3. Discard if the intersection occurs behind the camera ray setup
    if (t < 0.0) discard;
    
    // 4. Reconstruct the 3D position
    vec3 fragPos3D = nearPoint + t * rayDir;
    
    // 5. Update depth buffer mapping 
    gl_FragDepth = computeDepth(fragPos3D);
    
    // 6. Exponential distance fading (Replaces hardcoded depth-plane math)
    // Adjust the 0.015 multiplier to increase or decrease how far out the grid remains visible
    float distanceToCam = length(fragPos3D - nearPoint);
    float fading = exp(-distanceToCam * 0.015);
    
    // 7. Compose final fragment color output
    vec4 gridColor = grid(fragPos3D, 1.0);
    gridColor.a *= fading; 
    
    // Final check: If nothing has opacity, discard to protect underlying background clear-color
    if (gridColor.a < 0.01) discard;
    
    FragColor = gridColor;
}


