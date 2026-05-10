#version 330 core
out vec4 FragColor;
in vec4 ParticleColor; // <--- Menerima vec4

void main()
{
    // Bikin partikel jadi bulat
    vec2 circCoord = 2.0 * gl_PointCoord - 1.0;
    float dist = dot(circCoord, circCoord);
    if(dist > 1.0) discard; 

    // Efek memudar di pinggiran bulatan
    float alphaBulat = 1.0 - dist;
    
    // Gabungkan alpha bulatan dengan alpha dari animasi C++ (ParticleColor.a)
    float finalAlpha = alphaBulat * ParticleColor.a * 0.8; 
    
    FragColor = vec4(ParticleColor.rgb, finalAlpha); 
}