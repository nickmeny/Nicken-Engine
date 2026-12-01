#version 330

in vec2 fragTexCoord;
in vec4 fragColor;

out vec4 finalColor;

uniform sampler2D texture0;

void main()
{
    if (fragTexCoord.y > 50.0) 
    {
        vec2 circleUV = vec2(fragTexCoord.x, fragTexCoord.y - 100.0);
        float dist = length(circleUV);

        float delta = fwidth(dist);
        float alpha = 1.0 - smoothstep(1.0 - delta, 1.0 + delta, dist);

        if (alpha <= 0.0) discard;

        finalColor = vec4(fragColor.rgb, fragColor.a * alpha);
    }
    else if (fragTexCoord.y > 5.0) 
    {
        finalColor = fragColor;
    }
    else 
    {
        vec4 texel = texture(texture0, fragTexCoord);
        
        if (texel.a < 0.01) discard; 

        finalColor = texel * fragColor;
    }
}