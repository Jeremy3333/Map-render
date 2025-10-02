#version 330

#ifdef VERTEX_SHADER
uniform mat4 mvpMatrix;
uniform mat4 modelMatrix;

layout(location= 0) in vec3 position;
layout(location= 1) in vec2 texcoord;
layout(location= 2) in vec3 normal;

out vec2 vertex_texcoord;
out vec3 vertex_position;
out vec3 normalOut;

void main()
{
    gl_Position = mvpMatrix * vec4(position, 1.0);
    normalOut = mat3(transpose(inverse(modelMatrix))) * normal;
    vertex_texcoord = texcoord;
    vertex_position = vec3(modelMatrix * vec4(position, 1.0));
}
#endif

#ifdef FRAGMENT_SHADER
layout(early_fragment_tests) in;
in vec2 vertex_texcoord;
in vec3 vertex_position;
in vec3 normalOut;

uniform sampler2D diffuse_color;
layout(location = 0) out vec3 frag_color;
layout(location = 1) out vec3 frag_normal;
layout(location = 2) out vec3 frag_pos;


void main()
{
    vec4 text = texture(diffuse_color, vertex_texcoord);
    
    // Discard fragment if alpha is 0
    if (text.a == 0.0) {
        discard;
    }
    
    frag_color = text.rgb;
    
    // Normalize the normal
    frag_normal = normalOut;
    // vec3 n = normalize(normalOut);

    frag_pos = vertex_position;
}
#endif