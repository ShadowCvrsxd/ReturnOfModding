#include "YYShader.hpp"

#include "../../pointers.hpp"

YYShaderConstBuf::~YYShaderConstBuf()
{
	if (data)
	{
		big::g_pointers->m_rorr.m_memorymanager_free(data);
	}
}

YYShaderSampler::~YYShaderSampler()
{
	if (name)
	{
		big::g_pointers->m_rorr.m_memorymanager_free(name);
	}
}

YYShaderConstBufVar::~YYShaderConstBufVar()
{
	if (name)
	{
		big::g_pointers->m_rorr.m_memorymanager_free(name);
	}
}

YYShaderInputLayout::~YYShaderInputLayout()
{
}

YYShaderVarType YYShaderDataHeader::D3DtoGMLvarType(_D3D_SHADER_VARIABLE_TYPE t)
{
	switch (t)
	{
	case D3D_SVT_VOID:
	case D3D_SVT_BOOL:
	case D3D_SVT_INT:  return (YYShaderVarType)t;

	case D3D_SVT_FLOAT: return YYShaderVarType::Float;

	case D3D_SVT_UINT: return YYShaderVarType::Uint;

	case D3D_SVT_DOUBLE:
		return YYShaderVarType::Double;

		// Is it min8int? if so, then it's won't be avaliable in GM
	case D3D_SVT_UINT8: return YYShaderVarType::Byte;

	default: return YYShaderVarType::Void;
	}
}

YYShaderDataHeader::YYShaderDataHeader(void *blob, void *reflection)
{
	(void)blob;
	(void)reflection;
	version       = 1;
	texture_count = 0;
	texture_data  = nullptr;
	input_count   = 0;
	semantic_data = nullptr;
	cbuf_count    = 0;
	cbuf_data     = nullptr;
	cbufvar_count = 0;
	cbufvar_data  = nullptr;
	sampler_count = 0;
	sampler_data  = nullptr;
	shader_size   = 0;
	shader_data   = nullptr;
}

std::vector<char> YYShaderDataHeader::convertToRaw()
{
	return {};
}

YYShader::YYShader(std::string n, int id, const std::vector<char> &vertexShaderRaw, const std::vector<char> &pixelShaderRaw) :
    id(id)
{
	_YYCustomShaderPool[id] = this;

	name = new char[n.length() + 1];
	strcpy(name, n.c_str());

	HLSL11.vertexShader = new char[vertexShaderRaw.size()];
	memcpy(HLSL11.vertexShader, vertexShaderRaw.data(), vertexShaderRaw.size());

	HLSL11.pixelShader = new char[pixelShaderRaw.size()];
	memcpy(HLSL11.pixelShader, pixelShaderRaw.data(), pixelShaderRaw.size());
}

YYShader::~YYShader()
{
	if (attributeNames != nullptr)
	{
		big::g_pointers->m_rorr.m_memorymanager_free(attributeNames);
	}
	if (_YYCustomShaderPool.count(id) == 1)
	{
		if (name != nullptr)
		{
			delete[] name;
		}
		if (HLSL11.vertexShader != nullptr)
		{
			delete[] HLSL11.vertexShader;
		}
		if (HLSL11.pixelShader != nullptr)
		{
			delete[] HLSL11.pixelShader;
		}
	}
}

void *YYShader::operator new(size_t size)
{
	return big::g_pointers->m_rorr.m_memorymanager_alloc(size, "D:\\a\\GameMaker\\GameMaker\\GameMaker\\Runner\\VC_Runner\\Platform\\MemoryManager.cpp", 1856LL, true);
}

void YYShader::operator delete(void *ptr, size_t size)
{
	big::g_pointers->m_rorr.m_memorymanager_free(ptr);
}

YYNativeShader::YYNativeShader(char *vertexShaderRaw, char *pixelShaderRaw, int &result)
{
	vertexHeader = big::g_pointers->m_rorr.m_gen_shader_data_header(vertexShaderRaw);
	pixelHeader  = big::g_pointers->m_rorr.m_gen_shader_data_header(pixelShaderRaw);
	big::g_pointers->m_rorr.m_native_shader_gen_cbuf(this);
	result = big::g_pointers->m_rorr.m_native_shader_create(this);
}

YYNativeShader::~YYNativeShader()
{
	auto safe_release = [](auto &ptr) noexcept
	{
		if (ptr)
		{
			ptr->Release();
			ptr = nullptr;
		}
	};
	if (inputs)
	{
		big::g_pointers->m_rorr.m_memorymanager_free(inputs);
		inputs = nullptr;
	}
	if (inputLayouts)
	{
		for (int i = 0; i < inputLayoutCount; i++)
		{
			YYShaderInputLayout *inputLayout = inputLayouts[i];
			inputLayout->~YYShaderInputLayout();
			big::g_pointers->m_rorr.m_memorymanager_free(inputLayout);
		}
		big::g_pointers->m_rorr.m_memorymanager_free(inputLayouts);
		inputLayouts = nullptr;
	}
	inputLayoutCount    = 0;
	lastUsedInputLayout = -1;

	safe_release(vertexShader);
	safe_release(pixelShader);

	big::g_pointers->m_rorr.m_free_shader_data_header(&vertexHeader);
	big::g_pointers->m_rorr.m_free_shader_data_header(&pixelHeader);

	if (samplers)
	{
		for (int i = 0; i < samplerCount; i++)
		{
			samplers[i].~YYShaderSampler();
		}
		big::g_pointers->m_rorr.m_memorymanager_free((void *)((uintptr_t)samplers - 8));
	}
	if (constBufVars)
	{
		for (int i = 0; i < constBufVarCount; i++)
		{
			constBufVars[i].~YYShaderConstBufVar();
		}
		big::g_pointers->m_rorr.m_memorymanager_free((void *)((uintptr_t)constBufVars - 8));
	}
	if (constBuffers)
	{
		for (int i = 0; i < constBufferCount; i++)
		{
			constBuffers[i].~YYShaderConstBuf();
		}
		big::g_pointers->m_rorr.m_memorymanager_free((void *)((uintptr_t)constBuffers - 8));
	}
}

void *YYNativeShader::operator new(size_t size)
{
	return big::g_pointers->m_rorr.m_memorymanager_alloc(size, "D:\\a\\GameMaker\\GameMaker\\GameMaker\\Runner\\VC_Runner\\Platform\\MemoryManager.cpp", 1856LL, true);
}

void YYNativeShader::operator delete(void *ptr, size_t size)
{
	big::g_pointers->m_rorr.m_memorymanager_free(ptr);
}
