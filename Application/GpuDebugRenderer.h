// Copyright Epic Games, Inc. All Rights Reserved.


#pragma once

#include "math.h"
#include <vector>

#include "DirectXMath.h"
using namespace DirectX;

struct GpuDebugState
{
	RenderBuffer* gpuDebugLineBuffer = nullptr;
	D3dShaderResourceView* gpuDebugLineBufferSRV = nullptr;
	D3dUnorderedAccessView* gpuDebugLineBufferUAV = nullptr;
	RenderBuffer* gpuDebugLineDispatchInd = nullptr;
	D3dUnorderedAccessView* gpuDebugLineDispatchIndUAV = nullptr;
};


void gpuDebugSystemCreate();
void gpuDebugSystemRelease();

void gpuDebugStateCreate(GpuDebugState& gds);
void gpuDebugStateDestroy(GpuDebugState& gds);

void gpuDebugStateFrameInit(GpuDebugState& gds, bool clearDebugData = true);
void gpuDebugStateDraw(GpuDebugState& gds, XMMATRIX& viewProjMatrix);


