#version 330
 
#ifdef VERTEX_SHADER
// doit calculer la position d'un sommet dans le repere projectif
// indice du sommet : gl_VertexID


uniform mat4 mvpMatrix;
uniform mat4 mvpInvMatrix;
uniform vec3 light;
uniform vec3 materialTypes[16];

layout(location= 0) in vec3 position;
layout(location= 1) in vec2 texcoord;
layout(location= 2) in vec3 normal;
layout(location= 4) in uint material;

out vec2 vertex_texcoord;
out vec3 normalOut;
out vec3 lightOut;
out vec3 materialTypesOut[16];
flat out uint vertex_material;

void main( )
{
    normalOut = normal;
    lightOut = light;
    gl_Position= mvpMatrix * vec4(position, 1.0);
    vertex_texcoord= texcoord;
    vertex_material= material;
    materialTypesOut = materialTypes;
}
#endif
 
#ifdef FRAGMENT_SHADER

in vec2 vertex_texcoord;
in vec3 normalOut;
in vec3 lightOut;
in vec3 materialTypesOut[16];
flat in uint vertex_material;

// doit calculer la couleur du fragment
void main( )
{
    float cos_theta= dot(normalize(normalOut), normalize(lightOut));
    gl_FragColor= vec4(materialTypesOut[vertex_material]*(cos_theta/255.f), 1);
    //gl_FragColor = vec4(positionOut, 1);
}
#endif
