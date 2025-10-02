#include "wavefront.h"
#include "texture.h"
#include "uniforms.h"

#include "draw.h"        
#include "app.h"        // classe Application a deriver

#include <cmath>
#include <ctime>

class TP : public App
{
public:
    // constructeur : donner les dimensions de l'image, et eventuellement la version d'openGL.
    TP() : App(1024, 640) {}
    
    // creation des objets de l'application
    int init( )
    {
        pos_texture = make_vec3_texture( 0, 1024, 640, GL_RGB32F);
        color_texture =  make_vec3_texture( 0, 1024, 640, GL_RGBA);
        normal_texture = make_vec3_texture( 0, 1024, 640, GL_RGB8_SNORM);
        depth_texture = make_depth_texture( 0, 1024, 640, GL_DEPTH_COMPONENT);

        program_out = read_program("src/shader/shader_out_TP2.glsl");
        program_print_errors(program_out);

        program = read_program("src/shader/shader_TP2.glsl");
        program_print_errors(program);
        
        map = read_mesh("data/rungholt/rungholt.obj");
        map.bounds(pMin, pMax);
        std::cout << "The min is x: " << pMin.x << " y: " << pMin.y << " z: " << pMin.z << std::endl;
        std::cout << "The max is x: " << pMax.x << " y: " << pMax.y << " z: " << pMax.z << std::endl;
        texture = read_texture(0, "data/rungholt/rungholt-RGBA.png");

        glGenFramebuffers(1, &framebuffer);
        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, framebuffer);

        glFramebufferTexture(GL_DRAW_FRAMEBUFFER,  /* attachment */ GL_COLOR_ATTACHMENT0, /* texture */ color_texture, /* mipmap level */ 0);
        glFramebufferTexture(GL_DRAW_FRAMEBUFFER,  /* attachment */ GL_COLOR_ATTACHMENT1, /* texture */ normal_texture, /* mipmap level */ 0);
        glFramebufferTexture(GL_DRAW_FRAMEBUFFER,  /* attachment */ GL_COLOR_ATTACHMENT2, /* texture */ pos_texture, /* mipmap level */ 0);
        glFramebufferTexture(GL_DRAW_FRAMEBUFFER,  /* attachment */ GL_DEPTH_ATTACHMENT, /* texture */ depth_texture, /* mipmap level */ 0);
        
        GLenum buffers[]= { /* sortie / location 0 */ GL_COLOR_ATTACHMENT0, /* sortie / location 1 */ GL_COLOR_ATTACHMENT1, GL_COLOR_ATTACHMENT2};

        glDrawBuffers(3, buffers);

        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);

        GLenum status = glCheckFramebufferStatus(GL_DRAW_FRAMEBUFFER);
        if (status != GL_FRAMEBUFFER_COMPLETE) {
            std::cerr << "framebuffer not complete" << std::endl;
            exit(1);
        }

        view = Translation(0, -6, 0);
        // view = Translation(0, -20, -100);
        numLight = 100;
        std::srand(std::time({}));

        for(int i = 0; i < numLight; i++) {
            int x = (rand() % (int)(pMin.x - pMax.x)) + pMin.x;
            int y = (rand() % (int)(pMin.y - pMax.y)) + pMin.y;
            int z = (rand() % (int)(pMin.z - pMax.z)) + pMin.z;
            lightPosition.emplace_back(x, y, z);
            lightColor.emplace_back(100 * (rand() % 2), 100 * (rand() % 2), 100 * (rand() % 2));
        }

        pitch = 0;

        // etat openGL par defaut
        glClearColor(0.2f, 0.2f, 0.2f, 1.f);        // couleur par defaut de la fenetre

        glClearDepth(1.f);                          // profondeur par defaut
        glDepthFunc(GL_LESS);                       // ztest, conserver l'intersection la plus proche de la camera
        glEnable(GL_DEPTH_TEST);                    // activer le ztest

        return 0;   // pas d'erreur, sinon renvoyer -1
    }

    // destruction des objets de l'application
    int quit( )
    {
        map.release();
        glDeleteFramebuffers(1, &framebuffer);
        return 0;   // pas d'erreur
    }

    int update( const float time, const float delta ) {
        SDL_Event Event;
        if(key_state(SDLK_SPACE) == 1){
            view = Translation(0, -0.02 * delta, 0) * view;
        }
        if(key_state(SDLK_LSHIFT) == 1){
            view = Translation(0, 0.02 * delta, 0) * view;
        }
        if(key_state(SDLK_q) == 1){
            view = Translation(0.02 * delta, 0, 0) * view;
        }
        if(key_state(SDLK_d) == 1){
            view = Translation(-0.02 * delta, 0, 0) * view;
        }
        if(key_state(SDLK_z) == 1){
            view = Translation(0, 0, 0.02 * delta) * view;
        }
        if(key_state(SDLK_s) == 1){
            view = Translation(0, 0, -0.02 * delta) * view;
        }
        if(key_state(SDLK_a) == 1){
            view = RotationY(-0.07 * delta) * view;
        }
        if(key_state(SDLK_e) == 1){
            view = RotationY(0.07 * delta) * view;
        }
        if(key_state(SDLK_r) == 1){
            pitch -= 0.07 * delta;
        }
        if(key_state(SDLK_f) == 1){
            pitch += 0.07 * delta;
        }
        return 0;
    }
    
    // dessiner une nouvelle image
    int render()
    {
        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, framebuffer);
        glViewport(0, 0, 1024, 640); 

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        
        
        Transform projection = Perspective(45, float(window_width()) / float(window_height()), 0.1, 1000);
        
        glUseProgram(program_out);
        program_use_texture(program_out, "diffuse_color", 0, texture, 0);
        Transform model= Identity() * Translation(0, 0, 0);
        Transform mvp= projection * (RotationX(pitch) * view) * model;
        program_uniform(program_out, "mvpMatrix", mvp);
        program_uniform(program_out, "modelMatrix", model);
        map.draw(program_out, true, true, true, false, false);

        
        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
        glViewport(0, 0, window_width(), window_height());
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glUseProgram(program);
        program_use_texture(program, "colorTexture", 0, color_texture, 0);
        program_use_texture(program, "normalTexture", 1, normal_texture, 0);
        program_use_texture(program, "posTexture", 2, pos_texture, 0);
        program_uniform(program, "numLight", numLight);
        program_uniform(program, "lightPosition", lightPosition);
        program_uniform(program, "lightColor", lightColor);
        glDrawArrays(GL_TRIANGLES, 0, 3);


        return 1;
    }

protected:
    GLuint program;
    GLuint program_out;
    GLuint framebuffer;
    GLuint pos_texture;
    GLuint color_texture;
    GLuint depth_texture;
    GLuint normal_texture;
    GLuint texture;

    Mesh map;
    Transform view;
    Point pMin, pMax;
    std::vector<vec3> lightPosition;
    std::vector<vec3> lightColor;
    int numLight;
    float pitch;
};


int main( int argc, char **argv )
{
    // il ne reste plus qu'a creer un objet application et la lancer 
    TP tp;
    tp.run();
    
    return 0;
}
