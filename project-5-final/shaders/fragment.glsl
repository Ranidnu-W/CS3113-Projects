#version 330

// the darkest the screen can get, so far away is never fully black
const float MIN_BRIGHTNESS = 0.2;

uniform sampler2D texture0;
uniform vec2 lightPosition; // the diver (in world coordinates)
uniform int  depthLevel;    // 0 = menu, 1 = shallows, 2 = reef, 3 = abyss
uniform int  lowOxygen;     // 1 while the low oxygen alarm is flashing

in vec2 fragTexCoord;
in vec2 fragPosition;

out vec4 finalColor;

// same light falloff as the lecture: bright near the light, dim far away
float attenuate(float distance, float linearTerm, float quadraticTerm)
{
    float attenuation = 1.0 / (1.0 +
                               linearTerm * distance +
                               quadraticTerm * distance * distance);

    return max(attenuation, MIN_BRIGHTNESS);
}

void main()
{
    vec4  color      = texture(texture0, fragTexCoord);
    float distance   = distance(lightPosition, fragPosition);
    float brightness = 1.0; // menus are not darkened at all

    // the deeper the dive, the faster the light fades
    if (depthLevel == 1)
    {
        brightness = attenuate(distance, 0.0002, 0.0000005);
    }
    else if (depthLevel == 2)
    {
        brightness = attenuate(distance, 0.0006, 0.000002);
    }
    else if (depthLevel == 3)
    {
        brightness = attenuate(distance, 0.0015, 0.000008);
    }

    vec3 rgb = color.rgb * brightness;

    // low oxygen: flash the screen red (more red, less green and blue)
    if (lowOxygen == 1)
    {
        rgb = vec3(rgb.r + 0.18, rgb.g * 0.8, rgb.b * 0.8);
    }

    finalColor = vec4(rgb, color.a);
}
