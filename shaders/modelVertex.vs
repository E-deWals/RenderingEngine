#version 400
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNor;
layout (location = 2) in vec2 aUv;
out vec3 fPos;
out vec3 fNor;
out vec2 uv;


//struct Light
//{
//    vec4 color;
//    vec3 position;
//    float intensity;
//    vec3 lightDirection;
//    int lightType;
//};
//uniform Light lights[10];

struct MVP
{
    mat4 model;
    mat4 view;
    mat4 projection;
};

uniform MVP mvp;


void main() {
  fPos = (mvp.model * vec4(aPos, 1.0)).rgb;
  fNor = (mvp.model * vec4(aNor, 0.0)).rgb;
  uv = aUv;
  gl_Position = mvp.projection * mvp.view * mvp.model * vec4(aPos, 1.0);
}



