#version 400 core
out vec4 FragColor;
in vec3 fPos;
in vec3 fNor;
in vec2 uv;

struct Light
{
    vec4 color;
    vec3 position;
    float intensity;
    vec3 lightDirection;
    int lightType;
    float s;
};
uniform Light lights[10];

struct Camera
{
    vec3 cameraPosition;
};

struct MVP
{
    mat4 model;
    mat4 view;
    mat4 projection;
};

uniform MVP mvp;
uniform Camera camera;

uniform sampler2D objectTexture;
void main()
{
   //vec4 objectColor = vec4(1,1,1,1);
   vec4 objectColor = texture(objectTexture, uv);
   vec3 R = reflect(lights[0].lightDirection, fNor);
   vec3 V = normalize(camera.cameraPosition - fPos);
   vec3 ambientColor = lights[0].intensity * lights[0].color.rgb * objectColor.rgb;
   vec3 diffuse = max(dot(lights[0].lightDirection, fNor), 0.0f) * lights[0].color.rgb * objectColor.rgb;
   vec3 specular = pow(max(dot(R,V), 0), lights[0].s) * lights[0].color.rgb * objectColor.rgb; // still needs to do * specular colour and obj colour
   FragColor = vec4(ambientColor + diffuse + specular, 1);
};

