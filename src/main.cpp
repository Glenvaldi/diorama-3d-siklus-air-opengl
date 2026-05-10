#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <learnopengl/shader_m.h>
#include <learnopengl/camera.h>
#include <learnopengl/model.h>

#include <iostream>
#include <cmath> 
#include <vector>   
#include <cstdlib>  
#include <algorithm> 

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void mouse_callback(GLFWwindow* window, double xpos, double ypos);
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
void processInput(GLFWwindow *window);

const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

// ✨ SPAWN LEBIH DEKAT: Z diubah dari 15.0f ke 8.0f, Y naik ke 4.0f
Camera camera(glm::vec3(0.0f, 4.0f, 8.0f)); 
float lastX = SCR_WIDTH / 2.0f;
float lastY = SCR_HEIGHT / 2.0f;
bool firstMouse = true;

float deltaTime = 0.0f;
float lastFrame = 0.0f;

struct Particle {
    glm::vec3 Position;
    glm::vec3 Velocity;
    glm::vec3 Color;
    int Type; 
};

int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Diorama TA Siklus Air - Glen", NULL, NULL);
    if (window == NULL) { glfwTerminate(); return -1; }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) return -1;

    stbi_set_flip_vertically_on_load(false);
    
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_PROGRAM_POINT_SIZE); 
    glEnable(GL_BLEND);              
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    Shader ourShader("src/1.model_loading.vs", "src/1.model_loading.fs");
    Shader particleShader("src/particle.vs", "src/particle.fs"); 
    Shader starShader("src/star.vs", "src/star.fs"); 

    Model pulau("src/asset/pulau.obj");
    Model awan("src/asset/awan.obj");
    Model matahari("src/asset/matahari.obj"); 

    float pusatX = 0.0f;  
    float pusatZ = -2.5f; 
    float radiusEvap = 4.5f;  
    float radiusHujan = 3.5f; 

    std::vector<Particle> particles;
    int numEvaporasi = 180; 
    int numHujan = 300;     
    
    for(int i = 0; i < numEvaporasi; i++) {
        Particle p;
        p.Position = glm::vec3(pusatX + 0.5f + ((rand()%100)/50.0f - 1.0f) * radiusEvap, -1.5f + ((rand()%100)/100.0f), pusatZ + ((rand()%100)/50.0f - 1.0f) * radiusEvap);
        p.Velocity = glm::vec3(-0.2f, 0.4f + ((rand()%100)/100.0f)*0.3f, 0.0f); 
        p.Color = glm::vec3(0.7f, 0.9f, 1.0f); 
        p.Type = 0;
        particles.push_back(p);
    }

    for(int i = 0; i < numHujan; i++) {
        Particle p;
        p.Position = glm::vec3(pusatX + 1.0f + ((rand()%100)/50.0f - 1.0f) * radiusHujan, 2.5f + ((rand()%100)/100.0f), pusatZ + ((rand()%100)/50.0f - 1.0f) * radiusHujan);
        p.Velocity = glm::vec3(-0.8f, -2.5f - ((rand()%100)/100.0f)*1.5f, 0.0f); 
        p.Color = glm::vec3(0.1f, 0.4f, 0.9f); 
        p.Type = 1;
        particles.push_back(p);
    }

    unsigned int particleVAO, particleVBO;
    glGenVertexArrays(1, &particleVAO);
    glGenBuffers(1, &particleVBO);

    std::vector<float> starVertices;
    int numBintang = 800; 
    for(int i = 0; i < numBintang; i++) {
        float x = ((rand()%2000)/10.0f - 100.0f); 
        float y = ((rand()%1000)/10.0f + 10.0f);  
        float z = ((rand()%2000)/10.0f - 100.0f); 
        float r = 0.9f + (rand()%10)/100.0f;
        float g = 0.9f + (rand()%10)/100.0f;
        float b = 0.8f + (rand()%10)/100.0f;
        starVertices.push_back(x); starVertices.push_back(y); starVertices.push_back(z);
        starVertices.push_back(r); starVertices.push_back(g); starVertices.push_back(b);
    }

    unsigned int starVAO, starVBO;
    glGenVertexArrays(1, &starVAO);
    glGenBuffers(1, &starVBO);
    glBindVertexArray(starVAO);
    glBindBuffer(GL_ARRAY_BUFFER, starVBO);
    glBufferData(GL_ARRAY_BUFFER, starVertices.size() * sizeof(float), starVertices.data(), GL_STATIC_DRAW);
    
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(particleVAO);
    glBindBuffer(GL_ARRAY_BUFFER, particleVBO);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 7 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, 7 * sizeof(float), (void*)(3 * sizeof(float))); 
    glEnableVertexAttribArray(1);

    while (!glfwWindowShouldClose(window))
    {
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        processInput(window);

        float cycleDuration = 60.0f; 
        float timeInCycle = fmod(currentFrame, cycleDuration);

        float cloudDarkness = 0.0f; 
        if (timeInCycle < 24.0f) {
            cloudDarkness = 0.0f;
        } else if (timeInCycle < 32.0f) {
            cloudDarkness = (timeInCycle - 24.0f) / 8.0f; 
        } else if (timeInCycle < 54.0f) {
            cloudDarkness = 1.0f;
        } else {
            cloudDarkness = std::clamp(1.0f - ((timeInCycle - 54.0f) / 6.0f), 0.0f, 1.0f);
        }

        float evapGlobalAlpha = 0.0f;
        if (timeInCycle >= 0.0f && timeInCycle < 3.0f) {
            evapGlobalAlpha = timeInCycle / 3.0f;
        } else if (timeInCycle >= 3.0f && timeInCycle < 22.0f) {
            evapGlobalAlpha = 1.0f;
        } else if (timeInCycle >= 22.0f && timeInCycle < 26.0f) {
            evapGlobalAlpha = 1.0f - ((timeInCycle - 22.0f) / 4.0f);
        } else {
            evapGlobalAlpha = 0.0f;
        }

        float hujanGlobalAlpha = 0.0f;
        if (timeInCycle >= 30.0f && timeInCycle < 34.0f) {
            hujanGlobalAlpha = (timeInCycle - 30.0f) / 4.0f;
        } else if (timeInCycle >= 34.0f && timeInCycle < 52.0f) {
            hujanGlobalAlpha = 1.0f;
        } else if (timeInCycle >= 52.0f && timeInCycle < 58.0f) {
            hujanGlobalAlpha = 1.0f - ((timeInCycle - 52.0f) / 6.0f);
        } else {
            hujanGlobalAlpha = 0.0f;
        }

        float radiusOrbit = 6.0f;    
        float kecepatanOrbit = 0.02f; 
        float sunX = sin(currentFrame * kecepatanOrbit) * radiusOrbit;
        float sunY = cos(currentFrame * kecepatanOrbit) * radiusOrbit;
        float sunZ = -1.0f; 
        glm::vec3 currentSunPos = glm::vec3(sunX, sunY, sunZ);

        float sunsetThreshold = 3.0f; 
        glm::vec3 sunDayColor(1.0f, 0.95f, 0.4f);   
        glm::vec3 sunSunsetColor(1.0f, 0.3f, 0.05f); 
        float sun_t = std::max(0.0f, std::min(sunY / sunsetThreshold, 1.0f)); 
        glm::vec3 currentSunColor = glm::mix(sunSunsetColor, sunDayColor, sun_t);

        glm::vec3 dayBlue(0.53f, 0.81f, 0.92f); 
        glm::vec3 nightBlack(0.05f, 0.05f, 0.1f); 
        glm::vec3 sunsetOrange(1.0f, 0.5f, 0.3f); 
        glm::vec3 mendungGrey(0.4f, 0.45f, 0.5f); 

        glm::vec3 finalSkyColor;
        if (sunY >= sunsetThreshold) {
            finalSkyColor = dayBlue;
        } else if (sunY <= -sunsetThreshold) {
            finalSkyColor = nightBlack;
        } else {
            if (sunY < 0.0f) { 
                float t_night = (sunY + sunsetThreshold) / sunsetThreshold; 
                finalSkyColor = glm::mix(nightBlack, sunsetOrange, t_night);
            } else { 
                float t_day = sunY / sunsetThreshold; 
                finalSkyColor = glm::mix(sunsetOrange, dayBlue, t_day);
            }
        }

        if (cloudDarkness > 0.0f && sunY > -1.0f) { 
             finalSkyColor = glm::mix(finalSkyColor, mendungGrey, cloudDarkness * 0.7f); 
        }

        glClearColor(finalSkyColor.r, finalSkyColor.g, finalSkyColor.b, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glm::mat4 projection = glm::perspective(glm::radians(camera.Zoom), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);
        glm::mat4 view = camera.GetViewMatrix();

        ourShader.use();
        ourShader.setVec3("viewPos", camera.Position);
        ourShader.setMat4("projection", projection);
        ourShader.setMat4("view", view);

        ourShader.setVec3("sunColor", currentSunColor); 
        ourShader.setVec3("lightPos", currentSunPos); 
        ourShader.setVec3("skyColor", finalSkyColor); 

        ourShader.setFloat("cloudDarkness", 0.0f); 
        ourShader.setBool("isSun", false); 

        glm::mat4 modelPulau = glm::mat4(1.0f);
        modelPulau = glm::translate(modelPulau, glm::vec3(0.0f, -2.0f, 0.0f)); 
        ourShader.setMat4("model", modelPulau);
        pulau.Draw(ourShader);

        glm::mat4 modelAwan = glm::mat4(1.0f);
        modelAwan = glm::translate(modelAwan, glm::vec3(0.0f, -2.0f, 0.0f)); 
        float sudutAwan = sin(currentFrame * 0.3f) * 0.2f; 
        float tinggiAwan = sin(currentFrame * 0.8f) * 0.15f;
        modelAwan = glm::translate(modelAwan, glm::vec3(0.0f, 2.5f + tinggiAwan, 0.0f));
        modelAwan = glm::rotate(modelAwan, sudutAwan, glm::vec3(0.0f, 1.0f, 0.0f));

        ourShader.setFloat("cloudDarkness", cloudDarkness); 
        ourShader.setMat4("model", modelAwan);
        awan.Draw(ourShader);
        ourShader.setFloat("cloudDarkness", 0.0f); 

        ourShader.setBool("isSun", true); 
        glm::mat4 modelMatahari = glm::mat4(1.0f);
        modelMatahari = glm::translate(modelMatahari, currentSunPos); 
        modelMatahari = glm::scale(modelMatahari, glm::vec3(0.5f, 0.5f, 0.5f)); 
        ourShader.setMat4("model", modelMatahari);
        matahari.Draw(ourShader);

        particleShader.use();
        particleShader.setMat4("projection", projection);
        particleShader.setMat4("view", view);

        std::vector<float> particleData; 
        float batasBawah = -1.5f;
        float batasAtas = 2.5f + tinggiAwan;

        for(auto& p : particles) {
            float alpha = 0.0f;
            p.Position += p.Velocity * deltaTime;

            if (p.Type == 0) { // UAP AIR
                float fadeIn = std::clamp((p.Position.y - batasBawah) / 0.5f, 0.0f, 1.0f);
                float fadeOut = std::clamp((batasAtas - p.Position.y) / 0.8f, 0.0f, 1.0f);
                alpha = std::min(fadeIn, fadeOut) * evapGlobalAlpha;

                if(p.Position.y > batasAtas) { 
                    p.Position.y = batasBawah;
                    p.Position.x = pusatX + 0.5f + ((rand()%100)/50.0f - 1.0f) * radiusEvap;
                    p.Position.z = pusatZ + ((rand()%100)/50.0f - 1.0f) * radiusEvap;
                }
            }
            else if (p.Type == 1) { // HUJAN
                float fadeIn = std::clamp((batasAtas - p.Position.y) / 0.5f, 0.0f, 1.0f);
                float fadeOut = std::clamp((p.Position.y - batasBawah) / 1.0f, 0.0f, 1.0f);
                alpha = std::min(fadeIn, fadeOut) * hujanGlobalAlpha;

                if(p.Position.y < batasBawah) { 
                    p.Position.y = batasAtas; 
                    p.Position.x = pusatX + 1.0f + ((rand()%100)/50.0f - 1.0f) * radiusHujan; 
                    p.Position.z = pusatZ + ((rand()%100)/50.0f - 1.0f) * radiusHujan;
                }
            }

            if (alpha > 0.0f) {
                particleData.push_back(p.Position.x); particleData.push_back(p.Position.y); particleData.push_back(p.Position.z);
                particleData.push_back(p.Color.r); particleData.push_back(p.Color.g); particleData.push_back(p.Color.b);
                particleData.push_back(alpha);
            }
        }

        glBindVertexArray(particleVAO);
        glBindBuffer(GL_ARRAY_BUFFER, particleVBO);
        glBufferData(GL_ARRAY_BUFFER, particleData.size() * sizeof(float), particleData.data(), GL_DYNAMIC_DRAW);
        glDrawArrays(GL_POINTS, 0, particleData.size() / 7); 

        float starAlpha = std::max(0.0f, std::min((1.0f - sunY) / 4.0f, 1.0f)); 
        if (starAlpha > 0.0f) {
            glEnable(GL_BLEND); 
            starShader.use();
            starShader.setMat4("projection", projection);
            starShader.setMat4("view", view);
            starShader.setFloat("starAlpha", starAlpha); 

            glBindVertexArray(starVAO);
            glDrawArrays(GL_POINTS, 0, numBintang); 
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}

void processInput(GLFWwindow *window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) glfwSetWindowShouldClose(window, true);
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) camera.ProcessKeyboard(FORWARD, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) camera.ProcessKeyboard(BACKWARD, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) camera.ProcessKeyboard(LEFT, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) camera.ProcessKeyboard(RIGHT, deltaTime);
}
void framebuffer_size_callback(GLFWwindow* window, int width, int height) { glViewport(0, 0, width, height); }
void mouse_callback(GLFWwindow* window, double xposIn, double yposIn) {
    float xpos = static_cast<float>(xposIn); float ypos = static_cast<float>(yposIn);
    if (firstMouse) { lastX = xpos; lastY = ypos; firstMouse = false; }
    float xoffset = xpos - lastX; float yoffset = lastY - ypos; lastX = xpos; lastY = ypos;
    camera.ProcessMouseMovement(xoffset, yoffset);
}
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset) 
{ camera.ProcessMouseScroll(static_cast<float>(yoffset)); }