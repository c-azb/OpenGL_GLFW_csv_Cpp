
#version 330 core

out vec4 color;
out vec4 FragColor;

in vec3 cor;
in vec2 TexCoord;
in vec3 Normal;
in vec3 FragPos;

struct Material {
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float shininess;
};

struct Light {
    vec3 position;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

uniform vec3 viewPos;
uniform Material material;
uniform Light light;

uniform sampler2D texture1;

void main()
{
    vec3 normal_ = Normal;
    if (!gl_FrontFacing)
        normal_ = - normal_;

    // ambient
    vec3 ambient = light.ambient * material.ambient;
    // diffuse
    vec3 norm = normalize(normal_);
    vec3 lightDir = normalize(light.position - FragPos);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = light.diffuse * (diff * material.diffuse);
    // specular
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    vec3 specular = light.specular * (spec * material.specular);
    // texture
    vec3 objectTexture = texture(texture1, TexCoord).xyz;
    // result
    vec3 result = (ambient + diffuse + specular) * objectTexture;

    FragColor = vec4(result, 1.0f);
	color = vec4(cor,1.0f);
}






