#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <vector>
#include "tools/Polygon.h"
#include "tools/Cube.h"
#include <learnopengl/shader_m.h>
#include <learnopengl/camera.h>
#include <learnopengl/model.h>
#include "stb_image.h"
#include "cmath"
#include "math.h"



using namespace std;
using namespace glm;

int SCR_WIDTH = 1280;
int SCR_HEIGHT = 720;

Camera camera(vec3(0.0f, 5.0f, 20.0f));
float lastX = SCR_WIDTH / 2.0f;
float lastY = SCR_HEIGHT / 2.0f;
bool firstMouse = true;

float deltaTime = 0.0f;
float lastFrame = 0.0f;


vec3 lightPos(0.0f, 0.0f, 0.0f);

bool blinn = false;

float speedMultiplier = 1.0f;

bool freezeMotion = false;


bool triggerSolar = false;
bool triggerLunar = false;



unsigned int earthOrbitVAO , earthOrbitVBO;
unsigned int moonOrbitVAO,  moonOrbitVBO;
unsigned int marsOrbitVAO , marsOrbitVBO;
unsigned int mercOrbitVAO , mercOrbitVBO;
unsigned int venOrbitVAO, venOrbitVBO;

int earthOrbitCount = 0;
int moonOrbitCount = 0;
int marsOrbitCount = 0;
int mercOrbitCount = 0;
int venOrbitCount = 0;



void processInput(GLFWwindow* window);
void mouse_callback(GLFWwindow* window, double xposIn, double yposIn);
void framebuffer_size_callback(GLFWwindow* window, int width, int height);

vector<GLuint> loadTextures(vector<string> paths, GLuint wrapOption = GL_REPEAT, GLuint filterOption = GL_LINEAR) {
	vector<GLuint> textures = {};

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrapOption);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrapOption);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filterOption);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filterOption);

	for (string path : paths)
	{
		unsigned int texture;
		glGenTextures(1, &texture);
		glBindTexture(GL_TEXTURE_2D, texture);
		int width, height, nrChannels;
		unsigned char* data = stbi_load(path.c_str(), &width, &height, &nrChannels, 0);


		if (data)
		{
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
			glGenerateMipmap(GL_TEXTURE_2D);
		}
		else
			std::cout << "Failed to load texture" << std::endl;
		stbi_image_free(data);

		textures.push_back(texture);
	}

	return textures;
}

int main()
{
	glfwInit();
	GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Lecture 5", NULL, NULL);
	glfwMakeContextCurrent(window);
	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
	glfwSetCursorPosCallback(window, mouse_callback);
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

	gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);

	Shader allShader("./shaders/vs/L5.vs", "./shaders/fs/L5-Model.fs");
	Shader lightSourceShader("./shaders/vs/LightSource.vs", "./shaders/fs/LightSource.fs");

	glEnable(GL_DEPTH_TEST);

	stbi_set_flip_vertically_on_load(true);

	vector<string> texturePaths = {};
	texturePaths.push_back("./textures/sun.jpg");
	texturePaths.push_back("./textures/earth.jpg");
	texturePaths.push_back("./textures/moon.jpg");
	texturePaths.push_back("./textures/mars.jpg");
	texturePaths.push_back("./textures/mercury.jpg");
	texturePaths.push_back("./textures/venus.jpg");
	vector<GLuint> textures = loadTextures(texturePaths);

	Model plainBall("./models/ball.glb");
	Model coolBall("./models/alrihla.glb");

	{
		vector<vec3> earthOrbit;
		int segments = 100;

		for (int i = 0; i < segments; i++)
		{
			float angle = 2.0f * 3.14f * i / segments;
			float x = cos(angle) *11.0f;
			float z = sin(angle) * 9.0f;
			earthOrbit.push_back(vec3(x,0.0f, z));
		}

		earthOrbitCount = earthOrbit.size();

		glGenVertexArrays(1, &earthOrbitVAO);
		glGenBuffers(1, &earthOrbitVBO);

		glBindVertexArray(earthOrbitVAO);
		glBindBuffer(GL_ARRAY_BUFFER, earthOrbitVBO);
		glBufferData(GL_ARRAY_BUFFER,
			earthOrbitCount * sizeof(vec3),
			&earthOrbit[0],
			GL_STATIC_DRAW);

		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(vec3), (void*)0);
		glEnableVertexAttribArray(0);
	}

	{
		vector<vec3> venOrbit ;
		int segments = 200 ;

		for (int i = 0; i < segments; i++)
		{
			float angle = 2.0f * 3.14f * i / segments ;
			float x = cos(angle) * 22.0f ;
			float z = sin(angle) * 20.0f ;
			venOrbit.push_back(vec3(x, 0.0f, z)) ;
		}

		venOrbitCount = venOrbit.size();

		glGenVertexArrays(1, &venOrbitVAO);
		glGenBuffers(1, &venOrbitVBO);

		glBindVertexArray(venOrbitVAO);
		glBindBuffer(GL_ARRAY_BUFFER, venOrbitVBO);
		glBufferData(GL_ARRAY_BUFFER,
			venOrbitCount * sizeof(vec3),
			&venOrbit[0],
			GL_STATIC_DRAW);

		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(vec3), (void*)0);
		glEnableVertexAttribArray(0);
	}

	{
		vector<vec3> mercOrbit;
		int segments = 100;

		for (int i = 0; i < segments ; i++)
		{
			float angle = 2.0f * 3.14f * i  / segments ;
			float x = cos(angle) * 8.0f ;
			float z = sin(angle) * 6.0f;
			mercOrbit.push_back(vec3(x, 0.0f, z));
		}

		mercOrbitCount = mercOrbit.size() ;

		glGenVertexArrays(1, &mercOrbitVAO);
		glGenBuffers(1, &mercOrbitVBO);

		glBindVertexArray(mercOrbitVAO);
		glBindBuffer(GL_ARRAY_BUFFER, mercOrbitVBO);
		glBufferData(GL_ARRAY_BUFFER,
			mercOrbitCount * sizeof(vec3),
			&mercOrbit[0],
			GL_STATIC_DRAW);

		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(vec3), (void*)0);
		glEnableVertexAttribArray(0);
	}

	{
		vector<vec3> moonOrbit;
		int segments = 80;

		for (int i = 0 ; i < segments ; i++)
		{
			float angle = 2.0f * 3.14f * i / segments ;
			float x = cos(angle)  * 1.0f ;
			float z = sin(angle) * 1.0f ;
			moonOrbit.push_back(vec3(x, 0.0f, z)) ;
		}

		moonOrbitCount = moonOrbit.size();

		glGenVertexArrays(1, &moonOrbitVAO);
		glGenBuffers(1, &moonOrbitVBO);

		glBindVertexArray(moonOrbitVAO);
		glBindBuffer(GL_ARRAY_BUFFER, moonOrbitVBO);
		glBufferData(GL_ARRAY_BUFFER,
			moonOrbitCount * sizeof(vec3),
			&moonOrbit[0],
			GL_STATIC_DRAW);

		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(vec3), (void*)0);
		glEnableVertexAttribArray(0);
	}

	{
		vector<vec3> marsOrbit;
		int segments = 150 ;

		for (int i = 0; i < segments; i++)
		{
			float angle = 2.0f * 3.14f *  i / segments ;
			float x = cos(angle) * 19.0f;
			float z = sin(angle) * 17.0f;
			marsOrbit.push_back(vec3(x , 0.0f ,  z));
		}

		marsOrbitCount = marsOrbit.size();

		glGenVertexArrays(1, &marsOrbitVAO);
		glGenBuffers(1, &marsOrbitVBO);

		glBindVertexArray(marsOrbitVAO);
		glBindBuffer(GL_ARRAY_BUFFER, marsOrbitVBO);
		glBufferData(GL_ARRAY_BUFFER,
			marsOrbitCount * sizeof(vec3),
			&marsOrbit[0],
			GL_STATIC_DRAW);

		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(vec3), (void*)0);
		glEnableVertexAttribArray(0);
	}

	bool BPressed = false ;

	while (!glfwWindowShouldClose(window))
	{




		allShader.use();

		if (glfwGetKey(window, GLFW_KEY_B) == GLFW_PRESS) {
			if (!BPressed) {
				allShader.setBool("blinn", !blinn);
				blinn = !blinn;
				cout << blinn << endl;
			}
			BPressed = true;
		}
		if (glfwGetKey(window, GLFW_KEY_B) == GLFW_RELEASE) {
			BPressed = false;
		}

		float currentFrame = static_cast<float>(glfwGetTime());
		deltaTime = currentFrame - lastFrame;
		lastFrame = currentFrame;

		static float frozenTime = 0.0f;

		float rawTime = (float)glfwGetTime() ;

		float time;
		if (freezeMotion)
			time = frozenTime;
		else
			 time = rawTime  * speedMultiplier ;



		//float time = (float)glfwGetTime();

		processInput(window);

		glClearColor(0.12f, 0.12f, 0.12f, 1.0f);
		//glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		mat4 projection = mat4(1.0f);
		projection = perspective(radians(45.0f), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);
		allShader.setMat4("projection", projection);

		mat4 view = mat4(1.0f);
		view = view = camera.GetViewMatrix();
		allShader.setMat4("view", view);

		mat4 trans = mat4(1.0f);
		trans = rotate(trans, time, vec3(1.0f, 0.0f, 1.0f)) ;
		 
		


		allShader.setVec3("lightPos", lightPos);
		allShader.setVec3("viewPos", camera.Position);
		allShader.setVec3("objectColor", vec3(1.0f, 1.0f, 1.0f)) ;
		allShader.setMat4("model", mat4(1.0f));

		float earthX = cos(time * 0.5f) * 11.0f;
		float earthZ = sin(time * 0.5f) * 9.0f;

		vec3 earthPos(earthX, 0.0f, earthZ);

		float moonX = cos(time * 1.5f) * 1.0f ;
		float moonZ = sin(time * 1.5f) * 1.0f;

		vec3 moonPos = earthPos + vec3(moonX, 0.0f, moonZ);


	


		



		mat4 sunModel = mat4(1.0f);
		sunModel = translate(sunModel, vec3(0.0f, 0.0f, 0.0f))  ;
		sunModel = scale(sunModel, vec3(2.5f)); 
		allShader.setMat4("model", sunModel);
		glBindTexture(GL_TEXTURE_2D, textures[0]); 
		allShader.setFloat("aaa", 1.0f);
		plainBall.Draw(allShader);







		vec3 er2su = normalize(lightPos - earthPos);
		vec3 er2mo = normalize(moonPos - earthPos) ;

		float alignment = dot(er2su, er2mo);

		float eclipseFactor = 1.0f;
		float eclipseFactor1 = 0.0f;
		float eclipseFactor2 = 0.0f;

		
		if (alignment > 0.95f) {
			float eclipseFactor1 = 1.0f - (alignment - 0.95f) / 0.05f;
		}

	
		else if (alignment < -0.95f) {
			eclipseFactor = 1.0f - ((-alignment - 0.95f) / 0.05f);
		}
		else {
			allShader.setFloat("aaa", 1.0f); 
		}

		mat4 earthModel = mat4(1.0f);
		earthModel = translate(earthModel, earthPos);
		earthModel = rotate(earthModel, time * 0.5f, vec3(0, 1, 0));
		earthModel = scale(earthModel, vec3(0.6f));
		allShader.setMat4("model", earthModel);
		glBindTexture(GL_TEXTURE_2D, textures[1]); 
		if (alignment > 0.95f) {
			allShader.setFloat("aaa", eclipseFactor1);
			}
		else {	
			allShader.setFloat("aaa", 1.0f);
		}
		plainBall.Draw(allShader);


		mat4 moonModel = mat4(1.0f);
		moonModel = translate(moonModel, moonPos);
		moonModel = rotate(moonModel, time, vec3(0, 1, 0));
		moonModel = scale(moonModel, vec3(0.25f));
		allShader.setMat4("model", moonModel);
		glBindTexture(GL_TEXTURE_2D, textures[2]); 
		if (alignment < -0.95f) {
			allShader.setFloat("aaa", eclipseFactor2);
		}
		else {
			allShader.setFloat("aaa", 1.0f); 
		}
		plainBall.Draw(allShader);





		float marsX = cos(time * 0.4f) * 19.0f ;
		float marsZ = sin(time * 0.4f) * 17.0f;

		vec3 marsPos(marsX, 0.0f, marsZ);

		mat4 marsModel = mat4(1.0f);
		marsModel = translate(marsModel, marsPos);
		marsModel = rotate(marsModel, time * 0.5f, vec3(0, 1, 0));
		marsModel = scale(marsModel, vec3(0.4f));
		allShader.setMat4("model", marsModel);
		glBindTexture(GL_TEXTURE_2D, textures[3]) ;
		allShader.setFloat("aaa", 1.0f);
		plainBall.Draw(allShader);

		float venX = cos( time * 0.3f) * 22.0f;
		float venZ = sin(time * 0.3f) * 20.0f;

		vec3 venPos(venX, 0.0f, venZ);

		mat4 venModel = mat4(1.0f);
		venModel = translate(venModel, venPos);
		venModel = rotate(venModel, time * 0.5f, vec3(0 ,1 , 0));
		venModel = scale(venModel, vec3(0.7f));
		allShader.setMat4("model", venModel);
		glBindTexture(GL_TEXTURE_2D, textures[5]);
		allShader.setFloat("aaa", 1.0f);
		plainBall.Draw(allShader);

		float mercX = cos(-time * 0.6f) * 8.0f ;
		float mercZ = sin(-time * 0.6f) * 6.0f;

		vec3 mercPos(mercX, 0.0f, mercZ);

		mat4 mercModel = mat4(1.0f);
		mercModel = translate(mercModel, mercPos);
		mercModel = rotate(mercModel, time * 0.5f, vec3(0, 1, 0));
		mercModel = scale(mercModel, vec3(0.25f));
		allShader.setMat4("model", mercModel);
		glBindTexture(GL_TEXTURE_2D, textures[4]);
		allShader.setFloat("aaa", 1.0f);
		plainBall.Draw(allShader);

		allShader.use();
		allShader.setMat4("model", mat4(1.0f));
		allShader.setVec3("objectColor", vec3(1.0f));
		allShader.setFloat("lightFactor", 1.0f);




		glLineWidth(2.5f);
		glBindVertexArray(earthOrbitVAO);
		glDrawArrays(GL_LINE_LOOP, 0, earthOrbitCount);

		mat4 moonOrbitModel = mat4(1.0f);
		moonOrbitModel = translate(moonOrbitModel, earthPos);

		allShader.setMat4("model", moonOrbitModel);
		glLineWidth(2.0f);
		glBindVertexArray(moonOrbitVAO);
		glDrawArrays(GL_LINE_LOOP, 0, moonOrbitCount);

		allShader.use();
		allShader.setMat4("model", mat4(1.0f));
		allShader.setVec3("objectColor", vec3(1.0f));
		allShader.setFloat("lightFactor", 1.0f);

		glLineWidth(2.5f);
		glBindVertexArray(marsOrbitVAO);
		glDrawArrays(GL_LINE_LOOP, 0, marsOrbitCount);



		allShader.use();
		allShader.setMat4("model", mat4(1.0f));
		allShader.setVec3("objectColor", vec3(1.0f));
		allShader.setFloat("lightFactor", 1.0f);

		glLineWidth(2.5f);
		glBindVertexArray(mercOrbitVAO);
		glDrawArrays(GL_LINE_LOOP, 0, mercOrbitCount);

		allShader.use();
		allShader.setMat4("model", mat4(1.0f));
		allShader.setVec3("objectColor", vec3(1.0f));
		allShader.setFloat("lightFactor", 1.0f);

		glLineWidth(2.5f);
		glBindVertexArray(venOrbitVAO);
		glDrawArrays(GL_LINE_LOOP, 0, venOrbitCount);



		
		if (glfwGetKey(window, GLFW_KEY_G) == GLFW_PRESS) {
			triggerSolar = true;
			speedMultiplier = 5.0f ; 
		}

		if (glfwGetKey(window, GLFW_KEY_H) == GLFW_PRESS) {
			triggerLunar  = true;
			speedMultiplier = 5.0f ; 
		}

		
		if (glfwGetKey(window, GLFW_KEY_J) == GLFW_PRESS) {
			triggerSolar= false ;
			triggerLunar = false;
			freezeMotion =false;
			speedMultiplier = 1.0f;
		}

		if (triggerSolar && alignment > 0.95f) {
			freezeMotion = true;
			frozenTime = time;
			triggerSolar = false; 
		}

		if (triggerLunar && alignment < -0.95f) {
			freezeMotion = true;
			frozenTime = time;
			triggerLunar = false; 
		}

		lightSourceShader.use();
		lightSourceShader.setMat4("projection", projection);
		lightSourceShader.setMat4("view", view);

	

		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	glfwTerminate();
	return 0;
}

void processInput(GLFWwindow* window)
{
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
		glfwSetWindowShouldClose(window, true);
	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
		camera.ProcessKeyboard(FORWARD, deltaTime);
	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
		camera.ProcessKeyboard(BACKWARD, deltaTime);
	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
		camera.ProcessKeyboard(LEFT, deltaTime);
	if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
		camera.ProcessKeyboard(RIGHT, deltaTime);
}

void mouse_callback(GLFWwindow* window, double xposIn, double yposIn)
{
	float xpos = static_cast<float>(xposIn);
	float ypos = static_cast<float>(yposIn);

	if (firstMouse)
	{
		lastX = xpos;
		lastY = ypos;
		firstMouse = false;
	}

	float xoffset = xpos - lastX;
	float yoffset = lastY - ypos; // reversed since y-coordinates go from bottom to top

	lastX = xpos;
	lastY = ypos;

	camera.ProcessMouseMovement(xoffset, yoffset);
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
	glViewport(0, 0, width, height);
}
