#pragma once
#include "render.hpp"
#include "../settings/layout.hpp"
namespace studio::dx11 {
// Snapshot the current render target at this ImGui command, then downsample its mip chain.
// The preview stays on the GPU. Nothing outside our swap chain is sampled.
struct Frost {
    Render *render{};
    Microsoft::WRL::ComPtr<ID3D11Texture2D> texture;
    Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> all, soft;
    static void capture(const ImDrawList *, const ImDrawCmd *cmd) {
        auto &self = *static_cast<Frost *>(cmd->UserCallbackData);
        auto r = self.render;
        auto c = r->context.Get();
        Microsoft::WRL::ComPtr<ID3D11Resource> src;
        r->target->GetResource(&src);
        ID3D11ShaderResourceView *none = nullptr;
        c->PSSetShaderResources(0, 1, &none);
        c->OMSetRenderTargets(0, nullptr, nullptr);
        c->CopySubresourceRegion(self.texture.Get(), 0, 0, 0, 0, src.Get(), 0, nullptr);
        c->GenerateMips(self.all.Get());
        c->OMSetRenderTargets(1, r->target.GetAddressOf(), nullptr);
    }
    bool setup(Render &r, Effect &e) {
        render = &r;
        Microsoft::WRL::ComPtr<ID3D11Texture2D> buf;
        if (FAILED(r.swap->GetBuffer(0, IID_PPV_ARGS(&buf))))
            return false;
        D3D11_TEXTURE2D_DESC t{};
        buf->GetDesc(&t);
        t.MipLevels = 5;
        t.MiscFlags = D3D11_RESOURCE_MISC_GENERATE_MIPS;
        t.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
        if (FAILED(r.device->CreateTexture2D(&t, nullptr, &texture)) ||
            FAILED(r.device->CreateShaderResourceView(texture.Get(), nullptr, &all)))
            return false;
        D3D11_SHADER_RESOURCE_VIEW_DESC mip{};
        all->GetDesc(&mip);
        mip.Texture2D.MostDetailedMip = 4;
        mip.Texture2D.MipLevels = 1;
        if (FAILED(r.device->CreateShaderResourceView(texture.Get(), &mip, &soft)))
            return false;
        e.frost = (ImTextureID)soft.Get();
        e.frostData = this;
        e.capture = &capture;
        return true;
    }
};
} // namespace studio::dx11