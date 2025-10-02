#version 330

#ifdef VERTEX_SHADER
out vec2 tex_coord;

void main()
{
    // Generate full-screen triangle vertices
    int vertexID = gl_VertexID;
    
    if (vertexID == 0) {
        gl_Position = vec4(-1.0, -1.0, 0.0, 1.0);
        tex_coord = vec2(0.0, 0.0);
    } else if (vertexID == 1) {
        gl_Position = vec4(3.0, -1.0, 0.0, 1.0);
        tex_coord = vec2(2.0, 0.0);
    } else {
        gl_Position = vec4(-1.0, 3.0, 0.0, 1.0);
        tex_coord = vec2(0.0, 2.0);
    }
}
#endif

#ifdef FRAGMENT_SHADER
layout(early_fragment_tests) in;

uniform sampler2D colorTexture;
uniform sampler2D normalTexture;
uniform sampler2D posTexture;

// Light properties
uniform int numLight;
uniform vec3 lightPosition[200];
uniform vec3 lightColor[200];

uniform mat4 mvpMatrix;
uniform mat4 modelMatrix;

in vec2 tex_coord;

void main()
{
    vec3 color = texelFetch(colorTexture, ivec2(gl_FragCoord.xy), 0).rgb;
	vec3 result = vec3(0.0f, 0.0f, 0.0f);
    
    // Normalize the normal
    vec3 n = normalize(texelFetch(normalTexture, ivec2(gl_FragCoord.xy), 0).xyz);
    vec3 vertex_position = texelFetch(posTexture, ivec2(gl_FragCoord.xy), 0).xyz;
    
    // First light calculation with distance attenuation
	for( int i = 0; i < numLight; ++i ) {
		vec3 toLight = lightPosition[i] - vertex_position;
		float dist = length(toLight);
		vec3 lightDir = normalize(toLight);
		float cos_theta = max(dot(n, lightDir), 0.0);
		float attenuation = 1.0 / (dist * dist); // Inverse square law
		vec3 lighting = lightColor[i] * cos_theta * color * attenuation;
		result += lighting;
	}
    // add ambient light
    vec3 ambient = 0.1 * color;

    gl_FragColor = vec4(result + ambient, 1.0);
}
#endif