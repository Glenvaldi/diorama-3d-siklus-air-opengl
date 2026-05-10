#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec4 aColor; // <--- Sekarang vec4 (Ada Alpha)

out vec4 ParticleColor; // <--- Kirim vec4 ke Fragment Shader

uniform mat4 view;
uniform mat4 projection;

void main()
{
    ParticleColor = aColor;
    gl_Position = projection * view * vec4(aPos, 1.0);
    gl_PointSize = 6.0; 
}