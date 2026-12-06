/*
 * Adreno 740 Pure-DXVK WDDM D3D11 UMD — DXVK C++ Interop Bridge
 * SPDX-License-Identifier: AGPL-3.0-or-later
 * Adapted from Droid-VM/virtio-d3d11 dxvk.cpp.
 */
#include <cstring>

#include <d3d11_buffer.h>
#include <d3d11_device.h>
#include <d3d11_fence.h>
#include <d3d11_texture.h>
#include <dxgi_interfaces.h>
#include <dxgi_factory.h>
#include <dxgi_adapter.h>

extern "C" {
#include "a740_dxvk.h"

HRESULT DXVK_CreateDXGIFactory(const A740VkInstanceInfo *instance, REFIID riid, void **ppFactory) {
    if (!instance || !ppFactory)
        return E_INVALIDARG;
    try {
        dxvk::DxvkInstanceImportInfo args { };
        args.loaderProc = instance->loader_proc;
        args.instance = instance->instance;
        args.extensionCount = instance->extension_count;
        args.extensionNames = const_cast<const char **>(instance->extension_names);
        dxvk::Com<dxvk::DxgiFactory> factory = new dxvk::DxgiFactory(args, 0);
        return factory->QueryInterface(riid, ppFactory);
    } catch (const dxvk::DxvkError &e) {
        dxvk::Logger::err(e.message());
        return E_FAIL;
    }
}

VkSemaphore DXVK_ID3D11Fence_GetVkSemaphore(ID3D11Fence *fence) {
    dxvk::D3D11Fence *d3d11_fence = static_cast<dxvk::D3D11Fence *>(fence);
    if (!d3d11_fence)
        return VK_NULL_HANDLE;
    return d3d11_fence->GetFence()->handle();
}

HRESULT DXVK_IDXGIVkInteropDevice1_GetVulkanHandles(
    ID3D11Device1 *device, VkInstance *pInstance, VkPhysicalDevice *pPhysDev, VkDevice *pDevice)
{
    if (!device)
        return E_INVALIDARG;
    IDXGIVkInteropDevice1 *interop_device = nullptr;
    HRESULT hr = device->QueryInterface(__uuidof(IDXGIVkInteropDevice1), (void **)&interop_device);
    if (FAILED(hr) || !interop_device)
        return FAILED(hr) ? hr : E_NOINTERFACE;

    interop_device->GetVulkanHandles(pInstance, pPhysDev, pDevice);
    interop_device->Release();
    return S_OK;
}

HRESULT DXVK_IDXGIVkInteropDevice1_CreateTexture2DFromVkImageEx(
    ID3D11Device1 *device, const D3D11_TEXTURE2D_DESC1 *pDesc, VkImage vkImage,
    BOOL isLinear, BOOL isOpened, ID3D11Texture2D **ppTexture2D)
{
    if (!device || !pDesc || !ppTexture2D)
        return E_INVALIDARG;
    *ppTexture2D = nullptr;

    dxvk::D3D11_COMMON_TEXTURE_DESC desc = {};
    desc.Width          = pDesc->Width;
    desc.Height         = pDesc->Height;
    desc.Depth          = 1;
    desc.MipLevels      = pDesc->MipLevels;
    desc.ArraySize      = pDesc->ArraySize;
    desc.Format         = pDesc->Format;
    desc.SampleDesc     = pDesc->SampleDesc;
    desc.Usage          = pDesc->Usage;
    desc.BindFlags      = pDesc->BindFlags;
    desc.CPUAccessFlags = pDesc->CPUAccessFlags;
    desc.MiscFlags      = pDesc->MiscFlags;
    desc.TextureLayout  = pDesc->TextureLayout;

    HRESULT hr = dxvk::D3D11CommonTexture::NormalizeTextureProperties(&desc);
    if (FAILED(hr))
        return hr;

    DXGI_USAGE importFlags = 0u;
    if (isLinear)
        importFlags |= 0x40000000u; /* A740_DXVK_IMPORT_LINEAR -> VK_IMAGE_TILING_LINEAR */
    if (isOpened)
        importFlags |= 0x20000000u; /* A740_DXVK_IMPORT_OPENED -> VK_IMAGE_LAYOUT_GENERAL */

    try {
        auto *d3d11Dev = static_cast<dxvk::D3D11Device *>(device);
        dxvk::Com<dxvk::D3D11Texture2D> texture =
            new dxvk::D3D11Texture2D(d3d11Dev, &desc, importFlags, vkImage);
        *ppTexture2D = texture.ref();
        return S_OK;
    } catch (const dxvk::DxvkError &e) {
        dxvk::Logger::err(e.message());
        return E_INVALIDARG;
    }
}

HRESULT DXVK_IDXGIVkInteropDevice1_CreateTexture2DFromVkImage(
    ID3D11Device1 *device, const D3D11_TEXTURE2D_DESC1 *pDesc, VkImage vkImage, ID3D11Texture2D **ppTexture2D)
{
    return DXVK_IDXGIVkInteropDevice1_CreateTexture2DFromVkImageEx(
        device, pDesc, vkImage, FALSE, FALSE, ppTexture2D);
}

HRESULT DXVK_IDXGIVkInteropDevice1_FlushRenderingCommands(ID3D11Device1 *device)
{
    if (!device)
        return E_INVALIDARG;
    IDXGIVkInteropDevice1 *interop_device = nullptr;
    HRESULT hr = device->QueryInterface(__uuidof(IDXGIVkInteropDevice1), (void **)&interop_device);
    if (FAILED(hr) || !interop_device)
        return FAILED(hr) ? hr : E_NOINTERFACE;

    interop_device->FlushRenderingCommands();
    /* Wait ONLY for DxvkSubmissionQueue's CPU-side vkQueueSubmit() to enter KMD
     * (~0.05 ms, does NOT wait for GPU execution), guaranteeing KMD Bo->LastFence
     * and HwAsLastFence are stamped before pfnPresentCb() without stalling CPU/GPU
     * pipelining (keeps full run_ahead = chain_len - 1 at 120 FPS). */
    interop_device->LockSubmissionQueue();
    interop_device->ReleaseSubmissionQueue();
    interop_device->Release();
    return S_OK;
}

HRESULT DXVK_ReadBufferBytes(
    ID3D11Device1 *device, ID3D11DeviceContext1 *ctx,
    ID3D11Resource *res, UINT offset, UINT size, void *dst)
{
    if (!device || !ctx || !res || !dst)
        return E_INVALIDARG;
    if (size == 0u)
        return S_OK;

    D3D11_RESOURCE_DIMENSION dim = D3D11_RESOURCE_DIMENSION_UNKNOWN;
    res->GetType(&dim);
    if (dim != D3D11_RESOURCE_DIMENSION_BUFFER)
        return E_INVALIDARG;

    auto *buf = static_cast<dxvk::D3D11Buffer *>(res);
    const D3D11_BUFFER_DESC *desc = buf->Desc();
    if (!desc || (uint64_t)offset + (uint64_t)size > desc->ByteWidth)
        return E_INVALIDARG;

    /* Fast path: DYNAMIC / STAGING buffers on Adreno 740 UMA are host-coherent mapped. */
    if (buf->GetMapMode() == dxvk::D3D11_COMMON_BUFFER_MAP_MODE_DIRECT) {
        const void *mapPtr = buf->GetMapPtr();
        if (mapPtr) {
            std::memcpy(dst, reinterpret_cast<const uint8_t *>(mapPtr) + offset, size);
            return S_OK;
        }
    }

    /* Fallback: GPU-only DEFAULT buffer -> staging copy + Map(READ). */
    D3D11_BUFFER_DESC stgDesc = {};
    stgDesc.ByteWidth = size;
    stgDesc.Usage = D3D11_USAGE_STAGING;
    stgDesc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;

    ID3D11Buffer *stg = nullptr;
    HRESULT hr = device->CreateBuffer(&stgDesc, nullptr, &stg);
    if (FAILED(hr) || !stg)
        return FAILED(hr) ? hr : E_OUTOFMEMORY;

    D3D11_BOX srcBox = {};
    srcBox.left = offset;
    srcBox.top = 0;
    srcBox.front = 0;
    srcBox.right = offset + size;
    srcBox.bottom = 1;
    srcBox.back = 1;
    ctx->CopySubresourceRegion(stg, 0, 0, 0, 0, res, 0, &srcBox);

    D3D11_MAPPED_SUBRESOURCE mapped = {};
    hr = ctx->Map(stg, 0, D3D11_MAP_READ, 0, &mapped);
    if (SUCCEEDED(hr) && mapped.pData) {
        std::memcpy(dst, mapped.pData, size);
        ctx->Unmap(stg, 0);
    }
    stg->Release();
    return hr;
}

} /* extern "C" */
