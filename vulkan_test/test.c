#include <vulkan/vulkan.h>
#include <stdio.h>

int main() {
    VkApplicationInfo appInfo = {0};
    appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    appInfo.pApplicationName = "Test App";
    appInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
    appInfo.pEngineName = "No Engine";
    appInfo.engineVersion = VK_MAKE_VERSION(1, 0, 0);
    appInfo.apiVersion = VK_API_VERSION_1_0;

    VkInstanceCreateInfo createInfo = {0};
    createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    createInfo.pApplicationInfo = &appInfo;

    VkInstance instance;
    VkResult result = vkCreateInstance(&createInfo, NULL, &instance);
    
    if (result == VK_SUCCESS) {
        printf("Vulkan instance created successfully!\n");
        vkDestroyInstance(instance, NULL);
        return 0;
    } else {
        printf("Failed to create Vulkan instance!\n");
        return -1;
    }
}