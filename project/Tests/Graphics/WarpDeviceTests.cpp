#include "externals/doctest/doctest.h"

#pragma comment(lib, "d3d12.lib")
#pragma comment(lib, "dxgi.lib")

#include <wrl.h>
#include <d3d12.h>
#include <dxgi1_6.h>

TEST_CASE("WARP: D3D12 のデバイスを作れる") {
	using Microsoft::WRL::ComPtr;
	ComPtr<IDXGIFactory7> factory;
	ComPtr<IDXGIAdapter4> adapter;
	ComPtr<ID3D12Device> device;

	// DXGI のファクトリを作る。失敗したら先へ進めないので REQUIRE で止める.
	HRESULT hr = CreateDXGIFactory2(0, IID_PPV_ARGS(&factory));
	REQUIRE(SUCCEEDED(hr));

	// WARP（D3D12 のソフトウェア実装）のアダプターを受け取る.
	hr = factory->EnumWarpAdapter(IID_PPV_ARGS(&adapter));
	REQUIRE(SUCCEEDED(hr));

	// WARP のアダプターでデバイスを作る。機能レベルは、エンジンが最低限求める 12.0 に合わせる.
	hr = D3D12CreateDevice(adapter.Get(), D3D_FEATURE_LEVEL_12_0, IID_PPV_ARGS(&device));
	REQUIRE(SUCCEEDED(hr));

	// CI のログで、WARP が動いたことを目で確かめられるようにする.
	MESSAGE("WARP でデバイスを作れました");
}
