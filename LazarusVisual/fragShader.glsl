#version 330 core

out vec4 FragColor;
in vec4 OurColor;
in vec2 TexCoord;

uniform float uScale;
uniform sampler2D uTex;
uniform sampler2D uTex2;
void main()
{
    FragColor = mix(texture(uTex, TexCoord), texture(uTex2, TexCoord), 0.2);
    //FragColor = texture(uTex,TexCoord);
}