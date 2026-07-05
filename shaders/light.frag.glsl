// shaders/light.frag.glsl
#version 330 core

in vec4 myvertex;
in vec3 mynormal;
in vec2 texcoord;
in vec3 TexCoords;  // Para cubemap

out vec4 fragColor;

uniform sampler2D tex;
uniform samplerCube skybox;  // Nueva: textura de cubemap
uniform int istex;
uniform int islight;
uniform int useCubemap;  // 1 = usar cubemap, 0 = usar textura 2D
uniform vec3 color;

uniform vec3 light0dirn;
uniform vec4 light0color;
uniform vec4 light1posn;
uniform vec4 light1color;

uniform vec4 ambient;
uniform vec4 diffuse;
uniform vec4 specular;
uniform float shininess;

vec4 ComputeLight(const in vec3 direction, const in vec4 lightcolor, const in vec3 normal, 
                  const in vec3 halfvec, const in vec4 mydiffuse, const in vec4 myspecular, 
                  const in float myshininess)
{
    float nDotL = dot(normal, direction);
    vec4 lambert = mydiffuse * lightcolor * max(nDotL, 0.0);
    
    float nDotH = dot(normal, halfvec);
    vec4 phong = myspecular * lightcolor * pow(max(nDotH, 0.0), myshininess);
    
    return lambert + phong;
}

void main(void) 
{
    // Elegir fuente de color: textura o color plano
    vec4 baseDiffuse;
    
    if (useCubemap == 1) {
        // Usar cubemap (skybox)
        baseDiffuse = texture(skybox, TexCoords);
    } else if (istex > 0) {
        // Usar textura 2D normal
        baseDiffuse = texture(tex, texcoord);
    } else {
        // Usar color plano
        baseDiffuse = vec4(color, 1.0);
    }
    
    if (islight == 0) {
        // Sin iluminación, solo color/textura
        fragColor = baseDiffuse;
    } else {
        const vec3 eyepos = vec3(0,0,0);
        vec3 mypos = myvertex.xyz / myvertex.w;
        vec3 eyedirn = normalize(eyepos - mypos);
        vec3 normal = normalize(mynormal);
        
        // Luz 0 - Direccional
        vec3 direction0 = normalize(light0dirn);
        vec3 half0 = normalize(direction0 + eyedirn);
        vec4 col0 = ComputeLight(direction0, light0color, normal, half0, 
                                 baseDiffuse, specular, shininess);
        
        // Luz 1 - Puntual
        vec3 position = light1posn.xyz / light1posn.w;
        vec3 direction1 = normalize(position - mypos);
        vec3 half1 = normalize(direction1 + eyedirn);
        vec4 col1 = ComputeLight(direction1, light1color, normal, half1, 
                                 baseDiffuse, specular, shininess);
        
        vec4 ambientTerm = ambient * baseDiffuse;
        fragColor = ambientTerm + col0 + col1;
    }
}