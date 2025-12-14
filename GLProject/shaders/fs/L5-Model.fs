#version 460 core
out vec4 FragColor;

in vec3 fragPos;
in vec3 fragNormal;
in vec2 texCoord;

uniform vec3 objectColor;
uniform sampler2D texture_diffuse1;
uniform vec3 lightPos;
uniform vec3 viewPos;
uniform bool blinn;
uniform float aaa;

void main()
{
     vec3 color = texture(texture_diffuse1, texCoord).rgb * objectColor;

    vec3 ambient = 0.2 * color * (aaa + 0.4 );
    
    vec3 lightDir = normalize(lightPos - fragPos);
    vec3 normal = normalize(fragNormal);
    
    float diff=max(dot(lightDir,normal),0.0);
    vec3 diffuse=diff*color*1.5f * (aaa + 0.4 ) ;
    
    vec3 specular = vec3(0.0);
    
    FragColor = vec4(ambient + diffuse + specular, 1.0);
}