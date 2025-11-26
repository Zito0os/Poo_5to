#version 330 core
out vec4 FragColor;

in vec2 TexCoord;

// texture samplers
uniform sampler2D texture_diffuse1;
uniform float alphaMultiplier;  // Multiplicador de opacidad específico para overlay

void main()
{    
    vec4 texColor = texture(texture_diffuse1, TexCoord);
    if(texColor.a < 0.1)
        discard;
    // Aplicar multiplicador de opacidad
    float finalAlpha = texColor.a * alphaMultiplier;
	FragColor = vec4(texColor.xyz, finalAlpha);
}
