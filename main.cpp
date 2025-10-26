
#define STB_IMAGE_IMPLEMENTATION

#include "shader_s.h"
#include "stb_image.h"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>



void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow* window);

const unsigned int SCR_WIDTH = 1600;
const unsigned int SCR_HEIGHT = 800;
int main()
{

	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);


	GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT,
		"Cendrillon", NULL, NULL);
	if (window == NULL)
	{
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return -1;
	}
	glfwMakeContextCurrent(window);
	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		std::cout << "Failed to initialize GLAD" << std::endl;
		return -1;
	}

	Shader ourShader("4.1.texture.vs", "4.1.texture.fs");
	stbi_set_flip_vertically_on_load(true);




	float mainSlide[] = {

		 0.5f,  0.7f, 0.0f,     1.0f, 0.0f, 0.0f,    1.0f, 1.0f,
		 0.5f, -0.3f, 0.0f,     0.0f, 1.0f, 0.0f,    1.0f, 0.0f,
		-0.5f, -0.3f, 0.0f,     0.0f, 0.0f, 1.0f,    0.0f, 0.0f,
		-0.5f,  0.7f, 0.0f,     1.0f, 1.0f, 0.0f,    0.0f, 1.0f
	};



	float firstSlide[] = {

		-0.7f, -0.9f, 0.0f,  1.0f, 1.0f, 1.0f,   0.0f, 1.0f,
		-0.7f, -0.5f, 0.0f,  1.0f, 1.0f, 1.0f,   0.0f, 0.0f,
		-0.4f, -0.5f, 0.0f,  1.0f, 1.0f, 1.0f,   1.0f, 0.0f,
		-0.4f, -0.9f, 0.0f,  1.0f, 1.0f, 1.0f,   1.0f, 1.0f
	};





	float middleSlide[] = {

		-0.1f, -0.9f, 0.0f,  1.0f, 1.0f, 1.0f,   1.0f, 1.0f,
		-0.1f, -0.5f, 0.0f,  1.0f, 1.0f, 1.0f,   1.0f, 0.0f,
		0.2f, -0.5f, 0.0f,  1.0f, 1.0f, 1.0f,   0.0f, 0.0f,
		0.2f, -0.9f, 0.0f,  1.0f, 1.0f, 1.0f,   0.0f, 1.0f
	};



	float lastSlide[] = {

		0.5f, -0.9f, 0.0f,  1.0f, 1.0f, 1.0f,   1.0f, 1.0f,
		0.5f, -0.5f, 0.0f,  1.0f, 1.0f, 1.0f,   1.0f, 0.0f,
		0.8f, -0.5f, 0.0f,  1.0f, 1.0f, 1.0f,   0.0f, 0.0f,
		0.8f, -0.9f, 0.0f,  1.0f, 1.0f, 1.0f,   0.0f, 1.0f
	};







	unsigned int elements[] = {
		0, 1, 2,
		2, 3, 0
	};


	//slide au centre
	unsigned int VBOmain, VAOmain, EBOmain;
	glGenVertexArrays(1, &VAOmain);
	glGenBuffers(1, &VBOmain);
	glGenBuffers(1, &EBOmain);


	glBindVertexArray(VAOmain);
	glBindBuffer(GL_ARRAY_BUFFER, VBOmain);

	glBufferData(GL_ARRAY_BUFFER, sizeof(mainSlide), mainSlide, GL_STATIC_DRAW);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBOmain);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(elements), elements, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
	glEnableVertexAttribArray(2);


	unsigned int texture1;
	glGenTextures(1, &texture1);
	glBindTexture(GL_TEXTURE_2D, texture1);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	int width, height, nrChannels;

	unsigned char* data = stbi_load("./maxresdefault.jpg", &width, &height, &nrChannels, 0);

	if (data)
	{
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
		glGenerateMipmap(GL_TEXTURE_2D);
	}
	else
	{
		std::cout << "Failed to load texture" << std::endl;
	}
	stbi_image_free(data);












	//middle slide
	unsigned int VBOmiddle, VAOmiddle;
	glGenVertexArrays(1, &VAOmiddle);
	glGenBuffers(1, &VBOmiddle);


	glBindVertexArray(VAOmiddle);

	glBindBuffer(GL_ARRAY_BUFFER, VBOmiddle);

	glBufferData(GL_ARRAY_BUFFER, sizeof(middleSlide), middleSlide, GL_STATIC_DRAW);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBOmain);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(elements), elements, GL_STATIC_DRAW);


	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), 0);
	glEnableVertexAttribArray(0);


	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);


	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
	glEnableVertexAttribArray(2);

	unsigned int texture2;
	glGenTextures(1, &texture2);
	glBindTexture(GL_TEXTURE_2D, texture2);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	stbi_set_flip_vertically_on_load(true);
	int width2, height2, nrChannels2;
	unsigned char* data2 = stbi_load("./disney-cendrillon-3346 - Copie.jpg", &width2, &height2, &nrChannels2, 0);

	if (data2)
	{
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width2, height2, 0, GL_RGB, GL_UNSIGNED_BYTE, data2);
		glGenerateMipmap(GL_TEXTURE_2D);
	}
	else
	{
		std::cout << "Failed to load texture" << std::endl;
	}
	stbi_image_free(data2);

	//derniere slide
	unsigned int VBOLastSlide, VAOLastSlide;
	glGenVertexArrays(1, &VAOLastSlide);
	glGenBuffers(1, &VBOLastSlide);


	glBindVertexArray(VAOLastSlide);

	glBindBuffer(GL_ARRAY_BUFFER, VBOLastSlide);

	glBufferData(GL_ARRAY_BUFFER, sizeof(lastSlide), lastSlide, GL_STATIC_DRAW);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBOmain);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(elements), elements, GL_STATIC_DRAW);


	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), 0);
	glEnableVertexAttribArray(0);


	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);


	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
	glEnableVertexAttribArray(2);

	unsigned int textureLastSlide;
	glGenTextures(1, &textureLastSlide);
	glBindTexture(GL_TEXTURE_2D, textureLastSlide);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	int width31, height31, nrChannels31;
	stbi_set_flip_vertically_on_load(true);
	unsigned char* data31 = stbi_load("./2 - Copie.jpg", &width31, &height31, &nrChannels31, 0);

	if (data31)
	{
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width31, height31, 0, GL_RGB, GL_UNSIGNED_BYTE, data31);
		glGenerateMipmap(GL_TEXTURE_2D);
	}
	else
	{
		std::cout << "Failed to load texture" << std::endl;
	}
	stbi_image_free(data31);


	//premiere slide
	unsigned int VBOfirst, VAOfirst;
	glGenVertexArrays(1, &VAOfirst);
	glGenBuffers(1, &VBOfirst);


	glBindVertexArray(VAOfirst);

	glBindBuffer(GL_ARRAY_BUFFER, VBOfirst);
	glBufferData(GL_ARRAY_BUFFER, sizeof(firstSlide), firstSlide, GL_STATIC_DRAW);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBOmain);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(elements), elements, GL_STATIC_DRAW);


	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
	glEnableVertexAttribArray(2);


	unsigned int texture3;
	glGenTextures(1, &texture3);
	glBindTexture(GL_TEXTURE_2D, texture3);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);


	int width3, height3, nrChannels3;
	stbi_set_flip_vertically_on_load(true);
	unsigned char* data3 = stbi_load("./994683a00059a62c98910a7b5631438e - Copie.jpg", &width3, &height3, &nrChannels3, 0);
	if (data3)
	{
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width3, height3, 0, GL_RGB, GL_UNSIGNED_BYTE, data3);
		glGenerateMipmap(GL_TEXTURE_2D);
	}
	else
	{
		std::cout << "Failed to load texture" << std::endl;
	}
	stbi_image_free(data3);




	int i = 0;

	while (!glfwWindowShouldClose(window))
	{

		processInput(window);

		processInput(window);
		glClearColor(125.0f / 255.0f, 156.0f / 255.0f, 202.0f / 255.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);


		//pour faire translation des images 
		i++;
		if (i == 3000)
		{
			data = stbi_load("./2.jpg", &width, &height, &nrChannels, 0);
			if (data)
			{

				glGenTextures(1, &texture1);
				glBindTexture(GL_TEXTURE_2D, texture1);



				glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
				glGenerateMipmap(GL_TEXTURE_2D);


				stbi_image_free(data);
			}
			else
			{
				std::cout << "Failed to load new texture" << std::endl;
			}
		}

		if (i == 5000)
		{
			data = stbi_load("./intro-1623339392.jpg", &width, &height, &nrChannels, 0);
			if (data)
			{

				glGenTextures(1, &texture1);
				glBindTexture(GL_TEXTURE_2D, texture1);



				glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
				glGenerateMipmap(GL_TEXTURE_2D);


				stbi_image_free(data);
			}
			else
			{
				std::cout << "Failed to load new texture" << std::endl;
			}
		}
		if (i == 7000)
		{

			data = stbi_load("./images-15.jpeg", &width, &height, &nrChannels, 0);
			if (data)
			{

				glGenTextures(1, &texture1);
				glBindTexture(GL_TEXTURE_2D, texture1);




				glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
				glGenerateMipmap(GL_TEXTURE_2D);


				stbi_image_free(data);
			}

			else
			{
				std::cout << "Failed to load new texture" << std::endl;
			}
		}
		if (i == 10000)
		{

			data = stbi_load("./WDAPL_CD_00436_am_R.jpg", &width, &height, &nrChannels, 0);
			if (data)
			{

				glGenTextures(1, &texture1);
				glBindTexture(GL_TEXTURE_2D, texture1);




				glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
				glGenerateMipmap(GL_TEXTURE_2D);


				stbi_image_free(data);
			}

			else
			{
				std::cout << "Failed to load new texture" << std::endl;
			}
		}

		if (i == 13000)
		{

			data = stbi_load("./disney-cendrillon-3346.jpg", &width, &height, &nrChannels, 0);
			if (data)
			{

				glGenTextures(1, &texture1);
				glBindTexture(GL_TEXTURE_2D, texture1);




				glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
				glGenerateMipmap(GL_TEXTURE_2D);


				stbi_image_free(data);
			}

			else
			{
				std::cout << "Failed to load new texture" << std::endl;
			}
		}


		if (i == 19000)
		{

			data = stbi_load("./1950-cendrillon-8.jpg", &width, &height, &nrChannels, 0);
			if (data)
			{

				glGenTextures(1, &texture1);
				glBindTexture(GL_TEXTURE_2D, texture1);



				glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
				glGenerateMipmap(GL_TEXTURE_2D);

				stbi_image_free(data);
			}

			else
			{
				std::cout << "Failed to load new texture" << std::endl;
			}
		}


		if (i == 22000)
		{

			data = stbi_load("./image.jpg", &width, &height, &nrChannels, 0);
			if (data)
			{

				glGenTextures(1, &texture1);
				glBindTexture(GL_TEXTURE_2D, texture1);




				glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
				glGenerateMipmap(GL_TEXTURE_2D);

				stbi_image_free(data);
			}

			else
			{
				std::cout << "Failed to load new texture" << std::endl;
			}
		}


		if (i == 24000)
		{

			data = stbi_load("./maxresdefault (1).jpg", &width, &height, &nrChannels, 0);
			if (data)
			{

				glGenTextures(1, &texture1);
				glBindTexture(GL_TEXTURE_2D, texture1);




				glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
				glGenerateMipmap(GL_TEXTURE_2D);


				stbi_image_free(data);
			}

			else
			{
				std::cout << "Failed to load new texture" << std::endl;
			}
		}



		if (i == 27000)
		{

			data = stbi_load("./cinderella_x_ever_after__a_cinderella_story_by_thestrokeoftwelve_dfb06t9-fullview.jpg", &width, &height, &nrChannels, 0);
			if (data)
			{

				glGenTextures(1, &texture1);
				glBindTexture(GL_TEXTURE_2D, texture1);



				glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
				glGenerateMipmap(GL_TEXTURE_2D);


				stbi_image_free(data);
			}

			else
			{
				std::cout << "Failed to load new texture" << std::endl;
			}
		}


		if (i == 29000)
		{

			data = stbi_load("./images (2).jfif", &width, &height, &nrChannels, 0);
			if (data)
			{

				glGenTextures(1, &texture1);
				glBindTexture(GL_TEXTURE_2D, texture1);




				glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
				glGenerateMipmap(GL_TEXTURE_2D);


				stbi_image_free(data);
			}

			else
			{
				std::cout << "Failed to load new texture" << std::endl;
			}
		}

		if (i == 32000)
		{

			data = stbi_load("./site_franchises_Cinderella.png", &width, &height, &nrChannels, 0);
			if (data)
			{
				glGenTextures(1, &texture1);
				glBindTexture(GL_TEXTURE_2D, texture1);




				glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
				glGenerateMipmap(GL_TEXTURE_2D);


				stbi_image_free(data);
			}

			else
			{
				std::cout << "Failed to load new texture" << std::endl;
			}
		}
		glClear(GL_COLOR_BUFFER_BIT);

		glBindTexture(GL_TEXTURE_2D, texture1);
		ourShader.use();
		glBindVertexArray(VAOmain);
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
		glBindTexture(GL_TEXTURE_2D, texture2);
		ourShader.use();
		glBindVertexArray(VAOmiddle);
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
		glBindTexture(GL_TEXTURE_2D, textureLastSlide);
		ourShader.use();
		glBindVertexArray(VAOLastSlide);
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
		glBindTexture(GL_TEXTURE_2D, texture3);
		ourShader.use();
		glBindVertexArray(VAOfirst);
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	glDeleteTextures(1, &texture1);
	glDeleteVertexArrays(1, &VAOmain);
	glDeleteBuffers(1, &VBOmain);
	glDeleteBuffers(1, &EBOmain);
	glDeleteTextures(1, &texture2);
	glDeleteVertexArrays(1, &VAOmiddle);
	glDeleteBuffers(1, &VBOmiddle);



	glDeleteTextures(1, &texture3);
	glDeleteVertexArrays(1, &VAOfirst);
	glDeleteBuffers(1, &VBOfirst);


	glDeleteTextures(1, &textureLastSlide);
	glDeleteVertexArrays(1, &VAOLastSlide);
	glDeleteBuffers(1, &VBOLastSlide);





	glfwTerminate();
	return 0;
}

void processInput(GLFWwindow* window)
{
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
		glfwSetWindowShouldClose(window, true);
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{

	glViewport(0, 0, width, height);
}
