#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColor;

out vec3 StarColor;

uniform mat4 view;
uniform mat4 projection;

void main()
{
    StarColor = aColor;
    // Bintang bersifat statis di langit (local position absolut)
    gl_Position = projection * view * vec4(aPos, 1.0);
    // Bintang ukurannya dibikin kecil imut (1.5 pixel)
    gl_PointSize = 1.5; 
}