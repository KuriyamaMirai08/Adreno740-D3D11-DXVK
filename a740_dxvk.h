/*
 * Adreno 740 Pure-DXVK WDDM D3D11 UMD — DXVK C++ Interop Bridge
 * SPDX-License-Identifier: AGPL-3.0-or-later
 */
#ifndef A740_DXVK_H
#define A740_DXVK_H

#include <d3d11_4.h>
#include <vulkan/vulkan.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct A740VkInstanceInfo {
    PFN_vkGetInstanceProcAddr loader_proc;
    VkInstance                instance;
    uint32_t                  extension_count;
    const char *const        *extension_names;
} A740VkInstanceInfo;

HRESULT DXVK_CreateDXGIFactory(const A740VkInstanceInfo *instance, REFIID riid, void **ppFactory);
VkSemaphore DXVK_ID3D11Fence_GetVkSemaphore(ID3D11Fence *fence);
HRESULT DXVK_IDXGIVkInteropDevice1_GetVulkanHandles(
    ID3D11Device1 *device, VkInstance *pInstance, VkPhysicalDevice *pPhysDev, VkDevice *pDevice);
HRESULT DXVK_IDXGIVkInteropDevice1_CreateTexture2DFromVkImage(
    ID3D11Device1 *device, const D3D11_TEXTURE2D_DESC1 *pDesc, VkImage vkImage, ID3D11Texture2D **ppTexture2D);
HRESULT DXVK_IDXGIVkInteropDevice1_CreateTexture2DFromVkImageEx(
    ID3D11Device1 *device, const D3D11_TEXTURE2D_DESC1 *pDesc, VkImage vkImage,
    BOOL isLinear, BOOL isOpened, ID3D11Texture2D **ppTexture2D);
HRESULT DXVK_IDXGIVkInteropDevice1_FlushRenderingCommands(ID3D11Device1 *device);

/* Zero-copy readback from DXVK D3D11Buffer (DYNAMIC/STAGING direct mapPtr, or staging copy fallback) */
HRESULT DXVK_ReadBufferBytes(
    ID3D11Device1 *device, ID3D11DeviceContext1 *ctx,
    ID3D11Resource *res, UINT offset, UINT size, void *dst);

#ifdef __cplusplus
}
#endif

#endif /* A740_DXVK_H */
