#define VK_NO_PROTOTYPES
#include <windows.h>
#include <vulkan/vulkan.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CK(x) do{VkResult r_=(x);if(r_){printf("FAIL %s=%d\n",#x,r_);return 2;}}while(0)
#define GI(n) PFN_##n n=(PFN_##n)gi(I,#n)
int main(int c,char**v){ FILE*fp=fopen(v[1],"rb");fseek(fp,0,2);long n=ftell(fp);rewind(fp);uint32_t*code=malloc(n);fread(code,1,n,fp);
 PFN_vkGetInstanceProcAddr gi=(void*)GetProcAddress(LoadLibraryA("vulkan-1.dll"),"vkGetInstanceProcAddr");VkInstance I=0;GI(vkCreateInstance);
 VkApplicationInfo ai={VK_STRUCTURE_TYPE_APPLICATION_INFO,0,"half",1,"half",1,VK_API_VERSION_1_3};VkInstanceCreateInfo ii={VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,0,0,&ai};CK(vkCreateInstance(&ii,0,&I));
 GI(vkEnumeratePhysicalDevices);GI(vkGetPhysicalDeviceProperties2);GI(vkCreateDevice);GI(vkGetPhysicalDeviceMemoryProperties);GI(vkGetDeviceProcAddr);
#define GD(n) PFN_##n n=(PFN_##n)vkGetDeviceProcAddr(D,#n)
 VkPhysicalDevice ps[8],P=0;uint32_t np=8;vkEnumeratePhysicalDevices(I,&np,ps);
 for(uint32_t i=0;i<np;i++){VkPhysicalDeviceFloatControlsProperties fc={VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FLOAT_CONTROLS_PROPERTIES};VkPhysicalDeviceProperties2 p={VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2,&fc};vkGetPhysicalDeviceProperties2(ps[i],&p);
  if(strstr(p.properties.deviceName,"7700")){P=ps[i];printf("%s drv %x denInd %d rndInd %d denP16 %d rte16 %d nan16 %d ftz32 %d denP32 %d\n",p.properties.deviceName,p.properties.driverVersion,fc.denormBehaviorIndependence,fc.roundingModeIndependence,fc.shaderDenormPreserveFloat16,fc.shaderRoundingModeRTEFloat16,fc.shaderSignedZeroInfNanPreserveFloat16,fc.shaderDenormFlushToZeroFloat32,fc.shaderDenormPreserveFloat32);}}
 if(!P)return 3; float pr=1;VkDeviceQueueCreateInfo q={VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,0,0,0,1,&pr};
 VkPhysicalDeviceVulkan12Features f12={VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES};f12.shaderFloat16=1;VkPhysicalDeviceVulkan11Features f11={VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_FEATURES,&f12};VkPhysicalDeviceFeatures ff={0};ff.shaderInt16=1;ff.shaderFloat64=1;
 VkDeviceCreateInfo di={VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,&f11,0,1,&q,0,0,0,0,&ff};VkDevice D;CK(vkCreateDevice(P,&di,0,&D));
 GD(vkGetDeviceQueue);GD(vkCreateBuffer);GD(vkGetBufferMemoryRequirements);GD(vkAllocateMemory);GD(vkBindBufferMemory);GD(vkMapMemory);GD(vkCreateDescriptorSetLayout);GD(vkCreatePipelineLayout);GD(vkCreateShaderModule);GD(vkCreateComputePipelines);GD(vkCreateDescriptorPool);GD(vkAllocateDescriptorSets);GD(vkUpdateDescriptorSets);GD(vkCreateCommandPool);GD(vkAllocateCommandBuffers);GD(vkBeginCommandBuffer);GD(vkEndCommandBuffer);GD(vkCmdBindPipeline);GD(vkCmdBindDescriptorSets);GD(vkCmdPushConstants);GD(vkCmdDispatch);GD(vkQueueSubmit);GD(vkQueueWaitIdle);
 VkQueue Q;vkGetDeviceQueue(D,0,0,&Q);VkBufferCreateInfo bi={VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,0,0,256,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT};VkBuffer B;CK(vkCreateBuffer(D,&bi,0,&B));VkMemoryRequirements mr;vkGetBufferMemoryRequirements(D,B,&mr);VkPhysicalDeviceMemoryProperties mp;vkGetPhysicalDeviceMemoryProperties(P,&mp);uint32_t mt=0;for(;mt<mp.memoryTypeCount;mt++)if((mr.memoryTypeBits>>mt&1)&&(mp.memoryTypes[mt].propertyFlags&6)==6)break;
 VkMemoryAllocateInfo ma={VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO,0,mr.size,mt};VkDeviceMemory M;CK(vkAllocateMemory(D,&ma,0,&M));vkBindBufferMemory(D,B,M,0);uint32_t*o;vkMapMemory(D,M,0,256,0,(void**)&o);memset(o,0,128);memset(o+32,255,128);
 VkDescriptorSetLayoutBinding lb={0,VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,1,VK_SHADER_STAGE_COMPUTE_BIT};VkDescriptorSetLayoutCreateInfo li={VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO,0,0,1,&lb};VkDescriptorSetLayout L;CK(vkCreateDescriptorSetLayout(D,&li,0,&L));
 VkPushConstantRange pc={VK_SHADER_STAGE_COMPUTE_BIT,0,8};VkPipelineLayoutCreateInfo pi={VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO,0,0,1,&L,1,&pc};VkPipelineLayout PL;CK(vkCreatePipelineLayout(D,&pi,0,&PL));
 VkShaderModuleCreateInfo si={VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,0,0,n,code};VkShaderModule S;CK(vkCreateShaderModule(D,&si,0,&S));VkComputePipelineCreateInfo ci={VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO,0,0,{VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,0,0,VK_SHADER_STAGE_COMPUTE_BIT,S,"main"},PL};VkPipeline X;CK(vkCreateComputePipelines(D,0,1,&ci,0,&X));
 VkDescriptorPoolSize sz={VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,1};VkDescriptorPoolCreateInfo dp={VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO,0,0,1,1,&sz};VkDescriptorPool DP;vkCreateDescriptorPool(D,&dp,0,&DP);VkDescriptorSetAllocateInfo da={VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,0,DP,1,&L};VkDescriptorSet DS;CK(vkAllocateDescriptorSets(D,&da,&DS));VkDescriptorBufferInfo db={B,0,256};VkWriteDescriptorSet wr={VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,0,DS,0,0,1,VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,0,&db};vkUpdateDescriptorSets(D,1,&wr,0,0);
 VkCommandPoolCreateInfo cp={VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,0,VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT,0};VkCommandPool CP;vkCreateCommandPool(D,&cp,0,&CP);VkCommandBufferAllocateInfo ca={VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,0,CP,0,1};VkCommandBuffer C;vkAllocateCommandBuffers(D,&ca,&C);
 uint32_t ks[16]={0,0x80000000,1,0x80000001,0x7fffff,0x807fffff,0x800000,0x80800000,0x3f800000,0xbf800000,0x7f800000,0xff800000,0x7fc00000,0x33800000,0x400000,0x80400000};
 // every k over the numbers near and below FLT_MIN would do; each k runs over all 2^32 inputs
 DWORD t0=GetTickCount();int nk=c>2?atoi(v[2]):16;
 for(int k=0;k<nk;k++)for(uint64_t b=0;b<(1ull<<32);b+=1u<<21){uint32_t p[2]={(uint32_t)b,ks[k]};VkCommandBufferBeginInfo be={VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO};vkBeginCommandBuffer(C,&be);vkCmdBindPipeline(C,1,X);vkCmdBindDescriptorSets(C,1,PL,0,1,&DS,0,0);vkCmdPushConstants(C,PL,VK_SHADER_STAGE_COMPUTE_BIT,0,8,p);vkCmdDispatch(C,(1u<<21)/64,1,1);vkEndCommandBuffer(C);VkSubmitInfo su={VK_STRUCTURE_TYPE_SUBMIT_INFO,0,0,0,0,1,&C};CK(vkQueueSubmit(Q,1,&su,0));CK(vkQueueWaitIdle(Q));if(GetTickCount()-t0>80000){printf("time limit at k=%d b=%llx\n",k,b);k=99;break;}}
 const char*nm[]={"f32->f16","nan f32->f16","f16->f32 lo","f16->f32 hi","add16","mul16","min16","max16","sqrt","rsq","rcp","exp2","log2","lt d","eq d","ge d","lt 0","eq 0","gt 0","ne 0","gt d","le d","ne d"};printf("max x %08x\n",o[62]);
 printf("last %08x ",o[63]);printf("%lu ms, inputs low32=%u\n",GetTickCount()-t0,o[31]);for(int i=0;i<23;i++)printf("%-14s diffs %u first %08x\n",nm[i],o[i],o[32+i]);return 0;}
