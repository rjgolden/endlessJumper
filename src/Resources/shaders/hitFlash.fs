#version 330

in vec2 fragTexCoord;
in vec4 fragColor;

uniform sampler2D texture0;
uniform float flashAmount;

out vec4 finalColor;

void main()
{
    vec4 texel = texture(texture0, fragTexCoord);

    vec3 flashColor = vec3(1.0, 1.0, 1.0);

    vec3 result = mix(texel.rgb, flashColor, flashAmount);

    finalColor = vec4(result, texel.a) * fragColor;
}