#include <iostream>
#include <cmath>

// GLEW
#include <GL/glew.h>

// GLFW
#include <GLFW/glfw3.h>

// Other Libs
#include "stb_image.h"

// GLM Mathematics
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

//Load Models
#include "SOIL2/SOIL2.h"


// Other includes
#include "Shader.h"
#include "Camera.h"
#include "Model.h"


// Function prototypes
void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mode);
void MouseCallback(GLFWwindow* window, double xPos, double yPos);
void DoMovement();
void Animation();

// Window dimensions
const GLuint WIDTH = 800, HEIGHT = 600;
int SCREEN_WIDTH, SCREEN_HEIGHT;

// Camera
Camera camera(glm::vec3(0.0f, 0.0f, 3.0f));
GLfloat lastX = WIDTH / 2.0;
GLfloat lastY = HEIGHT / 2.0;
bool keys[1024];
bool firstMouse = true;
// Light attributes
glm::vec3 lightPos(0.0f, 0.0f, 0.0f);
bool active;

// Positions of the point lights
glm::vec3 pointLightPositions[] = {
	glm::vec3(0.0f, 2.0f, 0.0f),
	glm::vec3(0.0f, 2.5f, 0.5f), // <--- NUEVA POSICIÓN: Justo frente a la puerta principal y un poco arriba
	glm::vec3(0.0f, 0.0f, 0.0f),
	glm::vec3(0.0f, 0.0f, 0.0f)
};
// posicion de los arboles
glm::vec2 Arboles[] = {

	glm::vec2(1.0f, 1.0f),
	glm::vec2(-1.2f, 0.8f),
	glm::vec2(0.5f, -1.5f),
	glm::vec2(-0.8f, -1.2f),
	glm::vec2(1.5f, -0.5)
};

float vertices[] = {
	 -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
		0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
		0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
		0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
	   -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
	   -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,

	   -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
		0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
		0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
		0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
	   -0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
	   -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,

	   -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
	   -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
	   -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
	   -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
	   -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
	   -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,

		0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
		0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
		0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
		0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
		0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
		0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,

	   -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
		0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
		0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
		0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
	   -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
	   -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,

	   -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
		0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
		0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
		0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
	   -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
	   -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f
};

float puertaVertices[] = {
	// Posiciones          // Normales         // UVs
	// Cara Trasera
	-0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f, 0.0f,
	 0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 0.0f,
	 0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 1.0f,
	 0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  1.0f, 1.0f,
	-0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f, 1.0f,
	-0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.0f, 0.0f,
	// Cara Frontal (Aquí va a lucir tu textura principal)
	-0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.0f, 0.0f,
	 0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  1.0f, 0.0f,
	 0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  1.0f, 1.0f,
	 0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  1.0f, 1.0f,
	-0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.0f, 1.0f,
	-0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.0f, 0.0f,
	// Izquierda
	-0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  1.0f, 0.0f,
	-0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  1.0f, 1.0f,
	-0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
	-0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
	-0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  0.0f, 0.0f,
	-0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  1.0f, 0.0f,
	// Derecha
	 0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  1.0f, 0.0f,
	 0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
	 0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  1.0f, 1.0f,
	 0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.0f, 1.0f,
	 0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  1.0f, 0.0f,
	 0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.0f, 0.0f,
	 // Abajo
	 -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.0f, 1.0f,
	  0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  1.0f, 1.0f,
	  0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  1.0f, 0.0f,
	  0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  1.0f, 0.0f,
	 -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  0.0f, 0.0f,
	 -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.0f, 1.0f,
	 // Arriba
	 -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.0f, 1.0f,
	  0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  1.0f, 0.0f,
	  0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  1.0f, 1.0f,
	  0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  1.0f, 0.0f,
	 -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.0f, 1.0f,
	 -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.0f, 0.0f
};

glm::vec3 Light1 = glm::vec3(0);
//Anim
float pastoScale = 3.0f;
float offset = pastoScale * 2.5f;


// --- VARIABLES DE LINK---
float linkX = 0.0f;
float linkY = 0.0f;  // Le bajé a 0.0f para que no flote a 2 metros de altura
float linkZ = 0.0f;
float linkRot = 0.0f;

#define MAX_FRAMES 9
int i_max_steps = 190;
int i_curr_steps = 0;
typedef struct _frame {


	float incX;
	float incY;
	float incZ;


}FRAME;

FRAME KeyFrame[MAX_FRAMES];
int FrameIndex = 0;			//introducir datos
bool play = false;
int playIndex = 0;


//VARIABLES DE ANIMACION
float rotskull = 0.0f;
bool animBrazo = false;  
float tiempoAnim = 0.0f;
// Variables para la animación de la Rupia
float movRupia = 0.0f;       // Desplazamiento en Y
bool animRupia = false;      

// Deltatime
GLfloat deltaTime = 0.0f;	// Time between current frame and last frame
GLfloat lastFrame = 0.0f; 	// Time of last frame

int main()
{
	// Init GLFW
	glfwInit();
	// Set all the required options for GLFW
	/*glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
	glfwWindowHint(GLFW_RESIZABLE, GL_FALSE);*/

	// Create a GLFWwindow object that we can use for GLFW's functions
	GLFWwindow* window = glfwCreateWindow(WIDTH, HEIGHT, "Animacion maquina de estados", nullptr, nullptr);

	if (nullptr == window)
	{
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();

		return EXIT_FAILURE;
	}

	glfwMakeContextCurrent(window);
	glfwGetFramebufferSize(window, &SCREEN_WIDTH, &SCREEN_HEIGHT);

	// Set the required callback functions
	glfwSetKeyCallback(window, KeyCallback);
	glfwSetCursorPosCallback(window, MouseCallback);

	// GLFW Options
	//glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

	// Set this to true so GLEW knows to use a modern approach to retrieving function pointers and extensions
	glewExperimental = GL_TRUE;
	// Initialize GLEW to setup the OpenGL Function pointers
	if (GLEW_OK != glewInit())
	{
		std::cout << "Failed to initialize GLEW" << std::endl;
		return EXIT_FAILURE;
	}
	// Define the viewport dimensions
	glViewport(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
	// Posición y rotación de Link en el mundo

	bool caminando = false;
	float tiempoCamina = 0.0f;

	Shader lightingShader("Shader/lighting.vs", "Shader/lighting.frag");
	Shader lampShader("Shader/lamp.vs", "Shader/lamp.frag");
	Shader rockShader("Shader/lighting.vs", "Shader/rock.frag");
	Shader cieloShader("Shader/cielo.vs", "Shader/cielo.frag");
	Shader lagoShader("Shaders/lago.vs", "Shaders/lago.frag");

	//models

	Model Piso((char*)"Models/piso.obj");
	Model pasto((char*)"Models/pasto.obj");
	Model arbol((char*)"Models/arbol.obj");
	Model lago((char*)"Models/lago.obj");
	Model muro((char*)"Models/muro.obj");
	Model puerta((char*)"Models/puerta.obj");
	Model arbusto((char*)"Models/arbusto.obj");
	Model valla((char*)"Models/valla.obj");
	Model link_completo((char*)"Models/link_completo.obj");
	Model Rosa((char*)"Models/flor_rosa.obj");
	Model Hongo((char*)"Models/hongo.obj");
	Model Entrada((char*)"Models/DungeonEnter.obj");
	Model Pilar((char*)"Models/Pilar.obj");
	Model Skull_cuerpo((char*)"Models/skull_cuerpo.obj");
	Model Skull_mano((char*)"Models/skull_mano.obj");
	Model Rupia((char*)"Models/rupia.obj");

	// First, set the container's VAO (and VBO)
	GLuint VBO, VAO, EBO;
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);


	glBindVertexArray(VAO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);


	// Position attribute
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), (GLvoid*)0);
	glEnableVertexAttribArray(0);
	// normal attribute
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

	// Set texture units
	lightingShader.Use();
	glUniform1i(glGetUniformLocation(lightingShader.Program, "Material.difuse"), 0);
	glUniform1i(glGetUniformLocation(lightingShader.Program, "Material.specular"), 1);


	glm::mat4 projection = glm::perspective(camera.GetZoom(), (GLfloat)SCREEN_WIDTH / (GLfloat)SCREEN_HEIGHT, 0.1f, 100.0f);

	// --- CONFIGURACIÓN DE LA PUERTA CON TEXTURA ---
	GLuint puertaVAO, puertaVBO;
	glGenVertexArrays(1, &puertaVAO);
	glGenBuffers(1, &puertaVBO);

	glBindVertexArray(puertaVAO);
	glBindBuffer(GL_ARRAY_BUFFER, puertaVBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(puertaVertices), puertaVertices, GL_STATIC_DRAW);

	// Atributo Posición (3 floats, salto de 8)
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(GLfloat), (GLvoid*)0);
	glEnableVertexAttribArray(0);
	// Atributo Normal (3 floats, empieza en posición 3)
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(GLfloat), (GLvoid*)(3 * sizeof(GLfloat)));
	glEnableVertexAttribArray(1);
	// Atributo UV (2 floats, empieza en posición 6)
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(GLfloat), (GLvoid*)(6 * sizeof(GLfloat)));
	glEnableVertexAttribArray(2);
	glBindVertexArray(0);

	// Cargar la Textura
	GLuint texPuerta;
	glGenTextures(1, &texPuerta);
	glBindTexture(GL_TEXTURE_2D, texPuerta);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	int width, height;
	// Ajusta la ruta a donde guardaste la imagen generada
	unsigned char* image = SOIL_load_image("images/puerta_castillo.png", &width, &height, 0, SOIL_LOAD_RGB);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, image);
	glGenerateMipmap(GL_TEXTURE_2D);
	SOIL_free_image_data(image);
	glBindTexture(GL_TEXTURE_2D, 0);

	stbi_set_flip_vertically_on_load(true);

	GLuint texCaminoPasto;
	glGenTextures(1, &texCaminoPasto);
	glBindTexture(GL_TEXTURE_2D, texCaminoPasto);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	int widthP, heightP, nrChannels;
	unsigned char* dataPasto = stbi_load("images/Camino_pasto.png", &widthP, &heightP, &nrChannels, 0);
	if (dataPasto) {
		// REEMPLAZA glTexImage2D con estas dos líneas:
		GLenum format = (nrChannels == 4) ? GL_RGBA : GL_RGB;
		glTexImage2D(GL_TEXTURE_2D, 0, format, widthP, heightP, 0, format, GL_UNSIGNED_BYTE, dataPasto);
		glGenerateMipmap(GL_TEXTURE_2D);
	}
	else {
		std::cout << "ERROR stb: " << stbi_failure_reason() << std::endl;
	}
	stbi_image_free(dataPasto);
	glBindTexture(GL_TEXTURE_2D, 0);

	GLuint texOjoPiso;
	glGenTextures(1, &texOjoPiso);
	glBindTexture(GL_TEXTURE_2D, texOjoPiso);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	int widthO, heightO, nrChannelsO;
	unsigned char* dataOjo = stbi_load("images/ojo_piso.png", &widthO, &heightO, &nrChannelsO, 0);
	if (dataOjo) {
		GLenum formatO = (nrChannelsO == 4) ? GL_RGBA : GL_RGB;
		glTexImage2D(GL_TEXTURE_2D, 0, formatO, widthO, heightO, 0, formatO, GL_UNSIGNED_BYTE, dataOjo);
		glGenerateMipmap(GL_TEXTURE_2D);
	}
	else {
		std::cout << "ERROR stb ojo_piso: " << stbi_failure_reason() << std::endl;
	}
	stbi_image_free(dataOjo);
	glBindTexture(GL_TEXTURE_2D, 0);

	// Game loop
	while (!glfwWindowShouldClose(window))
	{

		// Calculate deltatime of current frame
		GLfloat currentFrame = glfwGetTime();
		deltaTime = currentFrame - lastFrame;
		lastFrame = currentFrame;

		// Check if any events have been activiated (key pressed, mouse moved etc.) and call corresponding response functions
		glfwPollEvents();
		DoMovement();
		Animation();

		// Clear the colorbuffer
		glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		// OpenGL options
		glEnable(GL_DEPTH_TEST);


		glm::mat4 modelTemp = glm::mat4(1.0f); //Temp



		// Use cooresponding shader when setting uniforms/drawing objects
		lightingShader.Use();

		glUniform1i(glGetUniformLocation(lightingShader.Program, "diffuse"), 0);
		//glUniform1i(glGetUniformLocation(lightingShader.Program, "specular"),1);

		GLint viewPosLoc = glGetUniformLocation(lightingShader.Program, "viewPos");
		glUniform3f(viewPosLoc, camera.GetPosition().x, camera.GetPosition().y, camera.GetPosition().z);


		// --- 1. LUZ DIRECCIONAL (El "Sol" o "Luna" general) ---
		glUniform3f(glGetUniformLocation(lightingShader.Program, "dirLight.direction"), -0.5f, -1.0f, -0.3f);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "dirLight.ambient"), 0.45f, 0.45f, 0.45f);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "dirLight.diffuse"), 0.95f, 0.95f, 0.97f);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "dirLight.specular"), 0.4f, 0.4f, 0.4f);


		// --- 2. PUNTO DE LUZ 1 (Luz que cambia de colores con el tiempo) ---
		glm::vec3 lightColor;
		lightColor.x = abs(sin(glfwGetTime() * Light1.x));
		lightColor.y = abs(sin(glfwGetTime() * Light1.y));
		lightColor.z = sin(glfwGetTime() * Light1.z);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[0].position"), pointLightPositions[0].x, pointLightPositions[0].y, pointLightPositions[0].z);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[0].ambient"), lightColor.x, lightColor.y, lightColor.z);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[0].diffuse"), lightColor.x, lightColor.y, lightColor.z);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[0].specular"), 1.0f, 0.2f, 0.2f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[0].constant"), 1.0f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[0].linear"), 0.045f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[0].quadratic"), 0.075f);

		// --- 3. PUNTO DE LUZ 2 (Entrada del Castillo - Luz Cálida / Dorada) ---
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[1].position"), pointLightPositions[1].x, pointLightPositions[1].y, pointLightPositions[1].z);

		// Base cálida
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[1].ambient"), 0.20f, 0.15f, 0.08f);

		// Luz principal: Fuerte en rojo y verde (crean amarillo/dorado), muy poco azul
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[1].diffuse"), 0.95f, 0.75f, 0.45f);

		// Reflejo dorado
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[1].specular"), 0.95f, 0.80f, 0.60f);

		// Atenuación 
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[1].constant"), 1.0f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[1].linear"), 0.09f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[1].quadratic"), 0.032f);

		// --- 4. PUNTO DE LUZ 3 y 4 (APAGADAS - NECESARIAS PARA EVITAR BUGS EN EL SHADER) ---
		// Luz 3
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[2].position"), pointLightPositions[2].x, pointLightPositions[2].y, pointLightPositions[2].z);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[2].ambient"), 0.0f, 0.0f, 0.0f);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[2].diffuse"), 0.0f, 0.0f, 0.0f);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[2].specular"), 0.0f, 0.0f, 0.0f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[2].constant"), 1.0f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[2].linear"), 0.0f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[2].quadratic"), 0.0f);
		// Luz 4
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[3].position"), pointLightPositions[3].x, pointLightPositions[3].y, pointLightPositions[3].z);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[3].ambient"), 0.0f, 0.0f, 0.0f);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[3].diffuse"), 0.0f, 0.0f, 0.0f);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "pointLights[3].specular"), 0.0f, 0.0f, 0.0f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[3].constant"), 1.0f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[3].linear"), 0.0f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "pointLights[3].quadratic"), 0.0f);


		// --- 5. SPOTLIGHT (Linterna de la cámara) ---
		glUniform3f(glGetUniformLocation(lightingShader.Program, "spotLight.position"), camera.GetPosition().x, camera.GetPosition().y, camera.GetPosition().z);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "spotLight.direction"), camera.GetFront().x, camera.GetFront().y, camera.GetFront().z);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "spotLight.ambient"), 0.2f, 0.2f, 0.8f);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "spotLight.diffuse"), 0.2f, 0.2f, 0.8f);
		glUniform3f(glGetUniformLocation(lightingShader.Program, "spotLight.specular"), 0.0f, 0.0f, 0.0f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "spotLight.constant"), 1.0f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "spotLight.linear"), 0.3f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "spotLight.quadratic"), 0.7f);
		glUniform1f(glGetUniformLocation(lightingShader.Program, "spotLight.cutOff"), glm::cos(glm::radians(12.0f)));
		glUniform1f(glGetUniformLocation(lightingShader.Program, "spotLight.outerCutOff"), glm::cos(glm::radians(18.0f)));

		// Create camera transformations
		glm::mat4 view;
		view = camera.GetViewMatrix();

		// Get the uniform locations
		GLint modelLoc = glGetUniformLocation(lightingShader.Program, "model");
		GLint viewLoc = glGetUniformLocation(lightingShader.Program, "view");
		GLint projLoc = glGetUniformLocation(lightingShader.Program, "projection");

		// Pass the matrices to the shader
		glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
		glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));


		glm::mat4 model(1);

		// Preparamos el shader para los modelos
		lightingShader.Use();
		
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(linkX, linkY, linkZ));
		model = glm::rotate(model, glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f));
		model = glm::rotate(model, glm::radians(linkRot), glm::vec3(0.0f, 1.0f, 0.0f));
		model = glm::scale(model, glm::vec3(0.4f, 0.4f, 0.4f)); // ← agrega esto
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		link_completo.Draw(lightingShader);
		
		glUniform1f(glGetUniformLocation(lightingShader.Program, "material.shininess"), 2.0f);
		////pasto
		view = camera.GetViewMatrix();
		glUniform1i(glGetUniformLocation(lightingShader.Program, "transparency"), 0);

		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(0.0f, 0.35f, 3.3f));
		model = glm::scale(model, glm::vec3(7.5f, 1.0f, 6.0f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		pasto.Draw(lightingShader);

		// ==========================================
		// ÁRBOL
		// ==========================================
		lightingShader.Use();
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(4.0f, 0.0f, 2.5f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		glUniform1i(glGetUniformLocation(lightingShader.Program, "ignorarNegro"), 1);
		arbol.Draw(lightingShader);
		glUniform1i(glGetUniformLocation(lightingShader.Program, "ignorarNegro"), 0);
		glDisable(GL_BLEND);

		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(-4.0f, 0.0f, 2.5f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		glUniform1i(glGetUniformLocation(lightingShader.Program, "ignorarNegro"), 1);
		arbol.Draw(lightingShader);
		glUniform1i(glGetUniformLocation(lightingShader.Program, "ignorarNegro"), 0);
		glDisable(GL_BLEND);

		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(-13.0f, 0.0f, -6.0f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		glUniform1i(glGetUniformLocation(lightingShader.Program, "ignorarNegro"), 1);
		arbol.Draw(lightingShader);
		glUniform1i(glGetUniformLocation(lightingShader.Program, "ignorarNegro"), 0);
		glDisable(GL_BLEND);

		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(13.0f, 0.0f, -6.0f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		glUniform1i(glGetUniformLocation(lightingShader.Program, "ignorarNegro"), 1);
		arbol.Draw(lightingShader);
		glUniform1i(glGetUniformLocation(lightingShader.Program, "ignorarNegro"), 0);
		glDisable(GL_BLEND);

		//rosas
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(2.0f, 0.0f, 1.35f));
		model = glm::scale(model, glm::vec3(0.14f, 0.1f, 0.14f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		Rosa.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(2.0f, 0.0f, 2.0f));
		model = glm::scale(model, glm::vec3(0.14f, 0.1f, 0.14f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		Rosa.Draw(lightingShader);

		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(-1.85f, 0.0f, 2.0f));
		model = glm::scale(model, glm::vec3(0.14f, 0.1f, 0.14f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		Rosa.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(-1.85f, 0.0f, 2.6f));
		model = glm::scale(model, glm::vec3(0.14f, 0.1f, 0.14f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		Rosa.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(-1.86f, 0.0f, 3.2f));
		model = glm::scale(model, glm::vec3(0.14f, 0.1f, 0.14f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		Rosa.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(-1.85f, 0.0f, 3.8f));
		model = glm::scale(model, glm::vec3(0.14f, 0.1f, 0.14f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		Rosa.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(-1.85f, 0.0f, 5.0f));
		model = glm::scale(model, glm::vec3(0.14f, 0.1f, 0.14f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		Rosa.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(-1.85f, 0.0f, 5.6f));
		model = glm::scale(model, glm::vec3(0.14f, 0.1f, 0.14f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		Rosa.Draw(lightingShader);

		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(3.4f, 0.0f, 3.8f));
		model = glm::scale(model, glm::vec3(0.14f, 0.1f, 0.14f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		Rosa.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(3.4f, 0.0f, 4.4f));
		model = glm::scale(model, glm::vec3(0.14f, 0.1f, 0.14f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		Rosa.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(3.4f, 0.0f, 5.0f));
		model = glm::scale(model, glm::vec3(0.14f, 0.1f, 0.14f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		Rosa.Draw(lightingShader);

		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(4.5f, 0.0f, 3.8f));
		model = glm::scale(model, glm::vec3(0.14f, 0.1f, 0.14f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		Rosa.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(4.5f, 0.0f, 4.4f));
		model = glm::scale(model, glm::vec3(0.14f, 0.1f, 0.14f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		Rosa.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(4.5f, 0.0f, 5.0f));
		model = glm::scale(model, glm::vec3(0.14f, 0.1f, 0.14f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		Rosa.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(2.0f, 0.0f, 6.75f));
		model = glm::scale(model, glm::vec3(0.14f, 0.1f, 0.14f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		Rosa.Draw(lightingShader);


		//Pilares
		glUniform1f(glGetUniformLocation(lightingShader.Program, "material.shininess"), 16.0f);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(-3.8f, 0.0f, -0.8f));
		model = glm::scale(model, glm::vec3(0.34f, 0.34f, 0.34f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		Pilar.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(3.8f, 0.0f, -0.8f));
		model = glm::scale(model, glm::vec3(0.34f, 0.34f, 0.34f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		Pilar.Draw(lightingShader);

		//Hongos
		glUniform1f(glGetUniformLocation(lightingShader.Program, "material.shininess"), 2.0f);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(-3.0f, 0.0f, 5.75f));
		model = glm::scale(model, glm::vec3(0.25f, 0.25f, 0.25f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		Hongo.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(-3.0f, 0.0f, 5.15f));
		model = glm::scale(model, glm::vec3(0.25f, 0.25f, 0.25f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		Hongo.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(-3.0f, 0.0f, 4.55f));
		model = glm::scale(model, glm::vec3(0.25f, 0.25f, 0.25f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		Hongo.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(-3.0f, 0.0f, 3.95f));
		model = glm::scale(model, glm::vec3(0.25f, 0.25f, 0.25f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		Hongo.Draw(lightingShader);

		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(-5.0f, 0.0f, 5.75f));
		model = glm::scale(model, glm::vec3(0.25f, 0.25f, 0.25f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		Hongo.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(-5.0f, 0.0f, 5.15f));
		model = glm::scale(model, glm::vec3(0.25f, 0.25f, 0.25f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		Hongo.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(-5.0f, 0.0f, 4.55f));
		model = glm::scale(model, glm::vec3(0.25f, 0.25f, 0.25f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		Hongo.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(-5.0f, 0.0f, 3.95f));
		model = glm::scale(model, glm::vec3(0.25f, 0.25f, 0.25f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		Hongo.Draw(lightingShader);

		//Skull con animacion rotar brazo
		glUniform1f(glGetUniformLocation(lightingShader.Program, "material.shininess"), 64.0f);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(2.3f, 0.0f, 3.95f));
		model = glm::scale(model, glm::vec3(0.4f, 0.4f, 0.4f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		Skull_cuerpo.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(2.44f, 0.0f, 3.95f));
		model = glm::rotate(model, glm::radians(rotskull), glm::vec3(0.0f, 0.0f, 1.0f));
		model = glm::rotate(model, glm::radians(20.0f), glm::vec3(0.0f, 0.0f, 1.0f));
		model = glm::scale(model, glm::vec3(0.4f, 0.4f, 0.4f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		Skull_mano.Draw(lightingShader);

		//vallas
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(-3.0f, 0.0f, 18.0f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		valla.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(-4.7f, 0.0f, 18.0f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		valla.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(-6.14f, 0.0f, 18.0f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		valla.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(-7.84f, 0.0f, 18.0f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		valla.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(-9.54f, 0.0f, 18.0f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		valla.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(-11.24f, 0.0f, 18.0f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		valla.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(-12.94f, 0.0f, 18.0f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		valla.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(-14.64f, 0.0f, 18.0f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		valla.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(-16.34f, 0.0f, 18.0f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		valla.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(-17.8f, 0.0f, 18.0f));
		model = glm::scale(model, glm::vec3(0.25f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		valla.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(3.0f, 0.0f, 18.0f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		valla.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(4.7f, 0.0f, 18.0f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		valla.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(6.14f, 0.0f, 18.0f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		valla.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(7.84f, 0.0f, 18.0f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		valla.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(9.54f, 0.0f, 18.0f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		valla.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(11.24f, 0.0f, 18.0f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		valla.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(12.94f, 0.0f, 18.0f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		valla.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(14.64f, 0.0f, 18.0f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		valla.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(16.34f, 0.0f, 18.0f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		valla.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(17.8f, 0.0f, 18.0f));
		model = glm::scale(model, glm::vec3(0.25f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		valla.Draw(lightingShader);
		// ==========================================
		// FILA DE 10 VALLAS (Lado Derecho)
		// ==========================================
		for (int i = 0; i < 17; i++)
		{
			model = glm::mat4(1.0f);
			// La X se queda en 17.84, la Z empieza en 16.37 y baja 1.7 por cada valla
			model = glm::translate(model, glm::vec3(17.84f, 0.0f, 17.0f - (i * 1.7f)));
			model = glm::rotate(model, glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f));
			model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
			glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
			valla.Draw(lightingShader);
		}
		for (int i = 0; i < 17; i++)
		{
			model = glm::mat4(1.0f);
			// La X se queda en 17.84, la Z empieza en 16.37 y baja 1.7 por cada valla
			model = glm::translate(model, glm::vec3(-17.84f, 0.0f, 17.0f - (i * 1.7f)));
			model = glm::rotate(model, glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f));
			model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
			glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
			valla.Draw(lightingShader);
		}
		// ==========================================
		// FILA DE VALLAS TRASERA (Se mueve en X)
		// ==========================================
		// Puse 22 vallas para cubrir de lado a lado (ajusta el número si sobran o faltan)
		for (int i = 0; i < 22; i++)
		{
			model = glm::mat4(1.0f);
			model = glm::translate(model, glm::vec3(-17.84f + (i * 1.7f), 0.0f, -11.0f));
			model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
			glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
			valla.Draw(lightingShader);
		}


		//Arbusto
		lightingShader.Use();
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(5.0f, 0.0f, 5.75f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		arbusto.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(4.25f, 0.0f, 5.75f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		arbusto.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(3.5f, 0.0f, 5.75f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		arbusto.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(2.0f, 0.0f, 5.75f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		arbusto.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(-2.0f, 0.0f, 6.75f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		arbusto.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(2.0f, 0.0f, 5.0f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		arbusto.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(2.0f, 0.0f, 4.25f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		arbusto.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(2.0f, 0.0f, 3.5f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		arbusto.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(2.0f, 0.0f, 2.75f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		arbusto.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(2.75f, 0.0f, 5.75f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		arbusto.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(2.75f, 0.0f, 5.0f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		arbusto.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(2.75f, 0.0f, 4.25f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		arbusto.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(2.75f, 0.0f, 3.5f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		arbusto.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(5.0f, 0.0f, 5.0f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		arbusto.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(5.0f, 0.0f, 4.25f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		arbusto.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(5.0f, 0.0f, 3.5f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		arbusto.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(5.75f, 0.0f, 5.75f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		arbusto.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(5.75f, 0.0f, 5.0f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		arbusto.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(5.75f, 0.0f, 4.25f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		arbusto.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(5.75f, 0.0f, 3.5f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		arbusto.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(5.75f, 0.0f, 2.75f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		arbusto.Draw(lightingShader);

		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(5.5f, 0.0f, 1.4f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		arbusto.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(5.5f, 0.0f, 0.55f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		arbusto.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(5.5f, 0.0f, -0.1f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		arbusto.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(6.25f, 0.0f, 1.4f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		arbusto.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(6.25f, 0.0f, 0.65f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		arbusto.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(6.25f, 0.0f, -0.1f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		arbusto.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(6.1f, 0.0f, -1.0f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		arbusto.Draw(lightingShader);

		//otra vaya
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(5.0f, 0.0f, -1.0f));
		model = glm::scale(model, glm::vec3(0.3f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		valla.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(7.5f, 0.0f, -1.0f));
		model = glm::scale(model, glm::vec3(0.45f, 0.45f, 0.45f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		valla.Draw(lightingShader);

		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(6.2f, -0.08f, -3.33f));
		model = glm::rotate(model, glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f));
		model = glm::scale(model, glm::vec3(0.23f, 0.3f, 0.23f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		Entrada.Draw(lightingShader);

		//RUPIA CON ANIMACION DE SUBIR Y BAJAR
		lampShader.Use();
		glUniform3f(glGetUniformLocation(lampShader.Program, "colorPersonalizado"), 0.0f, 0.35f, 0.1f);		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(0.0f, movRupia, 0.0f));
		model = glm::translate(model, glm::vec3(2.0f, -1.0f, 5.0f));
		model = glm::scale(model, glm::vec3(0.1f, 0.1f, 0.1f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		Rupia.Draw(lampShader);

		//piedra
		rockShader.Use();

		GLint modelLocRock = glGetUniformLocation(rockShader.Program, "model");
		GLint viewLocRock = glGetUniformLocation(rockShader.Program, "view");
		GLint projLocRock = glGetUniformLocation(rockShader.Program, "projection");

		glUniform3f(glGetUniformLocation(rockShader.Program, "viewPos"), camera.GetPosition().x, camera.GetPosition().y, camera.GetPosition().z);
		glUniform3f(glGetUniformLocation(rockShader.Program, "dirLight.direction"), -0.2f, -1.0f, -0.3f);
		glUniform3f(glGetUniformLocation(rockShader.Program, "dirLight.ambient"), 0.6f, 0.6f, 0.6f);
		glUniform3f(glGetUniformLocation(rockShader.Program, "dirLight.diffuse"), 0.6f, 0.6f, 0.6f);

		glUniformMatrix4fv(viewLocRock, 1, GL_FALSE, glm::value_ptr(view));
		glUniformMatrix4fv(projLocRock, 1, GL_FALSE, glm::value_ptr(projection));

		view = camera.GetViewMatrix();

		
		glDisable(GL_BLEND);
		// ==========================================
				// DIBUJAR EL LAGO (TRANSPARENTE - SIEMPRE AL FINAL)
				// ==========================================
		lagoShader.Use();

		// 1. Matrices de Cámara (ESTO FALTABA)
		glUniformMatrix4fv(glGetUniformLocation(lagoShader.Program, "view"), 1, GL_FALSE, glm::value_ptr(view));
		glUniformMatrix4fv(glGetUniformLocation(lagoShader.Program, "projection"), 1, GL_FALSE, glm::value_ptr(projection));

		// 2. Tiempo y Reflejos
		glUniform1f(glGetUniformLocation(lagoShader.Program, "time"), (float)glfwGetTime());
		glUniform3f(glGetUniformLocation(lagoShader.Program, "viewPos"), camera.GetPosition().x, camera.GetPosition().y, camera.GetPosition().z);

		// 3. Activar Transparencia
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

		// 4. Posición del Lago
		glm::mat4 modelLago = glm::mat4(1.0f);
		modelLago = glm::translate(modelLago, glm::vec3(0.0f, 0.3f, 2.0f)); // Posición ajustada
		modelLago = glm::scale(modelLago, glm::vec3(5.0f, 1.0f, 5.0f));
		glUniformMatrix4fv(glGetUniformLocation(lagoShader.Program, "model"), 1, GL_FALSE, glm::value_ptr(modelLago));

		// 5. Dibujar
		lago.Draw(lagoShader);

		glDisable(GL_BLEND); // Apagamos para no afectar el siguiente frame

		glDisable(GL_BLEND);

		//Castillo

		//Parte derecha del castillo
		//lateral
		lightingShader.Use();
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(9.1f, 0.0f, -5.0f));
		model = glm::scale(model, glm::vec3(0.5f, 1.0f, 0.4f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		muro.Draw(lightingShader);

		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(-8.6f, 0.0f, -1.0f));
		model = glm::scale(model, glm::vec3(0.5f, 1.0f, 0.4f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		muro.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(-7.5f, 0.0f, -1.0f));
		model = glm::scale(model, glm::vec3(0.5f, 1.0f, 0.4f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		muro.Draw(lightingShader);

		//cuadrito lado der
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(-7.10f, 0.0f, 2.5f));
		model = glm::scale(model, glm::vec3(0.5f, 1.0f, 0.2f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		muro.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(-9.0f, 0.0f, 2.5f));
		model = glm::scale(model, glm::vec3(0.5f, 1.0f, 0.2f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		muro.Draw(lightingShader);

		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(-8.6f, 0.0f, 5.35f));
		model = glm::scale(model, glm::vec3(0.5f, 1.0f, 0.3f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		muro.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(-7.5f, 0.0f, 5.35f));
		model = glm::scale(model, glm::vec3(0.5f, 1.0f, 0.3f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		muro.Draw(lightingShader);

		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(-9.0f, 0.0f, 7.8f));
		model = glm::scale(model, glm::vec3(0.5f, 1.0f, 0.13f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		muro.Draw(lightingShader);


		//Parte izq del castillo
		//lateral
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(-9.0f, 0.0f, -5.0f));
		model = glm::scale(model, glm::vec3(0.5f, 1.0f, 0.4f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		muro.Draw(lightingShader);

		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(8.7f, 0.0f, -1.0f));
		model = glm::scale(model, glm::vec3(0.5f, 1.0f, 0.4f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		muro.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(7.6f, 0.0f, -1.0f));
		model = glm::scale(model, glm::vec3(0.5f, 1.0f, 0.4f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		muro.Draw(lightingShader);

		//cuadrito lado izq
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(9.1f, 0.0f, 2.5f));
		model = glm::scale(model, glm::vec3(0.5f, 1.0f, 0.2f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		muro.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(7.2f, 0.0f, 2.5f));
		model = glm::scale(model, glm::vec3(0.5f, 1.0f, 0.2f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		muro.Draw(lightingShader);

		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(8.7f, 0.0f, 5.35f));
		model = glm::scale(model, glm::vec3(0.5f, 1.0f, 0.3f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		muro.Draw(lightingShader);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(7.6f, 0.0f, 5.35f));
		model = glm::scale(model, glm::vec3(0.5f, 1.0f, 0.3f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		muro.Draw(lightingShader);

		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(9.1f, 0.0f, 7.8f));
		model = glm::scale(model, glm::vec3(0.5f, 1.0f, 0.13f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		muro.Draw(lightingShader);

		//Parte frontal castillo
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(6.2f, 0.0f, -3.2f));
		model = glm::rotate(model, glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f));
		model = glm::scale(model, glm::vec3(0.5f, 1.0f, 0.2f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		muro.Draw(lightingShader);

		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(-6.3f, 0.0f, -3.2f));
		model = glm::rotate(model, glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f));
		model = glm::scale(model, glm::vec3(0.5f, 1.0f, 0.2f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		muro.Draw(lightingShader);

		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(-4.85f, 0.0f, -2.45f));
		model = glm::scale(model, glm::vec3(0.5f, 1.0f, 0.15f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		muro.Draw(lightingShader);

		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(4.9f, 0.0f, -2.45f));
		model = glm::scale(model, glm::vec3(0.5f, 1.0f, 0.15f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		muro.Draw(lightingShader);

		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(-0.05f, 0.0f, -1.4f));
		model = glm::rotate(model, glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f));
		model = glm::scale(model, glm::vec3(0.5f, 1.0f, 0.855f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		muro.Draw(lightingShader);

		//der
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(5.5f, 0.0f, 7.3f));
		model = glm::rotate(model, glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f));
		model = glm::scale(model, glm::vec3(0.5f, 1.0f, 0.375f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		muro.Draw(lightingShader);

		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(6.25f, 0.0f, 8.75f));
		model = glm::rotate(model, glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f));
		model = glm::scale(model, glm::vec3(0.5f, 1.0f, 0.5f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		muro.Draw(lightingShader);

		// ==========================================
		// DIBUJAR LA PUERTA ZELDA
		// ==========================================
		lightingShader.Use();
		// 1. Preparamos la textura (solo se hace una vez para todas las puertas)
		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, texPuerta);
		glUniform1i(glGetUniformLocation(lightingShader.Program, "Material.difuse"), 0);
		glBindVertexArray(puertaVAO);

		// --- PUERTA 1 (Principal) ---
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(0.0f, 2.0f, -1.15f));
		model = glm::rotate(model, glm::radians(180.0f), glm::vec3(0.0f, 0.0f, 1.0f));
		model = glm::scale(model, glm::vec3(2.8f, 2.8f, 0.1f));
		glUniformMatrix4fv(glGetUniformLocation(lightingShader.Program, "model"), 1, GL_FALSE, glm::value_ptr(model));
		glDrawArrays(GL_TRIANGLES, 0, 36); 

		// --- PUERTA 2 (La nueva) ---
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(0.0f, 4.97f, -4.16f)); 
		model = glm::rotate(model, glm::radians(180.0f), glm::vec3(0.0f, 0.0f, 1.0f)); 
		model = glm::scale(model, glm::vec3(1.22f, 1.22f, 0.1f));
		glUniformMatrix4fv(glGetUniformLocation(lightingShader.Program, "model"), 1, GL_FALSE, glm::value_ptr(model));
		glDrawArrays(GL_TRIANGLES, 0, 36);

		// --- PUERTA 3 (arrib izq) ---
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(-5.56f, 4.97f, -5.32f));
		model = glm::rotate(model, glm::radians(180.0f), glm::vec3(0.0f, 0.0f, 1.0f));
		model = glm::scale(model, glm::vec3(1.22f, 1.22f, 0.1f));
		glUniformMatrix4fv(glGetUniformLocation(lightingShader.Program, "model"), 1, GL_FALSE, glm::value_ptr(model));
		glDrawArrays(GL_TRIANGLES, 0, 36);

		// --- PUERTA 3 (arrib der) ---
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(5.56f, 4.97f, -5.32f));
		model = glm::rotate(model, glm::radians(180.0f), glm::vec3(0.0f, 0.0f, 1.0f));
		model = glm::scale(model, glm::vec3(1.22f, 1.22f, 0.1f));
		glUniformMatrix4fv(glGetUniformLocation(lightingShader.Program, "model"), 1, GL_FALSE, glm::value_ptr(model));
		glDrawArrays(GL_TRIANGLES, 0, 36);
		glBindVertexArray(0);

		glDrawArrays(GL_TRIANGLES, 0, 36);  // última puerta

		// --- CUBO CAMINO PASTO ---
		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, texCaminoPasto);
		glUniform1i(glGetUniformLocation(lightingShader.Program, "Material.difuse"), 0);
		glBindVertexArray(puertaVAO);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(0.0f, -0.05f, 9.2f)); // ajusta posición
		model = glm::scale(model, glm::vec3(3.0f, 0.1f, 18.0f));     // ajusta tamaño
		glUniformMatrix4fv(glGetUniformLocation(lightingShader.Program, "model"), 1, GL_FALSE, glm::value_ptr(model));
		glDrawArrays(GL_TRIANGLES, 0, 36);
		glBindVertexArray(0);

		//OJO negro piso azul
		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, texOjoPiso);
		glUniform1i(glGetUniformLocation(lightingShader.Program, "Material.difuse"), 0);
		glBindVertexArray(puertaVAO);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(0.0f, 4.31f, -3.44f)); // ajusta posición
		model = glm::scale(model, glm::vec3(1.5f, 0.1f, 1.2f));     // ajusta tamaño
		glUniformMatrix4fv(glGetUniformLocation(lightingShader.Program, "model"), 1, GL_FALSE, glm::value_ptr(model));
		glDrawArrays(GL_TRIANGLES, 0, 36);
		glBindVertexArray(0);

		//izq
		model = glm::mat4(1.0f);

		//izq
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(-5.6f, 0.0f, 7.3f));
		model = glm::rotate(model, glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f));
		model = glm::scale(model, glm::vec3(0.5f, 1.0f, 0.375f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		muro.Draw(lightingShader);

		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(-6.35f, 0.0f, 8.75f));
		model = glm::rotate(model, glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f));
		model = glm::scale(model, glm::vec3(0.5f, 1.0f, 0.5f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		muro.Draw(lightingShader);

		//entrada
		lightingShader.Use();
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(0.0f, 0.0f, 8.07f));
		model = glm::rotate(model, glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f));
		model = glm::scale(model, glm::vec3(0.643f, 1.0f, 0.9f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		puerta.Draw(lightingShader);

		//trasera
		lightingShader.Use();
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(0.0f, 0.0f, -7.5f));
		model = glm::rotate(model, glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f));
		model = glm::scale(model, glm::vec3(2.0f, 1.0f, 1.5f));
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		muro.Draw(lightingShader);
		glBindVertexArray(0);

		// ==========================================
		// Relleno dentro muros castillo (cubos cian)
		// ==========================================
		lampShader.Use(); 

		glUniformMatrix4fv(glGetUniformLocation(lampShader.Program, "view"), 1, GL_FALSE, glm::value_ptr(view));
		glUniformMatrix4fv(glGetUniformLocation(lampShader.Program, "projection"), 1, GL_FALSE, glm::value_ptr(projection));

		//Cian Oscuro
		GLint colorCuboLoc = glGetUniformLocation(lampShader.Program, "colorPersonalizado");
		glUniform3f(colorCuboLoc, 0.0f, 0.47f, 0.53f);

		glm::mat4 modelCian = glm::mat4(1.0f);
		modelCian = glm::translate(modelCian, glm::vec3(8.085f, 2.0f, 1.45f));
		modelCian = glm::rotate(modelCian, glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f));
		modelCian = glm::scale(modelCian, glm::vec3(15.0f, 4.7f, 0.65f));
		glUniformMatrix4fv(glGetUniformLocation(lampShader.Program, "model"), 1, GL_FALSE, glm::value_ptr(modelCian));
		glBindVertexArray(VAO);
		glDrawArrays(GL_TRIANGLES, 0, 36);

		modelCian = glm::mat4(1.0f);
		modelCian = glm::translate(modelCian, glm::vec3(-8.11f, 2.0f, 1.45f));
		modelCian = glm::rotate(modelCian, glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f));
		modelCian = glm::scale(modelCian, glm::vec3(15.0f, 4.7f, 0.65f));
		glUniformMatrix4fv(glGetUniformLocation(lampShader.Program, "model"), 1, GL_FALSE, glm::value_ptr(modelCian));
		glBindVertexArray(VAO);
		glDrawArrays(GL_TRIANGLES, 0, 36);

		modelCian = glm::mat4(1.0f);
		modelCian = glm::translate(modelCian, glm::vec3(0.0f, 2.0f, -5.0f));
		modelCian = glm::scale(modelCian, glm::vec3(17.75f, 4.7f, 3.18f));
		glUniformMatrix4fv(glGetUniformLocation(lampShader.Program, "model"), 1, GL_FALSE, glm::value_ptr(modelCian));
		glBindVertexArray(VAO);
		glDrawArrays(GL_TRIANGLES, 0, 36);

		modelCian = glm::mat4(1.0f);
		modelCian = glm::translate(modelCian, glm::vec3(8.0f, 2.0f, 2.5f));
		modelCian = glm::scale(modelCian, glm::vec3(1.7f, 4.7f, 2.3f));
		glUniformMatrix4fv(glGetUniformLocation(lampShader.Program, "model"), 1, GL_FALSE, glm::value_ptr(modelCian));
		glBindVertexArray(VAO);
		glDrawArrays(GL_TRIANGLES, 0, 36);

		modelCian = glm::mat4(1.0f);
		modelCian = glm::translate(modelCian, glm::vec3(-8.1f, 2.0f, 2.5f));
		modelCian = glm::scale(modelCian, glm::vec3(1.7f, 4.7f, 2.3f));
		glUniformMatrix4fv(glGetUniformLocation(lampShader.Program, "model"), 1, GL_FALSE, glm::value_ptr(modelCian));
		glBindVertexArray(VAO);
		glDrawArrays(GL_TRIANGLES, 0, 36);

		modelCian = glm::mat4(1.0f);
		modelCian = glm::translate(modelCian, glm::vec3(-6.3f, 2.0f, 8.0f));
		modelCian = glm::scale(modelCian, glm::vec3(5.7f, 4.7f, 1.64f));
		glUniformMatrix4fv(glGetUniformLocation(lampShader.Program, "model"), 1, GL_FALSE, glm::value_ptr(modelCian));
		glBindVertexArray(VAO);
		glDrawArrays(GL_TRIANGLES, 0, 36);


		modelCian = glm::mat4(1.0f);
		modelCian = glm::translate(modelCian, glm::vec3(6.2f, 2.0f, 8.0f));
		modelCian = glm::scale(modelCian, glm::vec3(5.7f, 4.7f, 1.64f));
		glUniformMatrix4fv(glGetUniformLocation(lampShader.Program, "model"), 1, GL_FALSE, glm::value_ptr(modelCian));
		glBindVertexArray(VAO);
		glDrawArrays(GL_TRIANGLES, 0, 36);

		modelCian = glm::mat4(1.0f);
		modelCian = glm::translate(modelCian, glm::vec3(-0.05f, 2.0f, -2.5f));
		modelCian = glm::scale(modelCian, glm::vec3(9.3f, 4.7f, 2.5f));
		glUniformMatrix4fv(glGetUniformLocation(lampShader.Program, "model"), 1, GL_FALSE, glm::value_ptr(modelCian));
		glBindVertexArray(VAO);
		glDrawArrays(GL_TRIANGLES, 0, 36);

		modelCian = glm::mat4(1.0f);
		modelCian = glm::translate(modelCian, glm::vec3(0.0f, 0.0f, -1.0f));
		modelCian = glm::scale(modelCian, glm::vec3(4.0f, 1.0f, 2.3f));
		glUniformMatrix4fv(glGetUniformLocation(lampShader.Program, "model"), 1, GL_FALSE, glm::value_ptr(modelCian));
		glBindVertexArray(VAO);
		glDrawArrays(GL_TRIANGLES, 0, 36);

		glBindVertexArray(0);

		lampShader.Use();
		modelLoc = glGetUniformLocation(lampShader.Program, "model");
		viewLoc = glGetUniformLocation(lampShader.Program, "view");
		projLoc = glGetUniformLocation(lampShader.Program, "projection");

		// Set matrices
		glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
		glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));
		model = glm::mat4(1);
		model = glm::translate(model, lightPos);
		model = glm::scale(model, glm::vec3(0.2f)); // Make it a smaller cube
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		// Draw the light object (using light's vertex attributes)

		model = glm::mat4(1);
		model = glm::translate(model, pointLightPositions[1]);
		model = glm::scale(model, glm::vec3(0.2f));
		glUniform3f(glGetUniformLocation(lampShader.Program, "colorPersonalizado"), 1.0f, 0.5f, 0.0f); // Naranja
		glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
		glDrawArrays(GL_TRIANGLES, 0, 36);

		glBindVertexArray(VAO);

		glBindVertexArray(VAO);
		// --- CUBO GRIS PIEDRA (Castillo) ---
		glUniform3f(colorCuboLoc, 0.55f, 0.56f, 0.58f);
		model = glm::mat4(1.0f); // Limpiamos la matriz
		model = glm::translate(model, glm::vec3(0.0f, 2.0f, -2.15f));
		model = glm::scale(model, glm::vec3(4.0f, 4.8f, 1.2f)); 
		glUniformMatrix4fv(glGetUniformLocation(lampShader.Program, "model"), 1, GL_FALSE, glm::value_ptr(model));
		glDrawArrays(GL_TRIANGLES, 0, 36);

		glUniform3f(colorCuboLoc, 0.40f, 0.41f, 0.43f);
		model = glm::mat4(1.0f); // Limpiamos la matriz
		model = glm::translate(model, glm::vec3(0.0f, 3.2f, -6.0f));
		model = glm::scale(model, glm::vec3(17.65f, 4.8f, 1.4f));
		glUniformMatrix4fv(glGetUniformLocation(lampShader.Program, "model"), 1, GL_FALSE, glm::value_ptr(model));
		glDrawArrays(GL_TRIANGLES, 0, 36);

		glUniform3f(colorCuboLoc, 0.40f, 0.41f, 0.43f);
		model = glm::mat4(1.0f); 
		model = glm::translate(model, glm::vec3(0.0f, 3.2f, -4.9f));
		model = glm::scale(model, glm::vec3(5.0f, 4.8f, 1.5f));
		glUniformMatrix4fv(glGetUniformLocation(lampShader.Program, "model"), 1, GL_FALSE, glm::value_ptr(model));
		glDrawArrays(GL_TRIANGLES, 0, 36);

		glUniform3f(colorCuboLoc, 0.55f, 0.56f, 0.58f);
		model = glm::mat4(1.0f); // Limpiamos la matriz
		model = glm::translate(model, glm::vec3(0.0f, 5.7f, -6.0f));
		model = glm::scale(model, glm::vec3(17.45f, 0.2f, 1.2f));
		glUniformMatrix4fv(glGetUniformLocation(lampShader.Program, "model"), 1, GL_FALSE, glm::value_ptr(model));
		glDrawArrays(GL_TRIANGLES, 0, 36);

		glUniform3f(colorCuboLoc, 0.55f, 0.56f, 0.58f);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(0.0f, 5.7f, -4.9f));
		model = glm::scale(model, glm::vec3(4.8f, 0.2f, 1.3f));
		glUniformMatrix4fv(glGetUniformLocation(lampShader.Program, "model"), 1, GL_FALSE, glm::value_ptr(model));
		glDrawArrays(GL_TRIANGLES, 0, 36);

		glUniform3f(colorCuboLoc, 0.40f, 0.41f, 0.43f);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(0.0f, 6.1f, -5.45f));
		model = glm::scale(model, glm::vec3(4.0f, 0.6f, 1.6f));
		glUniformMatrix4fv(glGetUniformLocation(lampShader.Program, "model"), 1, GL_FALSE, glm::value_ptr(model));
		glDrawArrays(GL_TRIANGLES, 0, 36);

		glUniform3f(colorCuboLoc, 0.55f, 0.56f, 0.58f);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(0.0f, 6.5f, -5.48f));
		model = glm::scale(model, glm::vec3(3.8f, 0.2f, 1.4f));
		glUniformMatrix4fv(glGetUniformLocation(lampShader.Program, "model"), 1, GL_FALSE, glm::value_ptr(model));
		glDrawArrays(GL_TRIANGLES, 0, 36);

		glUniform3f(colorCuboLoc, 0.40f, 0.41f, 0.43f);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(0.0f, 6.68f, -5.48f));
		model = glm::scale(model, glm::vec3(3.5f, 0.14f, 1.2f));
		glUniformMatrix4fv(glGetUniformLocation(lampShader.Program, "model"), 1, GL_FALSE, glm::value_ptr(model));
		glDrawArrays(GL_TRIANGLES, 0, 36);

		glUniform3f(colorCuboLoc, 0.55f, 0.56f, 0.58f);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(-2.35f, 0.3f, -0.33f));
		model = glm::scale(model, glm::vec3(0.85f, 1.4f, 1.9f));
		glUniformMatrix4fv(glGetUniformLocation(lampShader.Program, "model"), 1, GL_FALSE, glm::value_ptr(model));
		glDrawArrays(GL_TRIANGLES, 0, 36);

		glUniform3f(colorCuboLoc, 0.55f, 0.56f, 0.58f);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(2.35f, 0.3f, -0.33f));
		model = glm::scale(model, glm::vec3(0.85f, 1.4f, 1.9f));
		glUniformMatrix4fv(glGetUniformLocation(lampShader.Program, "model"), 1, GL_FALSE, glm::value_ptr(model));
		glDrawArrays(GL_TRIANGLES, 0, 36);

		//escaleritas puerta principal
		glUniform3f(colorCuboLoc, 0.55f, 0.56f, 0.58f);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(0.0f, 0.4f, 0.22f));
		model = glm::scale(model, glm::vec3(4.0f, 0.15f, 0.15f));
		glUniformMatrix4fv(glGetUniformLocation(lampShader.Program, "model"), 1, GL_FALSE, glm::value_ptr(model));
		glDrawArrays(GL_TRIANGLES, 0, 36);

		glUniform3f(colorCuboLoc, 0.51f, 0.52f, 0.54f);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(0.0f, 0.25f, 0.35f));
		model = glm::scale(model, glm::vec3(4.0f, 0.15f, 0.15f));
		glUniformMatrix4fv(glGetUniformLocation(lampShader.Program, "model"), 1, GL_FALSE, glm::value_ptr(model));
		glDrawArrays(GL_TRIANGLES, 0, 36);

		glUniform3f(colorCuboLoc, 0.55f, 0.56f, 0.58f);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(0.0f, 0.1f, 0.48f));
		model = glm::scale(model, glm::vec3(4.0f, 0.15f, 0.15f));
		glUniformMatrix4fv(glGetUniformLocation(lampShader.Program, "model"), 1, GL_FALSE, glm::value_ptr(model));
		glDrawArrays(GL_TRIANGLES, 0, 36);

		glUniform3f(colorCuboLoc, 0.51f, 0.52f, 0.54f);
		model = glm::mat4(1.0f);
		model = glm::translate(model, glm::vec3(0.0f, -0.05f, 0.61f));
		model = glm::scale(model, glm::vec3(4.0f, 0.15f, 0.15f));
		glUniformMatrix4fv(glGetUniformLocation(lampShader.Program, "model"), 1, GL_FALSE, glm::value_ptr(model));
		glDrawArrays(GL_TRIANGLES, 0, 36);

		glBindVertexArray(0);

		// Swap the screen buffers
		glfwSwapBuffers(window);
	}




	// Terminate GLFW, clearing any resources allocated by GLFW.
	glfwTerminate();



	return 0;
}

// Moves/alters the camera positions based on user input
void DoMovement()
{
	// 1. CÁMARA LIBRE (Primera Persona) con W, A, S, D
	if (keys[GLFW_KEY_W]) camera.ProcessKeyboard(FORWARD, deltaTime);
	if (keys[GLFW_KEY_S]) camera.ProcessKeyboard(BACKWARD, deltaTime);
	if (keys[GLFW_KEY_A]) camera.ProcessKeyboard(LEFT, deltaTime);
	if (keys[GLFW_KEY_D]) camera.ProcessKeyboard(RIGHT, deltaTime);

	// 2. MOVER AL PERSONAJE (Link) con las FLECHAS
	float velocity = 3.0f * deltaTime; // Velocidad de Link

	if (keys[GLFW_KEY_UP])
	{
		linkZ -= velocity;
		linkRot = 180.0f; // Rota para ver hacia atrás
	}
	if (keys[GLFW_KEY_DOWN])
	{
		linkZ += velocity;
		linkRot = 0.0f;   // Rota para ver al frente
	}
	if (keys[GLFW_KEY_LEFT])
	{
		linkX -= velocity;
		linkRot = -90.0f; // Rota a la izquierda
	}
	if (keys[GLFW_KEY_RIGHT])
	{
		linkX += velocity;
		linkRot = 90.0f;  // Rota a la derecha
	}

	// Controles de tu luz (T, G, Y, H, U, J) se quedan igual
	if (keys[GLFW_KEY_T]) pointLightPositions[0].x += 0.01f;
	if (keys[GLFW_KEY_G]) pointLightPositions[0].x -= 0.01f;
	if (keys[GLFW_KEY_Y]) pointLightPositions[0].y += 0.01f;
	if (keys[GLFW_KEY_H]) pointLightPositions[0].y -= 0.01f;
	if (keys[GLFW_KEY_U]) pointLightPositions[0].z -= 0.1f;
	if (keys[GLFW_KEY_J]) pointLightPositions[0].z += 0.01f;
}

// Is called whenever a key is pressed/released via GLFW
void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mode)
{

	



	if (GLFW_KEY_ESCAPE == key && GLFW_PRESS == action)
	{
		glfwSetWindowShouldClose(window, GL_TRUE);
	}

	if (key >= 0 && key < 1024)
	{
		if (action == GLFW_PRESS)
		{
			keys[key] = true;
		}
		else if (action == GLFW_RELEASE)
		{
			keys[key] = false;
		}
	}

	if (keys[GLFW_KEY_SPACE])
	{
		active = !active;
		if (active)
		{
			Light1 = glm::vec3(0.2f, 0.8f, 1.0f);

		}
		else
		{
			Light1 = glm::vec3(0);//Cuado es solo un valor en los 3 vectores pueden dejar solo una componente
		}
	}
	if (keys[GLFW_KEY_SPACE])
	{
		active = !active;
		if (active)
		{
			Light1 = glm::vec3(0.2f, 0.8f, 1.0f);
		}
		else
		{
			Light1 = glm::vec3(0);
		}
	}

	if (keys[GLFW_KEY_1])
	{
		animBrazo = !animBrazo;
		if (!animBrazo)
		{
			rotskull = 0.0f;
			tiempoAnim = 0.0f;
		}
	}
	if (keys[GLFW_KEY_2])
	{
		animRupia = !animRupia; \
		if (!animRupia)
		{
			movRupia = 0.0f; // Reinicia la altura a cero al apagarla
		}
	}

}

// Función declarada para evitar errores del compilador
void Animation() {
	if (animBrazo)
	{
		tiempoAnim += deltaTime * 3.0f;
		rotskull = sin(tiempoAnim) * 20.0f;
	}
	// Animación de la Rupia (Subir y detenerse)
	if (animRupia)
	{
		if (movRupia < 1.5f)
		{
			movRupia += deltaTime * 2.0f;
		}
		else
		{
			movRupia = 1.5f;
		}
	}
}

void MouseCallback(GLFWwindow* window, double xPos, double yPos)
{
	if (firstMouse)
	{
		lastX = xPos;
		lastY = yPos;
		firstMouse = false;
	}

	GLfloat xOffset = xPos - lastX;
	GLfloat yOffset = lastY - yPos;  // Reversed since y-coordinates go from bottom to left

	lastX = xPos;
	lastY = yPos;

	camera.ProcessMouseMovement(xOffset, yOffset);
}