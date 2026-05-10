#version 330 core
out vec4 FragColor;

in vec2 TexCoords;
in vec3 FragPos; // Normal bawaan sengaja gak kita pakai buat shading tajam

uniform vec3 viewPos; 
uniform vec3 lightPos; 
uniform sampler2D texture_diffuse1;

uniform bool isSun;     
uniform vec3 sunColor;       
uniform float cloudDarkness; 
uniform vec3 skyColor; 

void main()
{
    // 1. RENDER MATAHARI
    if(isSun) {
        FragColor = vec4(sunColor, 1.0); 
        return;
    }

    vec4 texColor = texture(texture_diffuse1, TexCoords);
    if(texColor.a < 0.1) { discard; }

    // 2. WARNA MURNI TEXTURE
    // Kita gak ngubah/mudar-in warna teksturnya sama sekali kecuali pas lagi mendung
    vec3 warnaDasar = texColor.rgb;
    if (cloudDarkness > 0.0) {
        vec3 darkCloudColor = vec3(0.2, 0.25, 0.3); 
        warnaDasar = mix(warnaDasar, darkCloudColor, cloudDarkness * 0.6);
    }

    // ==========================================
    // 🔪 LOW-POLY SHADING (TAJAM & KAKU)
    // ==========================================
    // Hitung normal secara matematis per-pixel di layar.
    // Ini bikin shadingnya gak membulat/pudar, tapi TEGAS dan KOTAK-KOTAK!
    vec3 xTangent = dFdx(FragPos);
    vec3 yTangent = dFdy(FragPos);
    vec3 norm = normalize(cross(xTangent, yTangent));

    // ==========================================
    // 💡 HIGH CONTRAST LIGHTING
    // ==========================================
    vec3 actualLightPos = lightPos;
    vec3 currentLightColor;
    float ambientStrength;

    if(lightPos.y < -0.5) { 
        // 🌙 MALAM HARI
        actualLightPos = vec3(-lightPos.x, -lightPos.y, -lightPos.z);
        currentLightColor = vec3(0.3, 0.45, 0.7); // Biru terang biar tekstur tetap kelihatan
        ambientStrength = 0.35; 
    } else {
        // ☀️ SIANG HARI
        // Pakai warna putih kekuningan yang MURNI TERANG
        currentLightColor = vec3(1.0, 0.98, 0.9);
        // Ambient dibikin pas (0.4) biar bagian yang kena bayangan gelap, tapi gak hitam pekat
        ambientStrength = 0.4; 
    }

    vec3 lightDir = normalize(actualLightPos - FragPos);

    // A. Ambient (Warna dasar saat di area bayangan)
    vec3 ambient = ambientStrength * currentLightColor * warnaDasar;

    // B. Diffuse (Warna saat langsung kena sorotan cahaya matahari)
    float diff = max(dot(norm, lightDir), 0.0);
    // Kita kasih booster (1.2) biar area yang kena cahaya beneran NYALA warnanya
    vec3 diffuse = diff * currentLightColor * warnaDasar * 1.2; 

    // C. SPECULAR DIMATIKAN!
    // Ini rahasia Low-Poly biar gak kelihatan kayak plastik kusam.

    // GABUNGKAN HASIL (Tanpa embel-embel Fog atau Gamma Correction yang bikin pudar)
    vec3 result = ambient + diffuse;

    FragColor = vec4(result, 1.0);
}