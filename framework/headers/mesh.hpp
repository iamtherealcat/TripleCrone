#pragma once
#include "render.hpp"
#include "../settings/layout.hpp"
#include <d3dcompiler.h>
#include <cstring>
#include <cmath>
namespace studio::dx11 {
struct MeshRenderer {
    template <class T> using Ptr = Microsoft::WRL::ComPtr<T>;
    struct Vertex {
        float p[3], n[3], c[3];
    };
    struct Header {
        UINT vertices, indices;
    };
    UINT count = 0;
    static constexpr UINT width = 540, height = 800;
    Ptr<ID3D11ShaderResourceView> surface;
    Ptr<ID3D11RenderTargetView> target;

    float previous = 10000, previousLift = 0;
    int previousStyle = -1;
    Ptr<ID3D11DepthStencilView> depth;
    Ptr<ID3D11Buffer> vertices, indices, constants;
    Ptr<ID3D11VertexShader> vertexShader;
    Ptr<ID3D11PixelShader> pixelShader;
    Ptr<ID3D11InputLayout> layout;
    Ptr<ID3D11RasterizerState> raster;
    Ptr<ID3D11DepthStencilState> depthState;

    bool setup(HINSTANCE instance, Render &render, Effect &effect) {
        auto res = FindResourceW(instance, MAKEINTRESOURCEW(301), RT_RCDATA);
        if (!res)
            return false;
        auto data = static_cast<const unsigned char *>(LockResource(LoadResource(instance, res)));
        auto size = SizeofResource(instance, res);
        Header head{};
        if (size < sizeof(head) || !data)
            return false;
        memcpy(&head, data, sizeof(head));
        constexpr size_t start = sizeof(Header);
        if (head.vertices > 100000 || head.indices > 500000 ||
            size != start + head.vertices * sizeof(Vertex) + head.indices * 4ull)
            return false;
        count = head.indices;
        auto &device = *render.device.Get();
        auto buffer = [&](const void *bytes, UINT length, UINT bind, Ptr<ID3D11Buffer> &out) {
            D3D11_BUFFER_DESC desc{length, D3D11_USAGE_IMMUTABLE, bind, 0, 0, 0};
            D3D11_SUBRESOURCE_DATA init{bytes, 0, 0};
            return SUCCEEDED(device.CreateBuffer(&desc, &init, &out));
        };
        std::vector<Vertex> mesh(head.vertices);
        std::vector<UINT> order(head.indices);
        std::memcpy(mesh.data(), data + start, mesh.size() * sizeof(Vertex));
        std::memcpy(order.data(), data + start + mesh.size() * sizeof(Vertex), order.size() * sizeof(UINT));

        for (auto i : order)
            if (i >= head.vertices)
                return false;
        if (!buffer(mesh.data(), UINT(mesh.size() * sizeof(Vertex)), D3D11_BIND_VERTEX_BUFFER, vertices) ||
            !buffer(order.data(), UINT(order.size() * sizeof(UINT)), D3D11_BIND_INDEX_BUFFER, indices))
            return false;
        static constexpr char shader[] = R"(
cbuffer View:register(b0){float4 turn;float4 extent;};
struct Out {float4 p:SV_POSITION;float3 n:NORMAL; float3 c:COLOR;};
float3 rotate(float3 v){return float3(v.x*turn.x+v.z*turn.y,v.y,v.z*turn.x-v.x*turn.y);}
Out VS(float3 p:POSITION,float3 n:NORMAL,float3 c:COLOR){
 Out o;float3 v=rotate(p);
 v.y-=turn.w*saturate((98-v.y)/58);
 o.p=float4(v.x/67.5,-(v.y-94)/100,.5-v.z/160,1);
 o.n=rotate(n);o.c=c;return o;
}
float4 PS(Out o):SV_TARGET{
 float3 n=normalize(o.n);float k=saturate(dot(n,normalize(float3(-.5,-.87,.74))));
 float rim=pow(1-saturate(abs(n.z)),4);
 float shine=pow(saturate(dot(n,normalize(float3(-.3,-.67,1)))),18);
 return float4(o.c*(.62+.54*k)+float3(.074,.071,.074)*rim+.04*shine,1);
})";
        Ptr<ID3DBlob> vs, ps, error;
        if (FAILED(D3DCompile(shader, sizeof(shader) - 1, nullptr, nullptr, nullptr, "VS", "vs_4_0", 0, 0,
                              &vs, &error)) ||
            FAILED(D3DCompile(shader, sizeof(shader) - 1, nullptr, nullptr, nullptr, "PS", "ps_4_0", 0, 0,
                              &ps, &error)) ||
            FAILED(device.CreateVertexShader(vs->GetBufferPointer(), vs->GetBufferSize(), nullptr,
                                             &vertexShader)) ||
            FAILED(
                device.CreatePixelShader(ps->GetBufferPointer(), ps->GetBufferSize(), nullptr, &pixelShader)))
            return false;
        const D3D11_INPUT_ELEMENT_DESC elements[]{
            {"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
            {"NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0},
            {"COLOR", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 24, D3D11_INPUT_PER_VERTEX_DATA, 0}};
        if (FAILED(
                device.CreateInputLayout(elements, 3, vs->GetBufferPointer(), vs->GetBufferSize(), &layout)))
            return false;
        D3D11_BUFFER_DESC uniform{32, D3D11_USAGE_DEFAULT, D3D11_BIND_CONSTANT_BUFFER, 0, 0, 0};
        D3D11_RASTERIZER_DESC fill{};
        fill.FillMode = D3D11_FILL_SOLID;
        fill.CullMode = D3D11_CULL_NONE;
        fill.DepthClipEnable = TRUE;
        D3D11_DEPTH_STENCIL_DESC test{};
        test.DepthEnable = TRUE;
        test.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
        test.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;

        if (FAILED(device.CreateBuffer(&uniform, nullptr, &constants)) ||
            FAILED(device.CreateRasterizerState(&fill, &raster)) ||
            FAILED(device.CreateDepthStencilState(&test, &depthState)))
            return false;
        D3D11_TEXTURE2D_DESC desc{};
        desc.Width = width;
        desc.Height = height;
        desc.MipLevels = desc.ArraySize = desc.SampleDesc.Count = 1;
        desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        desc.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
        {
            Ptr<ID3D11Texture2D> texture;
            if (FAILED(device.CreateTexture2D(&desc, nullptr, &texture)) ||
                FAILED(device.CreateRenderTargetView(texture.Get(), nullptr, &target)) ||
                FAILED(device.CreateShaderResourceView(texture.Get(), nullptr, &surface)))
                return false;
        }
        Ptr<ID3D11Texture2D> texture;
        desc.Format = DXGI_FORMAT_D32_FLOAT;
        desc.BindFlags = D3D11_BIND_DEPTH_STENCIL;
        if (FAILED(device.CreateTexture2D(&desc, nullptr, &texture)) ||
            FAILED(device.CreateDepthStencilView(texture.Get(), nullptr, &depth)))
            return false;
        context = render.context.Get();
        effect.mesh = this;

        effect.project = [](void *self, float yaw, float lift) -> ImTextureID {
            auto &m = *static_cast<MeshRenderer *>(self);
            m.Draw(yaw, 0, lift);
            return reinterpret_cast<ImTextureID>(m.surface.Get());
        };
        return true;
    }

    void Draw(float yaw, int style, float lift) {
        if (previous == yaw && previousLift == lift && previousStyle == style)
            return;
        previous = yaw;
        previousLift = lift;
        previousStyle = style;
        ID3D11ShaderResourceView *none = nullptr;
        context->PSSetShaderResources(0, 1, &none);
        const float view[]{std::cos(yaw), std::sin(yaw), float(style), lift, 67.5f, 100, 94, 0};
        constexpr float clear[4]{};
        context->ClearRenderTargetView(target.Get(), clear);
        context->ClearDepthStencilView(depth.Get(), D3D11_CLEAR_DEPTH, 1, 0);
        context->OMSetRenderTargets(1, target.GetAddressOf(), depth.Get());
        context->UpdateSubresource(constants.Get(), 0, nullptr, &view, 0, 0);
        const D3D11_VIEWPORT port{0, 0, float(width), float(height), 0, 1};
        context->RSSetViewports(1, &port);
        context->RSSetState(raster.Get());
        context->OMSetDepthStencilState(depthState.Get(), 0);
        context->OMSetBlendState(nullptr, nullptr, ~0u);
        const UINT stride = sizeof(Vertex), offset = 0;
        context->IASetInputLayout(layout.Get());
        context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        context->IASetVertexBuffers(0, 1, vertices.GetAddressOf(), &stride, &offset);
        context->IASetIndexBuffer(indices.Get(), DXGI_FORMAT_R32_UINT, 0);
        context->VSSetShader(vertexShader.Get(), nullptr, 0);
        context->VSSetConstantBuffers(0, 1, constants.GetAddressOf());
        context->PSSetShader(pixelShader.Get(), nullptr, 0);
        context->PSSetConstantBuffers(0, 1, constants.GetAddressOf());

        context->DrawIndexed(count, 0, 0);
        context->OMSetRenderTargets(0, nullptr, nullptr);
    }

  private:
    ID3D11DeviceContext *context = nullptr;
};
} // namespace studio::dx11
