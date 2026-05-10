#version 330 core
out vec4 FragColor;

in vec3 StarColor;

// --- SAKLAR TRANSPARANSI BINTANG ---
uniform float starAlpha; 

void main()
{
    // Bintang warnanya solid, tapi transparansinya diatur secara halus dari C++
    FragColor = vec4(StarColor, starAlpha);
}