#version 330 core
out vec4 FragColor;
in vec3 FragPos;
in vec3 Normal;

uniform vec3 objectColor;
uniform vec3 lightColor;
uniform vec3 lightPos;
uniform vec3 viewPos;
uniform bool isDrawingEdges;

vec3 goochModel(vec3 cSurface) {
    //according to p. 106, n = cSurface
    
    vec3 cCool = vec3(0.0f, 0.0f, 0.55f) + 0.25f * cSurface;
    vec3 cWarm = vec3(0.3f, 0.3f, 0.0f) + 0.25f * cSurface;
    vec3 cHighlight = vec3(1.0f, 1.0f, 1.0f);

    vec3 surfaceNormal = normalize(Normal);
    vec3 lightDir = normalize(lightPos - FragPos);
    vec3 viewVector = normalize(viewPos - FragPos);

    float t = (dot(surfaceNormal, lightDir) + 1.0f) / 2.0f;
    vec3 r = 2.0f * dot(surfaceNormal, lightDir) * surfaceNormal - lightDir;
    float s = clamp(100.0f * dot(r, viewVector) - 97.0f, 0.0f, 1.0f);

    vec3 cShaded = s * cHighlight + (1.0f - s) * (t * cWarm + (1.0f - t) * cCool);
    return cShaded;
}

void main() {
    if (isDrawingEdges) {
        FragColor = vec4(0.1f, 1.0f, 0.1f, 1.0f);
        return;
    }

    FragColor = vec4(goochModel(objectColor), 1.0f);
}