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
    vec3 attenuation;

    //spotlight
    float spotLightAngle;
    float spotLightFalloff;
};
uniform Light lights[20];
uniform int lightCount;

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

//uniform sampler2D objectTexture;
uniform sampler2D textures[20];
uniform int textureCount;
void main()
{

// first iteration of light
   //vec4 objectColor = vec4(1,1,1,1);
//    vec3 finalColor = vec3(0,0,0);
//    vec4 objectColor = texture(objectTexture, uv);
//    vec3 R = reflect(normalize(lights[0].lightDirection), fNor);
//    vec3 V = normalize(fPos - camera.cameraPosition);
//    vec3 ambientColor = lights[0].intensity * lights[0].color.rgb * objectColor.rgb;
//    vec3 diffuse = max(dot(normalize(lights[0].lightDirection), normalize(fNor)), 0.0) * lights[0].color.rgb * objectColor.rgb;
//    vec3 specular = pow(max(dot(R,V), 0), lights[0].s) * lights[0].color.rgb * objectColor.rgb; // still needs to do * specular colour and obj colour
//    float distance = length(lights[0].position - fPos);
//    float attenuation = lights[0].attenuation.r + lights[0].attenuation.g * distance + lights[0].attenuation.b * distance * distance;
//       if(attenuation > 0)
//       {
//            finalColor = ambientColor + (diffuse + specular) / attenuation;
//       }
//       else
//       {
//            finalColor = (ambientColor + diffuse + specular);
//       }

//Declare base variables
    vec3 finalColor = vec3(0,0,0);
    vec4 objectColor = texture(textures[0], uv);
    vec3 normal = normalize(fNor);

    //Light Calculation
    vec3 cameraDirection = normalize(fPos - camera.cameraPosition);

        for(int i = 0; i < lightCount; i++)
            {
                //initialising ADS results
                vec3 ambientColor = vec3(0,0,0);
                vec3 diffuseColor = vec3(0,0,0);
                vec3 specularColor = vec3(0,0,0);

                //Ambient light
                if(lights[i].lightType == 0)
                {
                    ambientColor += lights[i].intensity * lights[i].color.rgb * objectColor.rgb;
                }
                //Directional light
                else if(lights[i].lightType == 1)
                {
                    float nDotL = max(dot(normalize(lights[i].lightDirection), normal),0);
                    diffuseColor += nDotL * lights[i].intensity * lights[i].color.rgb * objectColor.rgb;
                    if (nDotL > 0.0)
                    {
                        vec3 reflection = reflect(normalize(lights[i].lightDirection), normal);
                        specularColor += pow(max(dot(reflection, cameraDirection),0), lights[i].s) * lights[i].color.rgb * objectColor.rgb * lights[i].intensity;
                    }

                }

                //Point light
                else if(lights[i].lightType == 2)
                {
                    vec3 lightDirection = normalize(lights[i].position - fPos);

                    float nDotL = max(dot(lightDirection, normal),0);
                    diffuseColor += nDotL * lights[i].intensity * lights[i].color.rgb * objectColor.rgb;
                    if (nDotL > 0.0)
                    {
                        vec3 reflection = reflect(lightDirection, normal);
                        specularColor += pow(max(dot(reflection, cameraDirection),0), lights[i].s) * lights[i].color.rgb * objectColor.rgb * lights[i].intensity;
                    }

                }

                //Spot light
                else if(lights[i].lightType == 3)
                {
                    vec3 lightDirection = normalize(lights[i].position - fPos);
                    float angle = (dot(lightDirection, normalize(lights[i].lightDirection)) -1) * -90; // convert -1...1 to 180...0 to calculate the angle between the two directions
                    if(angle < lights[i].spotLightAngle)
                    {
                        float angleRatio = 0;
                        if(lights[i].spotLightAngle - lights[i].spotLightFalloff > 0)
                        {
                            angleRatio = pow(min(max((angle - lights[i].spotLightFalloff) / (lights[i].spotLightAngle - lights[i].spotLightFalloff),0),1), 1.5);
                        }
                        angleRatio = 1 - angleRatio;

                        float nDotL = max(dot(lightDirection, normal),0);
                        diffuseColor +=  nDotL * lights[i].intensity * angleRatio * lights[i].color.rgb * objectColor.rgb;
                        if(nDotL > 0.0)
                        {
                            vec3 reflection = reflect(lightDirection, normal);
                            specularColor += pow(max(dot(reflection, cameraDirection),0), lights[i].s) * lights[i].color.rgb * objectColor.rgb * lights[i].intensity;
                        }

                    }
                }

                //attenuation calculation
                float distance = length(lights[i].position - fPos);
                float attenuation = lights[i].attenuation.r + lights[i].attenuation.g * distance + lights[i].attenuation.b * distance * distance;
                if(attenuation > 0)
                {
                    finalColor += ambientColor + (diffuseColor + specularColor) / attenuation;
                }
                else
                {
                    finalColor += ambientColor + diffuseColor + specularColor;
                }
            }

   FragColor = vec4(finalColor, 1);
};

